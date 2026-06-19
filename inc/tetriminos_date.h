/*!
 *  @file   tetriminos_date.h
 *	@brief  tetriminos_date source file.
 *	@author ma2
 *  @date   2026-01-30
 *
 */


// #pragma once
#ifndef TETRIMINOS_DATE_H
#define TETRIMINOS_DATE_H

#ifdef __cplusplus
extern "C" {
#endif

#ifdef _WIN32
#include "debug.h"
#else
#include "ma2tetris.h"
#include "fixed.h"
#endif //! _WIN32


//! (資料)各テトリミノの起動位置についての定義
//! https://harddrop.com/wiki/SRS
//! I - 0,1,2.3 / 水色
//! O - 4 / 黄、
//! S - 5,6 / 緑
//! Z - 7,8 / 赤
//! J - 9,10,11,12 / 青
//! L - 13,14,15,16 / 橙
//! T - 17,18,19,20 / 紫


//! 各テトリミノの基本形状データの定義(uTetrimino配列のインデックス)
#define T_I_BASE           0    //! I - 0,1,2,3
#define T_O_BASE           4    //! O - 4
#define T_S_BASE           5    //! S - 5,6
#define T_Z_BASE           7    //! Z - 7,8
#define T_J_BASE           9    //! J - 9,10,11,12
#define T_L_BASE          13    //! L - 13,14,15,16
#define T_T_BASE          17    //! T - 17,18,19,20
#define T_END             21    //! 終端

//! テトリミノの表示サイズ
#define T_DOT              8


//! 各テトリミノの回転形状データ数
#define T_I_ROTATE_NUM     4
#define T_O_ROTATE_NUM     1
#define T_S_ROTATE_NUM     2
#define T_Z_ROTATE_NUM     2
#define T_J_ROTATE_NUM     4
#define T_L_ROTATE_NUM     4
#define T_T_ROTATE_NUM     4


#define TET_ALL_PATTERNS        22

#define TET_PATTERNS_I          4
#define TET_PATTERNS_O          1
#define TET_PATTERNS_S          2
#define TET_PATTERNS_Z          2
#define TET_PATTERNS_J          4
#define TET_PATTERNS_L          4
#define TET_PATTERNS_T          4

#define TET_BASE_I              0
#define TET_BASE_O              4
#define TET_BASE_S              5
#define TET_BASE_Z              7
#define TET_BASE_J              9
#define TET_BASE_L              13
#define TET_BASE_T              17

#define TET_COLOR_I             0
#define TET_COLOR_O             1
#define TET_COLOR_S             2
#define TET_COLOR_Z             3
#define TET_COLOR_J             4
#define TET_COLOR_L             5
#define TET_COLOR_T             6
#define TET_COLOR_GRAY          7

#define TET_SQUARE_SIZE         4
#define TET_SQUARE_SIZE_X       4
#define TET_SQUARE_SIZE_Y       4

#define TET_SRT_MAX             4


#define TET_LEVEL_MIN           1
#define TET_LEVEL_MAX           20

extern const u16 uTetrimino[ TET_ALL_PATTERNS ];
#ifdef _WIN32
#else
extern const u16 uFall_table[ TET_LEVEL_MAX + 1 ];

//extern const fixed fixGravityTable[ TET_LEVEL_MAX + 1 ];

extern const Fixed fixTable[ TET_LEVEL_MAX + 1 ];
#endif //! _WIN32
extern const s16 uGravitrTable[TET_LEVEL_MAX + 1];

typedef struct tagTETPTN{
    u16 uBase;
    u16 uPtn;
    u16 uColor;
} TETPTN, *LPTETPTN;

const TETPTN tetpat[ 8 ] = {
    { TET_BASE_I, TET_PATTERNS_I, TET_COLOR_I },
    { TET_BASE_O, TET_PATTERNS_O, TET_COLOR_O },
    { TET_BASE_S, TET_PATTERNS_S, TET_COLOR_S },
    { TET_BASE_Z, TET_PATTERNS_Z, TET_COLOR_Z },
    { TET_BASE_J, TET_PATTERNS_J, TET_COLOR_J },
    { TET_BASE_L, TET_PATTERNS_L, TET_COLOR_L },
    { TET_BASE_T, TET_PATTERNS_T, TET_COLOR_T },
};


//! 盤面・底辺(2進数)
#define TET_FIELD               0b1111100000000001
#define TET_FIELD_MASK          0b0000011111111110
#define TET_BTM                 0xffff


/*!
 *  スコア表(例)
 *    Lv. 1  40点
 *    Lv. 2  80点
 *    Lv. 3 120点
 *    Lv. 4 160点
 *    Lv. 5 200点
 *    Lv. 6 240点
 *    Lv. 7 280点
 *    Lv. 8 320点
 *    Lv. 9 360点
 *    Lv.10 400点
 *    Lv.11 440点
 *    Lv.12 480点
 *    Lv.13 520点
 *    Lv.14 560点
 *    Lv.15 600点
 *    Lv.16 640点
 *    Lv.17 680点
 *    Lv.18 720点
 *    Lv.19 760点
 *    Lv.20 800点
 *
 */



#ifdef __cplusplus
};
#endif //! __cplusplus
#endif //! TETRIMINOS_DATE_H
