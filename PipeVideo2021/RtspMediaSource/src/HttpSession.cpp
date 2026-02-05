#include "HttpSession.h"
#include <memory.h>
#include <string.h>

#include "SrodError.pb.h"
#include "mongoose.h"
#include <chrono>

static const char* s_url = "http://192.168.16.251:8080/";
static const char* s_post_data = NULL;      // POST data
static const uint64_t s_timeout_ms = 1500;  // Connect timeout in milliseconds

FILE* g_pf = NULL;
char g_sz[204800] = { 0 };
int g_pos = 0;
char szTimestamp[64] = { 0 };
FrameHead m_head;
int long1 = 0;
SrodFrame m_frame;
int picCount = 0;

std::string g_cache_mjpg;
int g_head_len = 0;
int g_jpg_len = 0;
int g_packet_len = 0;
std::string boundary = "\r\n--boundarydonotcross\r\n"; //结束字符串
bool g_recv_head = false;
long long g_last_timestamp = 0;
int g_diff_timestamp = 0;
int count = 0;
// Print HTTP response and signal that we're done
static void fn1(struct mg_connection* c, int ev, void* ev_data, void* fn_data)
{
    if (ev == MG_EV_OPEN)
    {
        printf("%d MG_EV_OPEN\n", __LINE__);
        // Connection created. Store connect expiration time in c->label
        *(uint64_t*)c->data = mg_millis() + s_timeout_ms;
    }
    else if (ev == MG_EV_POLL)
    {
        //printf("%d MG_EV_POLL\n", __LINE__);
        if (mg_millis() > *(uint64_t*)c->data &&
                (c->is_connecting || c->is_resolving))
            mg_error(c, "Connect timeout");
    }
    else if (ev == MG_EV_CONNECT)
    {
        printf("%d MG_EV_CONNECT\n", __LINE__);
        // Connected to server. Extract host name from URL
        struct mg_str host = mg_url_host(s_url);

        // If s_url is https://, tell client connection to use TLS
        /*if (mg_url_is_ssl(s_url))
        {
        	struct mg_tls_opts opts = {.ca = "ca.pem", .srvname = host};
        	mg_tls_init(c, &opts);
        }*/

        // Send request
        // int content_length = s_post_data ? strlen(s_post_data) : 0;
        mg_printf(c,
                  "GET /?action=stream HTTP/1.1\r\n"
                  "Host: 192.168.16.251:8080\r\n"
                  "Connection: keep-alive\r\n"
                  "User-Agent:srod_test\r\n"
                  "Accept: image/webp,image/apng,image/svg+xml,image/*,*/*;q=0.8\r\n"
                  "Referer: http://192.168.16.251:8080/\r\n"
                  "Accept-Encoding: gzip, deflate\r\n"
                  "Accept-Language: zh-CN,zh;q=0.9,en;q=0.8,en-GB;q=0.7,en-US;q=0.6\r\n"
                  "\r\n");
        mg_send(c, "", 0);
    }
    else if (ev == MG_EV_HTTP_MSG)
    {
        printf("%d MG_EV_HTTP_MSG\n", __LINE__);
        // Response is received. Print it
        struct mg_http_message* hm = (struct mg_http_message*) ev_data;
        printf("%.*s", (int)hm->message.len, hm->message.ptr);
        c->is_closing = 1;         // Tell mongoose to close this connection
        *(bool*)fn_data = true;   // Tell event loop to stop
    }
    else if (ev == MG_EV_ERROR)
    {
        printf("%d MG_EV_ERROR\n", __LINE__);
        *(bool*)fn_data = true;   // Error, tell event loop to stop
    }
    else if (ev == MG_EV_READ)
    {
        struct mg_str* str = (struct mg_str*) ev_data;
        printf("%s %d MG_EV_READ len:%d\n", __FUNCTION__, __LINE__, str->len);
    }
    else if (ev == MG_EV_HTTP_CHUNK)
    {
        struct mg_http_message* hm = (struct mg_http_message*) ev_data;
        printf("%s %d MG_EV_HTTP_CHUNK %d\n", __FUNCTION__, __LINE__, (int)hm->chunk.len);
        //  mg_http_delete_chunk(c, hm);

    }
}
static void fn(struct mg_connection* c, int ev, void* ev_data, void* fn_data)
{
    if (ev == MG_EV_OPEN)
    {
        printf("%d MG_EV_OPEN\n", __LINE__);
        // Connection created. Store connect expiration time in c->label
        *(uint64_t*)c->data = mg_millis() + s_timeout_ms;
    }
    else if (ev == MG_EV_POLL)
    {
        //printf("%d MG_EV_POLL\n", __LINE__);
        if (mg_millis() > *(uint64_t*)c->data &&
                (c->is_connecting || c->is_resolving))
            mg_error(c, "Connect timeout");
    }
    else if (ev == MG_EV_CONNECT)
    {
        printf("%d MG_EV_CONNECT\n", __LINE__);
        // Connected to server. Extract host name from URL
        struct mg_str host = mg_url_host(s_url);

        // If s_url is https://, tell client connection to use TLS
        /*if (mg_url_is_ssl(s_url))
        {
        	struct mg_tls_opts opts = {.ca = "ca.pem", .srvname = host};
        	mg_tls_init(c, &opts);
        }*/

        // Send request
        // int content_length = s_post_data ? strlen(s_post_data) : 0;
        mg_printf(c,
                  "GET /?action=stream HTTP/1.1\r\n"
                  "Host: 192.168.16.251:8080\r\n"
                  "Connection: keep-alive\r\n"
                  "User-Agent:srod_test\r\n"
                  "Accept: image/webp,image/apng,image/svg+xml,image/*,*/*;q=0.8\r\n"
                  "Referer: http://192.168.16.251:8080/\r\n"
                  "Accept-Encoding: gzip, deflate\r\n"
                  "Accept-Language: zh-CN,zh;q=0.9,en;q=0.8,en-GB;q=0.7,en-US;q=0.6\r\n"
                  "\r\n");
        mg_send(c, "", 0);
    }
    else if (ev == MG_EV_HTTP_MSG)
    {
        printf("%d MG_EV_HTTP_MSG\n", __LINE__);
        // Response is received. Print it
        struct mg_http_message* hm = (struct mg_http_message*) ev_data;
        printf("%.*s", (int)hm->message.len, hm->message.ptr);
        c->is_closing = 1;         // Tell mongoose to close this connection
        *(bool*)fn_data = true;   // Tell event loop to stop
    }
    else if (ev == MG_EV_ERROR)
    {
        printf("%d MG_EV_ERROR\n", __LINE__);
        *(bool*)fn_data = true;   // Error, tell event loop to stop
    }
    else if (ev == MG_EV_READ)
    {
        struct mg_str* str = (struct mg_str*) ev_data;
        printf("%s %d MG_EV_READ len:%d\n", __FUNCTION__, __LINE__, str->len);
    }
    else if (ev == MG_EV_HTTP_CHUNK)
    {
        struct mg_http_message* hm = (struct mg_http_message*) ev_data;
        printf("%s %d MG_EV_HTTP_CHUNK %d\n", __FUNCTION__, __LINE__, (int)hm->chunk.len);

        std::string tmp(hm->chunk.ptr, hm->chunk.len);
        g_cache_mjpg += tmp;

        mg_http_delete_chunk(c, hm);

        if (!g_recv_head)
        {
            //判断是否接收到完整的头部
            std::string head_delimiter = "\r\n\r\n";
            //         int pos = g_cache_mjpg.find_first_of(head_delimiter);
            //         if (std::string::npos == pos)
            //             return;

            char* rn = strstr(&g_cache_mjpg[0], head_delimiter.c_str());
            if (NULL == rn)
                return;

            /*time_t t;
            t = time(NULL);
            tm tt;
            localtime_s(&tt, &t);*/
            //log("./media.log", " ****************** tcp recv  %d picCount: %s", hm->chunk.len, g_cache_mjpg.c_str());
            //log("./media.log", " time:%d/%d/%d %d:%d:%d\n", tt.tm_year + 1900, tt.tm_mon, tt.tm_mday, tt.tm_hour, tt.tm_min, tt.tm_sec);

            int pos = rn - &g_cache_mjpg[0];
            g_head_len = pos + 4;

            //获取图片长度
            const char* content_length = "Content-Length: ";
            char* begin = strstr(&g_cache_mjpg[0], content_length);
            begin += strlen(content_length);
            char* end = strstr(begin, "\r\n");
            char szLen[32] = { 0 };
            memcpy_s(szLen, 32, begin, end - begin);
            g_jpg_len = atoi(szLen);  //图片文件总长度

            //完整数据包的总长度
            g_packet_len = g_head_len + g_jpg_len + boundary.size();
            g_recv_head = true;
        }

        //判断一帧数据包是否完整接收
        if (g_cache_mjpg.size() < g_packet_len)
            return;

        //log("./media.log", " ****************** tcp recv  %d", g_cache_mjpg.size());
        //分离出完整的一帧
        std::string p_packet = g_cache_mjpg.substr(0, g_packet_len);
        std::string g_cache_mjpg_tmp = g_cache_mjpg.substr(g_packet_len);
        g_cache_mjpg = g_cache_mjpg_tmp;

        //log("./media.log", " ****************** tcp recv  %d %d", p_packet.size(), g_cache_mjpg.size());

        char* packet_begin = &p_packet[0];
        //解析头
        const char* timestamp = "X-Timestamp: ";
        char* begin = strstr(packet_begin, timestamp);
        if (begin == NULL)
            return;
        begin += strlen(timestamp);
        char* end = strstr(begin, "\r\n");
        //头解析完毕，创建图片文件
        memcpy_s(szTimestamp, 64, begin, end - begin);
        int timestampNum = atof(szTimestamp) * 1000;

        //解析图片
        char* jpg = packet_begin + g_head_len;
        //拷贝图片数据
        m_frame._frame = const_cast<char*>(jpg);
        m_head._encodingType = ENCODING_MJPEG;
        m_head._frameLen = g_jpg_len;
        m_head._imageWidth = 1600;
        m_head._imageHeight = 1200;
        m_head._frameRate = 25;

        m_head._channelID = 1;
        m_head._streamType = 1;
        m_head._sequenceId = 1;
        m_head._frameType = 1;
        m_head._timestamp = timestampNum;
        m_frame._head = m_head;

        if (g_last_timestamp == 0)
            g_last_timestamp = timestampNum;
        g_diff_timestamp += (timestampNum - g_last_timestamp - 40);
        g_last_timestamp = timestampNum;

        //log("./media.log", " ****************** g_diff_timestamp  %d \r\n", g_diff_timestamp);

        while (g_diff_timestamp >= 40)
        {
            count++;
            for (void* m_dwUser : m_dwUserVec)
                m_cbFrame(&m_frame, m_dwUser);
            g_diff_timestamp -= 40;
        }

        //count++;
        //time_t t;
        //t = time(NULL);
        //tm tt;
        //localtime_s(&tt, &t);
        //// log("./media.log", " ****************** tcp recv  %d picCount: %s", hm->chunk.len, g_cache_mjpg.c_str());
        //log("./media.log", " time:%d/%d/%d %d:%d:%d", tt.tm_year + 1900, tt.tm_mon + 1, tt.tm_mday, tt.tm_hour, tt.tm_min, tt.tm_sec);
        //log("./media.log", " ****************** count: %d \r\n", count);
        for (void* m_dwUser : m_dwUserVec)
            m_cbFrame(&m_frame, m_dwUser);

        memset(&m_frame, 0, sizeof((char*)&m_frame));
        g_head_len = 0;
        g_jpg_len = 0;
        g_packet_len = 0;

        g_recv_head = false;
    }
    else
        printf("%d %d\n", __LINE__, ev);
}


HttpSession::HttpSession()
// : m_scheduler(NULL)
/*, m_env(NULL)
, m_rtspClient(NULL)
, m_funRtspConnected(NULL)
, m_funCbFrame(NULL)
, m_funCbAudioCapture(NULL)
, m_rtspUser(0)
, m_eventLoopWatchVariable(0)
, m_bRequireBackChannel(false)*/

{
    IsConnect = true;
}
HttpSession::~HttpSession()
{
}

void HttpSession::setURL(const char* p_rtspURL, const char* name, const char* pwd)
{
    // m_rtspUrl = std::string(p_rtspURL);
    // m_Authenticator.setUsernameAndPassword(name, pwd);
}

void HttpSession::setRequireBackChannel(bool requireBackChannel)
{
    // m_bRequireBackChannel = requireBackChannel;
}

void HttpSession::setFrameCallback(CallbackConnected cbConnected, CallbackFrame cbFrame, CallbackDataCapture cbAudioCapture, void* user)
{
    m_funRtspConnected  = cbConnected;
    m_funCbFrame        = cbFrame;
    m_funCbAudioCapture = cbAudioCapture;
    m_rtspUser          = user;
}

void HttpSession::setChannelID(int channelID)
{
    m_channelID = channelID;
}

bool HttpSession::start(CallbackFrame p_cbFrame, void* p_dwUser)
{
    m_cbFrame = p_cbFrame;
    if (m_dwUserVec.size() > 0)
    {
        if (p_dwUser != m_dwUserVec.at(0))
            m_dwUserVec.push_back(p_dwUser);
    }
    else
        m_dwUserVec.push_back(p_dwUser);

    m_running = false;
    if (m_dwUserVec.size() == 1)
    {
        m_thread = std::make_shared<std::thread>(&HttpSession::doThread, this);
        m_thread->detach();
    }
    return true;
}

bool HttpSession::stop()
{
    /* m_dwUserVec.erase(std::remove(m_dwUserVec.begin(), m_dwUserVec.end(), p_dwUser),
    				   m_dwUserVec.end());*/
    if (m_dwUserVec.size() > 0)
        m_dwUserVec.pop_back();
    return true;
}

int HttpSession::GetConnect()
{
    int num = 0;
    struct mg_mgr mgr;              // Event manager
    bool done = false;              // Event handler flips it to true
    // if (argc > 1)
    // s_url = argv[1];  // Use URL provided in the command line
    mg_log_set(4);                // Set to 0 to disable debug
    mg_mgr_init(&mgr);              // Initialise event manager
    mg_http_connect(&mgr, s_url, fn1, &done);  // Create client connection
    while (!done)
    {
        mg_mgr_poll(&mgr, 50);      // Infinite event loop
        num++;
        if (num > 200)
            return 0;
    }
    mg_mgr_free(&mgr);
    return -1;
}

int HttpSession::doThread()
{
    g_pos = 0;
    g_recv_head = false;
    g_cache_mjpg = "";
    g_jpg_len = 0;
    g_head_len = 0;
    g_last_timestamp = 0;
    g_diff_timestamp = 0;
    g_packet_len = 0;
    memset(szTimestamp, 0, 64);
    struct mg_mgr mgr;              // Event manager
    bool done = false;              // Event handler flips it to true
    // if (argc > 1)
    // s_url = argv[1];  // Use URL provided in the command line
    mg_log_set(4);                // Set to 0 to disable debug
    mg_mgr_init(&mgr);              // Initialise event manager
    mg_http_connect(&mgr, s_url, fn, &done);  // Create client connection
    // IsConnect = true;
    while (!done)
        mg_mgr_poll(&mgr, 50);      // Infinite event loop
    mg_mgr_free(&mgr);
    // IsConnect = false;// Free resources
    return Srod::Error::SROD_ERR_FAILED;
}