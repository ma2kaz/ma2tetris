/*!
 *
 *
 */


#include "ma2tetris.h"

//! Maxmodの同時発音数の定義
#define MAXMOD_CHANNELS 12




//! Maxmodの初期化
void initAudio( void )
{
    //! サウンドバンクの初期化
    //! PCMサウンド(DirectSound): チャンネル数 -> 1〜12
    mmInitDefault( (mm_addr)soundbank_bin, MAXMOD_CHANNELS );
//    mmStart( MOD_MILKY, MM_PLAY_LOOP );
}

/*!
 *
 *
 */


#include "ma2tetris.h"

//! Maxmodの同時発音数の定義
#define MAXMOD_CHANNELS 12




//! Maxmodの初期化
void initAudio( void )
{
    //! サウンドバンクの初期化
    //! PCMサウンド(DirectSound): チャンネル数 -> 1〜12
    mmInitDefault( (mm_addr)soundbank_bin, MAXMOD_CHANNELS );
//    mmStart( MOD_MILKY, MM_PLAY_LOOP );
}

 