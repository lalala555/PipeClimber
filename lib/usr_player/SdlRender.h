#ifndef _SDL_RENDER_H_
#define _SDL_RENDER_H_


#ifdef WIN32

#include "SDL.h"
#include "TcUnsMutex.h"
#include "UsrDomain.h"

class SDLRender
{
public:
    SDLRender();
    virtual ~SDLRender(void);

    static void EnableHardwareAcceleration(bool enable);

    int InitVideo(HWND hDisplayWindow);
    void SetMediaSourceID(const TsMediaSourceID& mediaSourceID);

    void ResizeWindow(int wndWidth, int wndHeight);
    int Play(BYTE** data, int* linesize, int imageWidth, int imageHeight);

    void SetStretch(bool p_bStretch);
    void Close();

private:
    static int InitSDL();
    static void UninitSDL();

private:
    int CreateRenderer();
    int CreateTexture(int imageWidth, int imageHeight);
    int Display(BYTE** data, int* linesize);

    void SetFullScreenRect(int w, int h);
    void SetImageScaleRect(int w, int h);

private:
    static bool    m_bEnableHardwareAcceleration;       //是否启动硬件加速渲染
    static char    m_nSdlRef;                           //Sdl全局初始化计数

    TsMediaSourceID m_mediaSourceID;    //媒体源ID

    TcUnsMutex		m_mutex;        //资源锁
    HWND            m_hDisplayWindow;   //外部窗口句柄
    SDL_Window*		m_sdlWindow;    //渲染窗口
    SDL_Renderer*	m_sdlRender;    //渲染器
    SDL_Texture*	m_sdlTexture;   //纹理

    int				m_imageWidth;   //图像宽度
    int				m_imageHeight;  //图像高度

    SDL_Rect		m_renderImageScale; //图像比例
    SDL_Rect		m_renderFullScreen; //全屏
    SDL_Rect*		m_pRenderDestRect;
};

#endif

#endif

