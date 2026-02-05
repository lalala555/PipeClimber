#pragma once
#include <stdio.h>

#define		G711_A_LAW	(0)
#define		G711_MU_LAW	(1)
#define		DATA_LEN	(16)

int PcmEncode_G711(char* a_psrc, char* a_pdst, int in_data_len, unsigned char type);
int PcmDecode_G711(char* a_psrc, char* a_pdst, int in_data_len, unsigned char type);