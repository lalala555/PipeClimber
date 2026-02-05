#ifndef _H264_HELPER_H_
#define _H264_HELPER_H_

//https://blog.csdn.net/gangyankui7140/article/details/75051727

typedef  unsigned int uint;
typedef  unsigned char uchar;
typedef  unsigned long ulong;

bool h264_decode_sps(uchar* buf, uint nLen, uint& width, uint& height, uint& fps);

#endif //_H264_HELPER_H_