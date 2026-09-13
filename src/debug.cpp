/*!
 *	@file   debug.cpp
 *	@brief  debug source file.
 *	@author Your Name
 *  
 *
 */


#ifdef _WIN32

#include <debug.h>
void mgbalog(u32 level,const char *msg)
{
}

#else
#include <gba.h>
#include <debug.h>

#include <string.h> // memcpy を使うために必要


void sprintb(char *buf, unsigned int v)
{
	u16 INT_BIT = 16;;
	u16 mask = (int)1 << (INT_BIT - 1);
	char *p = buf;

	do *p++ = mask & v ? '1' : '0';
	while (mask >>= 1);
	*p = '\0';

//	return buf;
}


/*!
 *  @fn     mgbalog
 *  @brief  Debug logging function for MGBA
 *  @param  level - log level
 * 			(debug.h: ERROR(0x101), WARNING(0x102), INFO(0x103), DEBUG(0x104))
 *  @param  msg - message to log
 *
 */
void mgbalog(u32 level, const char *msg)
{
    *REG_LOG_ENABLE = 0xC0DE;
    // msg の実際の長さだけを安全にコピーし、最大サイズを超えないようにする
    strncpy((char *)REG_LOG_BUFFER, msg, MGBA_LOG_MAX_LINE - 1);
    // 文字列の終端に必ずヌル文字(\0)を入れて安全性を保証する
    ((char *)REG_LOG_BUFFER)[MGBA_LOG_MAX_LINE - 1] = '\0';
    *REG_LOG_SEND = level;
}


/*!
 *  @fn     vbalog
 *  @brief  Debug logging function for VBA
 *  @param  buf - buffer containing the debug message
 *
 */
void vbalog(char* buf)
{
	asm("mov r0, %0\n"
		"swi 0xff" 
		:: "r"(buf) : "r0");
}


/*!
 *  @fn     mappylog
 *  @brief  Debug logging function for map data
 *  @param  buf - buffer containing the debug message
 *
 */
void mappylog(char* buf)
{
/*	asm(
        "mov r2, %0\n"
        "ldr r0, =0xc0ded00d\n"
        "and r0, r0" 
        :: "r"(buf) : "r2", "r0"
    );
*/

	unsigned int magic = 0xc0ded00d;
	asm(
		"mov r2, %0\n"
		"mov r0, %1\n"
		"and r0, r0"
		:: "r"(buf), "r"(magic) : "r2", "r0"
    );
}




/*!
 *  @fn
 *  @brief  BGx_CHAR_PALETTE
 *  @param  u8 ... マップ番号(0x6000000 以降 +0800h 毎にマップの番号が変わる)
 *
 */
// 例：gritが出力した bg1_map を、パレット1(16-31)を使ってVRAM(SBB 30)に転送
/*
void BGx_CHAR_PALETTE( u8 n, const unsigned short *Map, u8 bank )
{
    int i;
    u16 *vram_map = (u16*)SCREEN_BASE_BLOCK( n );
    for( i = 0; i < 32 * 32; i++) {
        // 元のタイル番号(0-1023)に、パレット番号1(1 << 12)を合成して書き込む
        vram_map[i] = Map[i] | CHAR_PALETTE(bank); 
    }
}
*/
#endif //! _WIN32
