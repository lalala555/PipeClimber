#ifndef _SRODRENDER_H_
#define _SRODRENDER_H_

extern bool g_enableHardwareAcceleration;

#ifdef WIN32

#include "SDL.h"
#include <memory>


class SrodRender
{
private:
    class InitSDL
    {
    public:
        static InitSDL* getInstance();
        ~InitSDL();
    private:
        InitSDL();
    };

    class SdlMutexAutoLock
    {
    public:
        SdlMutexAutoLock(SDL_mutex* p_sdlMutex);

        virtual ~SdlMutexAutoLock();
    private:
        SDL_mutex* m_sdlMutex;
    };

#define  LOCK_SDL_MUTEX(mutex)	SdlMutexAutoLock obj_##mutex(mutex)
public:
    SrodRender(void* p_playWnd);
    virtual ~SrodRender(void);

    int initVideo(void* p_playWnd);
    void resizeWindow(int p_wndWidth, int p_wndHeight);
    void setStretch(bool p_bStretch);

    int play(unsigned char** p_data, int* p_linesize, int p_imageWidth, int p_imageHeight, int encodingType);

    void close();

private:
    int createRenderer();
    int createTexture(int p_imageWidth, int p_imageHeight);
    int display(unsigned char** p_data, int* p_linesize, int encodingType);

    void setFullScreenRect(int p_w, int p_h);
    void setImageScaleRect(int p_w, int p_h);

private:
    void*           m_hDisplayWindow;   //外部窗口句柄
    SDL_mutex*		m_mutex;
    SDL_Window*		m_sdlWindow;    //渲染窗口
    SDL_Renderer*	m_render;    //渲染器
    SDL_Texture*	m_sdlTexture;   //纹理

    int				m_imageWidth;   //图像宽度
    int				m_imageHeight;  //图像高度

    SDL_Rect		m_renderImageScale; //图像比例
    SDL_Rect		m_renderFullScreen; //全屏
    SDL_Rect*		m_pRenderDestRect;
};

#endif


#endif //_SRODRENDER_H_