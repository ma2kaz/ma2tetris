<<<<<<< HEAD
/*!
 *	@file   debug.cpp
 *	@brief  debug source file.
 *	@author Your Name
 *  
 *
 */


#include <gba.h>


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












=======
/*!
 *	@file   debug.cpp
 *	@brief  debug source file.
 *	@author Your Name
 *  
 *
 */


#include <gba.h>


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












>>>>>>> 7a597f67b01faba60b5b546452ab24bfdb597044
