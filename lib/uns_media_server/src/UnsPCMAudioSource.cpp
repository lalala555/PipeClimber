#include "UnsPCMAudioSource.h"
#include "InputFile.hh"
#include "GroupsockHelper.hh"
#include "WAVAudioFileSource.hh"

UnsPCMAudioSource*
UnsPCMAudioSource::createNew(UsageEnvironment& env, funAudioCaptureCallback cbAudioCapture, long dwUser)
{
    UnsPCMAudioSource* newSource = new UnsPCMAudioSource(env, cbAudioCapture, dwUser);
    if (newSource != NULL && newSource->bitsPerSample() == 0)
    {
        // The WAV file header was apparently invalid.
        Medium::close(newSource);
        return NULL;
    }

    return newSource;
}

void UnsPCMAudioSource::limitNumBytesToStream(unsigned numBytesToStream)
{
    fNumBytesToStream = numBytesToStream;
    fLimitNumBytesToStream = fNumBytesToStream > 0;
}

unsigned char UnsPCMAudioSource::getAudioFormat()
{
    return fAudioFormat;
}

UnsPCMAudioSource::UnsPCMAudioSource(UsageEnvironment& env, funAudioCaptureCallback cbAudioCapture, long dwUser)
    : AudioInputDevice(env, 0, 0, 0, 0)/* set the real parameters later */
    , m_cbAudioCapture(cbAudioCapture)
    , m_dwUser(dwUser)
    , fLastPlayTime(0)
    , fScaleFactor(1)
    , fLimitNumBytesToStream(False)
    , fNumBytesToStream(0)
    , fAudioFormat(WA_UNKNOWN)
{
    Boolean success = False; // until we learn otherwise
    do
    {
        fAudioFormat = WA_PCM;
        if (fAudioFormat != WA_PCM && fAudioFormat != WA_PCMA && fAudioFormat != WA_PCMU && fAudioFormat != WA_IMA_ADPCM)
        {
            // It's a format that we don't (yet) understand
            env.setResultMsg("Audio format is not one that we handle (PCM/PCMU/PCMA or IMA ADPCM)");
            break;
        }

        fNumChannels = 1;
        if (fNumChannels < 1 || fNumChannels > 2)   // invalid # channels
        {
            char errMsg[100];
            sprintf(errMsg, "Bad # channels: %d", fNumChannels);
            env.setResultMsg(errMsg);
            break;
        }

        fSamplingFrequency = 8000;
        if (fSamplingFrequency == 0)
        {
            env.setResultMsg("Bad sampling frequency: 0");
            break;
        }

        fBitsPerSample = 16;
        if (fBitsPerSample == 0)
        {
            env.setResultMsg("Bad bits-per-sample: 0");
            break;
        }

        success = True;
    }
    while (0);

    if (!success)
    {
        env.setResultMsg("Bad WAV file format");
        // Set "fBitsPerSample" to zero, to indicate failure:
        fBitsPerSample = 0;
        return;
    }

    fPlayTimePerSample = 1e6 / (double)fSamplingFrequency;

    // Although PCM is a sample-based format, we group samples into
    // 'frames' for efficient delivery to clients.  Set up our preferred
    // frame size to be close to 20 ms, if possible, but always no greater
    // than 1400 bytes (to ensure that it will fit in a single RTP packet)
    unsigned maxSamplesPerFrame = (1400 * 8) / (fNumChannels * fBitsPerSample);
    unsigned desiredSamplesPerFrame = (unsigned)(0.02 * fSamplingFrequency);
    //unsigned samplesPerFrame = desiredSamplesPerFrame < maxSamplesPerFrame ? desiredSamplesPerFrame : maxSamplesPerFrame;
    unsigned samplesPerFrame = 640;
    fPreferredFrameSize = (samplesPerFrame * fNumChannels * fBitsPerSample) / 8;
}

UnsPCMAudioSource::~UnsPCMAudioSource()
{
}

void UnsPCMAudioSource::doGetNextFrame()
{
    if (fLimitNumBytesToStream && fNumBytesToStream == 0)
    {
        handleClosure();
        return;
    }

    fFrameSize = 0; // until it's set later
    doReadFromFile();
}

void UnsPCMAudioSource::doStopGettingFrames()
{
    envir().taskScheduler().unscheduleDelayedTask(nextTask());
}

void UnsPCMAudioSource::fileReadableHandler(UnsPCMAudioSource* source, int /*mask*/)
{
    if (!source->isCurrentlyAwaitingData())
    {
        source->doStopGettingFrames(); // we're not ready for the data yet
        return;
    }
    source->doReadFromFile();
}
#include "UnsOutputDebug.h"
void UnsPCMAudioSource::doReadFromFile()
{
    // Try to read as many bytes as will fit in the buffer provided (or "fPreferredFrameSize" if less)
    if (fLimitNumBytesToStream && fNumBytesToStream < fMaxSize)
        fMaxSize = fNumBytesToStream;
    if (fPreferredFrameSize < fMaxSize)
        fMaxSize = fPreferredFrameSize;
    unsigned bytesPerSample = (fNumChannels * fBitsPerSample) / 8;
    if (bytesPerSample == 0)
        bytesPerSample = 1; // because we can't read less than a byte at a time

    // For 'trick play', read one sample at a time; otherwise (normal case) read samples in bulk:
    unsigned bytesToRead = fScaleFactor == 1 ? fMaxSize - fMaxSize % bytesPerSample : bytesPerSample;
    unsigned numBytesRead;
    while (1)   // loop for 'trick play' only
    {
        if (NULL == m_cbAudioCapture)
            return;
        numBytesRead = m_cbAudioCapture(fTo, bytesToRead, m_dwUser);
//         if (numBytesRead == 0)
//         {
//             handleClosure();
//             return;
//         }
        //unsOutputDebugMsec("%s %d numBytesRead=%u/%d zero:%d\n", __FUNCTION__, __LINE__, numBytesRead, m_bZero);
        if (numBytesRead < bytesToRead)
        {
            if (m_bZero)
                memset(fTo + numBytesRead, 0, bytesToRead - numBytesRead);
            else
                memset(fTo + numBytesRead, 1, bytesToRead - numBytesRead);
            m_bZero = !m_bZero;
        }

        numBytesRead = bytesToRead;
        fFrameSize += numBytesRead;
        fTo += numBytesRead;
        fMaxSize -= numBytesRead;
        fNumBytesToStream -= numBytesRead;

        // If we're doing 'trick play', then seek to the appropriate place for reading the next sample,
        // and keep reading until we fill the provided buffer:
        //if (fScaleFactor != 1)
        //{
        //    SeekFile64(fFid, (fScaleFactor - 1)*bytesPerSample, SEEK_CUR);
        //    if (fMaxSize < bytesPerSample)
        //        break;
        //}
        //else
        //{
        break; // from the loop (normal case)
        //}
    }

    // Set the 'presentation time' and 'duration' of this frame:
    if (fPresentationTime.tv_sec == 0 && fPresentationTime.tv_usec == 0)
    {
        // This is the first frame, so use the current time:
        gettimeofday(&fPresentationTime, NULL);
    }
    else
    {
        // Increment by the play time of the previous data:
        unsigned uSeconds = fPresentationTime.tv_usec + fLastPlayTime;
        fPresentationTime.tv_sec += uSeconds / 1000000;
        fPresentationTime.tv_usec = uSeconds % 1000000;
    }

    // Remember the play time of this data:
    fDurationInMicroseconds = fLastPlayTime
                              = (unsigned)((fPlayTimePerSample * fFrameSize) / bytesPerSample);

    // Inform the reader that he has data:
    // To avoid possible infinite recursion, we need to return to the event loop to do this:
    nextTask() = envir().taskScheduler().scheduleDelayedTask(0,
                 (TaskFunc*)FramedSource::afterGetting, this);
}

Boolean UnsPCMAudioSource::setInputPort(int /*portIndex*/)
{
    return True;
}

double UnsPCMAudioSource::getAverageLevel() const
{
    return 0.0;//##### fix this later
}
