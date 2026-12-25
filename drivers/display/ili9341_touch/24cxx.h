#ifndef __24CXX_H__
#define __24CXX_H__
/*****************************************
			本驱动文件仅适配HAL库版本
******************************************/
#include "main.h"
#include <stdbool.h>
#include <stdint.h>
 
 
#define AT24C01		127
#define AT24C02		255
#define AT24C04		511
#define AT24C08		1023
#define AT24C16		2047
#define AT24C32		4095
#define AT24C64	    8191
#define AT24C128	16383
#define AT24C256	32767  
//我使用的是AT24C128
#define EE_TYPE AT24C128
 
 
uint8_t HAL_AT24CXX_ReadOneByte(uint16_t ReadAddr);
 
uint8_t HAL_AT24CXX_WriteOneByte(uint16_t WriteAddr,uint8_t WriteData);
 
//void HAL_AT24CXX_WriteLenByte(uint16_t WriteAddr,uint8_t *pData,uint8_t dataLen);
//void HAL_AT24CXX_ReadLenByte(uint16_t ReadAddr,uint8_t *pData,uint8_t dataLen);
uint32_t AT24CXX_ReadLenByte(uint16_t ReadAddr,uint8_t dataLen);
void AT24CXX_WriteLenByte(uint16_t WriteAddr,uint32_t DataToWrite,uint8_t Len);
 
bool HAL_AT24CXX_Check(void);
void HAL_AT24CXX_Init(void);
#endif
 
 