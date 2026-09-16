/*!
 *	@file   debug.h
 *	@brief  debug Header file.
 *	@author Your Name
 *  @date   2026/04/03
 *
 */


// #pragma once
#ifndef DEBUG_H
#define DEBUG_H

#ifdef __cplusplus
extern "C" {
#endif

#ifdef _WIN32
#include <stdlib.h>
#include <stdint.h>

typedef	uint8_t		u8;	    /**< Unsigned 8 bit value	*/
typedef	uint16_t	u16;	/**< Unsigned 16 bit value	*/
typedef	uint32_t	u32;	/**< Unsigned 32 bit value	*/
typedef	int8_t		s8;	    /**< Signed 8 bit value	*/
typedef	int16_t		s16;	/**< Signed 16 bit value	*/
typedef	int32_t		s32;	/**< Signed 32 bit value	*/
#endif //! _WIN32

#include <string.h>
extern /*char **/void sprintb(char *buf, unsigned int v);


//! mGBA Debug Logging
#define REG_LOG_ENABLE		(vu32*)(0x4FFF780)
#define REG_LOG_BUFFER		(vu32*)(0x4FFF600)
#define REG_LOG_SEND		(vu32*)(0x4FFF700)

#define REG_LOG_ENABLE		(vu32*)(0x4FFF780)
#define REG_LOG_BUFFER		(vu32*)(0x4FFF600)
#define REG_LOG_SEND		(vu32*)(0x4FFF700)
#define MGBA_LOG_MAX_LINE	256

#define ERROR				0x101
#define WARNING				0x102
#define INFO 				0x103
#define DEBUG 				0x104

extern void mgbalog(u32 level, const char *msg);
extern void vbalog(char* buf);
extern void mappylog(char* buf);


//! Each Debug value(各デバッグ値)
#define TET_START_LV	4	//! ゲーム開始時のレベル(0から19)
#define TET_CUR_X   	0//3	//! (位置):X(0-9)
#define TET_CUR_Y   	0//5	//! (位置):Y(0-24)
#define TET_PTN	    	0//1	//! (形) tetriminos_date.h - tetpat を参照する



#ifdef __cplusplus
};
#endif //! __cplusplus
#endif //! DEBUG_H
