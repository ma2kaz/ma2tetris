<<<<<<< HEAD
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

#include "ma2tetris.h"
#include "fixed.h"



//! (資料)各テトリミノの起動位置についての定義
//! https://harddrop.com/wiki/SRS
//! I - 0,1 / 水色
//! O - 2 / 黄、
//! S - 3,4 / 緑
//! Z - 5,6 / 赤
//! J - 7,8,9,10 / 青
//! L - 11,12,13,14 / 橙
//! T - 15,16,17,18 / 紫


//! 各テトリミノの基本形状データの定義(uTetrimino配列のインデックス)
#define T_I_BASE           0    //! I - 0,1
#define T_O_BASE           2    //! O - 2
#define T_S_BASE           3    //! S - 3,4
#define T_Z_BASE           5    //! Z - 5,6
#define T_J_BASE           7    //! J - 7,8,9,10
#define T_L_BASE          11    //! L - 11,12,13,14
#define T_T_BASE          15    //! T - 15,16,17,18
#define T_END             19    //! 終端

//! テトリミノの表示サイズ
#define T_DOT              8


//! 各テトリミノの回転形状データ数
#define T_I_ROTATE_NUM     2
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
extern const u16 uFall_table[ TET_LEVEL_MAX + 1 ];

extern const s16 uGravitrTable[ TET_LEVEL_MAX + 1 ];
//extern const fixed fixGravityTable[ TET_LEVEL_MAX + 1 ];

extern const Fixed fixTable[ TET_LEVEL_MAX + 1 ];

typedef struct {
    u16 uBase;
    u16 uPtn;
    u16 uColor;
} TETPTN;

const TETPTN tetpat[ 8 ] = {
    { TET_BASE_I, TET_PATTERNS_I, TET_COLOR_I },
    { TET_BASE_O, TET_PATTERNS_O, TET_COLOR_O },
    { TET_BASE_S, TET_PATTERNS_S, TET_COLOR_S },
    { TET_BASE_Z, TET_PATTERNS_Z, TET_COLOR_Z },
    { TET_BASE_J, TET_PATTERNS_J, TET_COLOR_J },
    { TET_BASE_L, TET_PATTERNS_L, TET_COLOR_L },
    { TET_BASE_T, TET_PATTERNS_T, TET_COLOR_T },
};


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
=======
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

#include "ma2tetris.h"
#include "fixed.h"



//! (資料)各テトリミノの起動位置についての定義
//! https://harddrop.com/wiki/SRS
//! I - 0,1 / 水色
//! O - 2 / 黄、
//! S - 3,4 / 緑
//! Z - 5,6 / 赤
//! J - 7,8,9,10 / 青
//! L - 11,12,13,14 / 橙
//! T - 15,16,17,18 / 紫


//! 各テトリミノの基本形状データの定義(uTetrimino配列のインデックス)
#define T_I_BASE           0    //! I - 0,1
#define T_O_BASE           2    //! O - 2
#define T_S_BASE           3    //! S - 3,4
#define T_Z_BASE           5    //! Z - 5,6
#define T_J_BASE           7    //! J - 7,8,9,10
#define T_L_BASE          11    //! L - 11,12,13,14
#define T_T_BASE          15    //! T - 15,16,17,18
#define T_END             19    //! 終端

//! テトリミノの表示サイズ
#define T_DOT              8


//! 各テトリミノの回転形状データ数
#define T_I_ROTATE_NUM     2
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
extern const u16 uFall_table[ TET_LEVEL_MAX + 1 ];

extern const s16 uGravitrTable[ TET_LEVEL_MAX + 1 ];
//extern const fixed fixGravityTable[ TET_LEVEL_MAX + 1 ];

extern const Fixed fixTable[ TET_LEVEL_MAX + 1 ];

typedef struct {
    u16 uBase;
    u16 uPtn;
    u16 uColor;
} TETPTN;

const TETPTN tetpat[ 8 ] = {
    { TET_BASE_I, TET_PATTERNS_I, TET_COLOR_I },
    { TET_BASE_O, TET_PATTERNS_O, TET_COLOR_O },
    { TET_BASE_S, TET_PATTERNS_S, TET_COLOR_S },
    { TET_BASE_Z, TET_PATTERNS_Z, TET_COLOR_Z },
    { TET_BASE_J, TET_PATTERNS_J, TET_COLOR_J },
    { TET_BASE_L, TET_PATTERNS_L, TET_COLOR_L },
    { TET_BASE_T, TET_PATTERNS_T, TET_COLOR_T },
};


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
>>>>>>> 7a597f67b01faba60b5b546452ab24bfdb597044
