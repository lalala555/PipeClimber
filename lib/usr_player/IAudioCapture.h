#ifndef _I_AUDIO_CAPTURE_H_
#define _I_AUDIO_CAPTURE_H_

#define USE_SDL_AUDIO_CAPTURE 0

typedef void (__stdcall *funcCallbackCaptureAudio)(const char* audioData, unsigned int dataLen, unsigned long dwUser);

#endif //_I_AUDIO_CAPTURE_H_