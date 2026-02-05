#include "SdlRender.h"
#ifdef WIN32
#include <stdio.h>
#include "USRError.h"
#include "UnsOutputDebug.h"
#include "BaseLogger.h"

bool SDLRender::m_bEnableHardwareAcceleration = false;
char SDLRender::m_nSdlRef = 0;

void SDLRender::EnableHardwareAcceleration(bool enable)
{
    m_bEnableHardwareAcceleration = enable;
    LogFileDebug("player.log", "%s line %d, EnableHardwareAcceleration:%d\n", __FUNCTION__, __LINE__, enable);
}

int SDLRender::InitSDL()
{
    if (0 == m_nSdlRef++)
    {
        int nRet = SDL_Init(SDL_INIT_VIDEO);
        if (nRet < 0)
        {
            const char* pszErr = SDL_GetError();
            LogFileDebug("player.log", "%s line %d, error:%d %s\n", __FUNCTION__, __LINE__, nRet, pszErr);
            return nRet;
        }
        //ÆÁ±Îsdl¼àÌýwindowsÊÂ¼þ
        //SDL_EventState(SDL_WINDOWEVENT, SDL_IGNORE);
        LogFileDebug("player.log", "%s line %d, SDL_INIT_VIDEO success\n", __FUNCTION__, __LINE__);
    }
    return USR_SUCCESS;
}
void SDLRender::UninitSDL()
{
    if (0 == --m_nSdlRef)
        SDL_Quit();
}

SDLRender::SDLRender()
    : m_sdlWindow(NULL)
    , m_sdlRender(NULL)
    , m_sdlTexture(NULL)
    , m_pRenderDestRect(NULL)
    , m_imageWidth(0)
    , m_imageHeight(0)
    , m_hDisplayWindow(0)
{
    InitSDL();
}

SDLRender::~SDLRender()
{
    Close();
    UninitSDL();
}

int SDLRender::InitVideo(HWND hDisplayWindow)
{
    LogFileDebug("player.log", "%s line %d, %p %d/%d HWND:%p sdlWnd:%p\n", __FUNCTION__, __LINE__, this, m_mediaSourceID.nChannelID, m_mediaSourceID.nStreamID, hDisplayWindow, m_sdlWindow);
    while (NULL != m_sdlWindow)
    {
        if (m_hDisplayWindow != hDisplayWindow)
        {
            Close();
            break;
        }

        //SDL_ShowWindow(m_sdlWindow);
        if (NULL == m_sdlRender)
            return CreateRenderer();

        return USR_SUCCESS;
    }

    m_sdlWindow = SDL_CreateWindowFrom(hDisplayWindow);
    if (NULL == m_sdlWindow)
    {
        const char* pszErr = SDL_GetError();
        LogFileDebug("player.log", "%s line %d, %p %d/%d HWND:%p sdlWindow is Null. %s\n", __FUNCTION__, __LINE__, this, m_mediaSourceID.nChannelID, m_mediaSourceID.nStreamID, hDisplayWindow, pszErr);
        return USR_ERR_SYS_NULL_POINTER;
    }
    m_hDisplayWindow = hDisplayWindow;
    SDL_ShowWindow(m_sdlWindow);

    SetFullScreenRect(0, 0);
    m_pRenderDestRect = &m_renderFullScreen;

    LogFileDebug("player.log", "%s line %d, %p %d/%d CreateWindowFrom HWND:%p success, sdlWindow:%p\n", __FUNCTION__, __LINE__, this, m_mediaSourceID.nChannelID, m_mediaSourceID.nStreamID, hDisplayWindow, m_sdlWindow);

    int nRet = CreateRenderer();
    if ( USR_SUCCESS != nRet)
        return nRet;

    LogFileDebug("player.log", "%s line %d, %p %d/%d HWND:%p sdlWnd:%p renderer:%p\n", __FUNCTION__, __LINE__, this, m_mediaSourceID.nChannelID, m_mediaSourceID.nStreamID, hDisplayWindow, m_sdlWindow, m_sdlRender);
    return USR_SUCCESS;
}

void SDLRender::SetMediaSourceID(const TsMediaSourceID& mediaSourceID)
{
    memcpy(&m_mediaSourceID, &mediaSourceID, sizeof(TsMediaSourceID));
}

void SDLRender::ResizeWindow(int wndWidth, int wndHeight)
{
    LOCK_UNSMUTEX(m_mutex);
    if (m_sdlWindow != NULL)
        SDL_SetWindowSize(m_sdlWindow, wndWidth, wndHeight);

    //int nWndW, nWndH;
    //int w = 1, h = 1;
    //SDL_GetRendererOutputSize(m_sdlRender, &w, &h);
    //SDL_GetWindowSize(m_sdlWindow, &nWndW, &nWndH);
    //SDL_Rect rect;
    //rect.w = wndWidth;
    //rect.h = wndHeight;
    //SDL_RenderGetViewport(m_sdlRender, &rect);
    //SDL_RenderSetViewport(m_sdlRender, &rect);
    SetFullScreenRect(wndWidth, wndHeight);
    SetImageScaleRect(m_imageWidth, m_imageHeight);
}

void SDLRender::SetFullScreenRect(int w, int h)
{
    if (0 == w || 0 == h)
    {
        SDL_GetWindowSize(m_sdlWindow, &w, &h);
        unsOutputDebug("%s %d %p w:%d h:%d\n", __FUNCTION__, __LINE__, this, w, h);
    }
    m_renderFullScreen.x = 0;
    m_renderFullScreen.y = 0;
    m_renderFullScreen.w = w;
    m_renderFullScreen.h = h;
}
void SDLRender::SetImageScaleRect(int w, int h)
{
    if (0 == w || 0 == h)
        return;

    int nWndWidth = 0;
    int nWndHeight = 0;
    SDL_GetWindowSize(m_sdlWindow, &nWndWidth, &nWndHeight);

    int newX = nWndWidth;
    int newY = nWndWidth * h / w;

    m_renderImageScale.x = 0;
    m_renderImageScale.y = (nWndHeight - newY) / 2;
    if (newY > nWndHeight)
    {
        newX = w * nWndHeight / h;
        newY = nWndHeight;

        m_renderImageScale.x = (nWndWidth - newX) / 2;
        m_renderImageScale.y = 0;
    }
    m_renderImageScale.w = newX;
    m_renderImageScale.h = newY;
}

int SDLRender::Play(BYTE** data, int* linesize, int imageWidth, int imageHeight)
{
    LOCK_UNSMUTEX(m_mutex);
    if (imageWidth != m_imageWidth || imageHeight != m_imageHeight || NULL == m_sdlTexture)
    {
        int nRet = CreateTexture(imageWidth, imageHeight);
        if ( USR_SUCCESS != nRet)
            return nRet;

        m_imageWidth = imageWidth;
        m_imageHeight = imageHeight;
    }

    int nRet = Display(data, linesize);
    if (USR_SUCCESS != nRet)
    {
        SDL_DestroyTexture(m_sdlTexture);
        m_sdlTexture = NULL;
        CreateRenderer();
        return nRet;
    }
    return USR_SUCCESS;
}

int SDLRender::CreateRenderer()
{
    if (NULL != m_sdlRender)
    {
        SDL_DestroyRenderer(m_sdlRender);
        m_sdlRender = NULL;
    }

    if (m_bEnableHardwareAcceleration)
    {
        m_sdlRender = SDL_CreateRenderer(m_sdlWindow, -1, SDL_RENDERER_ACCELERATED);
        if (NULL == m_sdlRender)
        {
            const char* pszErr = SDL_GetError();
            LogFileDebug("player.log", "%s line %d, %p %d/%d CreateRenderer(ACCELERATED) failed.%s\n", __FUNCTION__, __LINE__, this, m_mediaSourceID.nChannelID, m_mediaSourceID.nStreamID, pszErr);
        }
        else
            LogFileDebug("player.log", "%s line %d, %p %d/%d CreateRenderer(ACCELERATED) success.\n", __FUNCTION__, __LINE__, this, m_mediaSourceID.nChannelID, m_mediaSourceID.nStreamID);
    }

    if (NULL != m_sdlRender)
        return USR_SUCCESS;

    m_sdlRender = SDL_CreateRenderer(m_sdlWindow, -1, SDL_RENDERER_SOFTWARE);
    if (NULL == m_sdlRender)
    {
        const char* pszErr = SDL_GetError();
        LogFileDebug("player.log", "%s line %d, %p %d/%d CreateRenderer(SOFTWARE) failed. %s\n", __FUNCTION__, __LINE__, this, m_mediaSourceID.nChannelID, m_mediaSourceID.nStreamID, pszErr);
        return USR_ERR_SYS_NULL_POINTER;
    }

    LogFileDebug("player.log", "%s line %d, %p %d/%d CreateRenderer(SOFTWARE) success.\n", __FUNCTION__, __LINE__, this, m_mediaSourceID.nChannelID, m_mediaSourceID.nStreamID);
    return USR_SUCCESS;
}

int SDLRender::CreateTexture(int imageWidth, int imageHeight)
{
    if (NULL != m_sdlTexture)
    {
        SDL_DestroyTexture(m_sdlTexture);
        m_sdlTexture = NULL;
    }

    SetImageScaleRect(imageWidth, imageHeight);

    m_sdlTexture = SDL_CreateTexture(m_sdlRender, SDL_PIXELFORMAT_YV12, SDL_TEXTUREACCESS_STREAMING, imageWidth, imageHeight);
    if (NULL == m_sdlTexture)
    {
        const char* pszErr = SDL_GetError();
        LogFileDebug("player.log", "%s line %d, %p %d/%d sdlTexture is Null. render:%p %s\n", __FUNCTION__, __LINE__, this, m_mediaSourceID.nChannelID, m_mediaSourceID.nStreamID, m_sdlRender, pszErr);
        return USR_ERR_SYS_NULL_POINTER;
    }
    LogFileDebug("player.log", "%s line %d, %p %d/%d SDL_CreateTexture success\n", __FUNCTION__, __LINE__, this, m_mediaSourceID.nChannelID, m_mediaSourceID.nStreamID);
    return USR_SUCCESS;
}

void SDLRender::SetStretch(bool p_bStretch)
{
    if (!p_bStretch)
        m_pRenderDestRect = &m_renderImageScale;
    else
        m_pRenderDestRect = &m_renderFullScreen;
}

int SDLRender::Display(BYTE** data, int* linesize)
{
    void* piexels = NULL;
    int pitch;

    int nRet = SDL_LockTexture(m_sdlTexture, NULL, &piexels, &pitch);
    if (nRet < S_OK)
    {
        const char* pszErr = SDL_GetError();
        LogFileDebug("player.log", "%s line %d, %p %d/%d Texture:%p ret:%d %s\n", __FUNCTION__, __LINE__, this, m_mediaSourceID.nChannelID, m_mediaSourceID.nStreamID, m_sdlTexture, nRet, pszErr);
        return nRet;
    }
    uint8_t* yuv[3] =
    {
        (uint8_t*)piexels,
        (uint8_t*)piexels + pitch * m_imageHeight,
        (uint8_t*)piexels + pitch* m_imageHeight + ((pitch >> 1) * (m_imageHeight >> 1))
    };

    for (int i = 0; i < m_imageHeight; i++)
    {
        memcpy(yuv[0] + i * pitch, data[0] + i * linesize[0], linesize[0]);
        if (i % 2 == 0)
        {
            memcpy(yuv[1] + (i >> 1) * (pitch >> 1), data[2] + (i >> 1) * linesize[2], linesize[2]);
            memcpy(yuv[2] + (i >> 1) * (pitch >> 1), data[1] + (i >> 1) * linesize[1], linesize[1]);
        }
    }

    SDL_UnlockTexture(m_sdlTexture);
    nRet = SDL_RenderClear(m_sdlRender);
    if (S_OK != nRet)
    {
        const char* pszErr = SDL_GetError();
        LogFileDebug("player.log", "%s line %d, %p %d/%d ret:%d %s\n", __FUNCTION__, __LINE__, this, m_mediaSourceID.nChannelID, m_mediaSourceID.nStreamID, nRet, pszErr);
        return nRet;
    }

    //nRet = SDL_RenderCopy(m_sdlRender, m_sdlTexture, NULL, m_pRenderDestRect);
    nRet = SDL_RenderCopyEx(m_sdlRender, m_sdlTexture, NULL, m_pRenderDestRect, 0, NULL, SDL_FLIP_NONE);
    if (S_OK != nRet)
    {
        const char* pszErr = SDL_GetError();
        LogFileDebug("player.log", "%s line %d, %p %d/%d ret:%d %s\n", __FUNCTION__, __LINE__, this, m_mediaSourceID.nChannelID, m_mediaSourceID.nStreamID, nRet, pszErr);
        return nRet;
    }

    SDL_RenderPresent(m_sdlRender);
    return S_OK;
}

void SDLRender::Close()
{
    //SDL_CloseAudio();
    SDL_DestroyTexture(m_sdlTexture);
    m_sdlTexture = NULL;
    SDL_DestroyRenderer(m_sdlRender);
    m_sdlRender = NULL;
    SDL_DestroyWindow(m_sdlWindow);
    m_sdlWindow = NULL;
    //SDL_Quit();

    m_hDisplayWindow = 0;
    m_pRenderDestRect = NULL;
    m_imageWidth = 0;
    m_imageHeight = 0;
    LogFileDebug("player.log", "%s line %d, %p %d/%d\n", __FUNCTION__, __LINE__, this, m_mediaSourceID.nChannelID, m_mediaSourceID.nStreamID);
}

#endif