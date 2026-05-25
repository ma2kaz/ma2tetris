<<<<<<< HEAD
﻿/*!
 *  @file ma2tetris.h
 *  @brief Project header file.
 *  @author Your Name
 *  @date 2026-01-15
 *  @details This file contains project-wide definitions and includes.
 *
 */


// #pragma once
#ifndef PROJ_H
#define PROJ_H

#ifdef __cplusplus
extern "C" {
#endif

#include <gba_console.h>
#include <gba_video.h>
#include <gba_sprites.h>
#include <gba_input.h>
#include <gba_dma.h>
#include <gba_interrupt.h>
#include <gba_systemcalls.h>

#include <stdio.h>
#include <string.h>

#include <stdlib.h>

#include "common.h"             //! 共通処理
#include "Sprite.h"             //! OAM - Sprite関連の関数群
#include "irq.h"                //! 割り込み関連の関数群
#include "tetriminos_date.h"    //! テトリミノの形状データ
#include "fixed.h"              //! 固定小数点数関連の関数群


//! デバッグ用関数群
#include "debug.h"



//! gritで変換したもの
#include "font_08.h"            //! フォント画像(font_08.png からgritで変換したもの)
#include "logo.h"               //! ロゴ画像(logo.png からgritで変換したもの)
#include "title.h"              //! タイトル画像(title.png からgritで変換したもの)
#include "tabletop.h"           //! テーブルトップ画像(tabletop.png からgritで変換したもの)
#include "objects.h"            //! ゲーム前のカウントダウン等
#include "tetriminos.h"         //! テトリミノ画像(tetriminos.png からgritで変換したもの)



extern void initFont( void );   //! フォント初期化関数のプロトタイプ宣言(src/font.cpp)
//extern void drawChar( char c, int x, int y, int palette );
extern void str8x8( const char* str, int x, int y, int pal );

//! Maxmod関連のインクルード
#include <maxmod.h>				// Maxmod definitions for GBA
#include "soundbank.h"      	// Soundbank definitions
#include "soundbank_bin.h"

//! 音声初期化関数のプロトタイプ宣言(src/audio.c)
extern void initAudio( void );



//! シーン関連のインクルード --------------------------------------------------------------
#include "Scene.h"

extern void SetBGxPos(u16 n, s16 x, s16 y);


//! 
#define MAP00   31
#define MAP01   30
#define MAP02   29
#define MAP03   28



#include "SceneManager.h"

#include "00_logo_mark.h"
#include "01_title.h"
#include "02_main_game.h"



extern SceneManager mgr;

extern LogoScene logo;
extern TitleScene title;
extern MainGameScene mainGame;



//! テトリミノタイル描画関数のプロトタイプ宣言(src/common.cpp)
typedef struct {
    u16 uBase;
    u16 uPtn;
    u16 uColor;
} CURTET;



#ifdef __cplusplus
};
#endif //! __cplusplus
#endif //! PROJ_H
=======
﻿/*!
 *  @file ma2tetris.h
 *  @brief Project header file.
 *  @author Your Name
 *  @date 2026-01-15
 *  @details This file contains project-wide definitions and includes.
 *
 */


// #pragma once
#ifndef PROJ_H
#define PROJ_H

#ifdef __cplusplus
extern "C" {
#endif

#include <gba_console.h>
#include <gba_video.h>
#include <gba_sprites.h>
#include <gba_input.h>
#include <gba_dma.h>
#include <gba_interrupt.h>
#include <gba_systemcalls.h>

#include <stdio.h>
#include <string.h>

#include <stdlib.h>

#include "common.h"             //! 共通処理
#include "Sprite.h"             //! OAM - Sprite関連の関数群
#include "irq.h"                //! 割り込み関連の関数群
#include "tetriminos_date.h"    //! テトリミノの形状データ
#include "fixed.h"              //! 固定小数点数関連の関数群


//! デバッグ用関数群
#include "debug.h"



//! gritで変換したもの
#include "font_08.h"            //! フォント画像(font_08.png からgritで変換したもの)
#include "logo.h"               //! ロゴ画像(logo.png からgritで変換したもの)
#include "title.h"              //! タイトル画像(title.png からgritで変換したもの)
#include "tabletop.h"           //! テーブルトップ画像(tabletop.png からgritで変換したもの)
#include "objects.h"            //! ゲーム前のカウントダウン等
#include "tetriminos.h"         //! テトリミノ画像(tetriminos.png からgritで変換したもの)



extern void initFont( void );   //! フォント初期化関数のプロトタイプ宣言(src/font.cpp)
//extern void drawChar( char c, int x, int y, int palette );
extern void str8x8( const char* str, int x, int y, int pal );

//! Maxmod関連のインクルード
#include <maxmod.h>				// Maxmod definitions for GBA
#include "soundbank.h"      	// Soundbank definitions
#include "soundbank_bin.h"

//! 音声初期化関数のプロトタイプ宣言(src/audio.c)
extern void initAudio( void );



//! シーン関連のインクルード --------------------------------------------------------------
#include "Scene.h"

extern void SetBGxPos(u16 n, s16 x, s16 y);


//! 
#define MAP00   31
#define MAP01   30
#define MAP02   29
#define MAP03   28



#include "SceneManager.h"

#include "00_logo_mark.h"
#include "01_title.h"
#include "02_main_game.h"



extern SceneManager mgr;

extern LogoScene logo;
extern TitleScene title;
extern MainGameScene mainGame;



//! テトリミノタイル描画関数のプロトタイプ宣言(src/common.cpp)
typedef struct {
    u16 uBase;
    u16 uPtn;
    u16 uColor;
} CURTET;



#ifdef __cplusplus
};
#endif //! __cplusplus
#endif //! PROJ_H
>>>>>>> 7a597f67b01faba60b5b546452ab24bfdb597044
