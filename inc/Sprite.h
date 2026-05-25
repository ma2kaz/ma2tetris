<<<<<<< HEAD
/*!
 *  @file       Sprite.h
 *  @brief      Sprite header file.
 *  @author     Your Name
 *  @date       2026-03-30
 *  @details    This file contains project-wide definitions and includes.
 *
 *
 */


#ifndef SPRITE_H
#define SPRITE_H

#ifdef __cplusplus
extern "C" {
#endif

#include "gba_sprites.h"


//! 
#define SPT_X           0x01ff
#define SPT_Y           0x00ff
#define SPT_CHAR        0x03ff

#define SPT_VISIBLE     0       //! 0:表示する
#define SPT_DISABLE     1       //! 1:表示しない

#define SPT_COLOR_16    0       //! 16色モードを設定(== OBJ_256_COLOR を落とす)
#define SPT_COLOR_256   1       //! 256色モードを設定

#define SPT_SQUARE      0       //! 正方形
#define SPT_WIDE        1       //! 横長
#define SPT_TALL        2       //! 縦長

#define SPT_HFLIP       1       //! 水平反転
#define SPT_VFLIP       1       //! 垂直反転

#define SPT_SIZE_0      0       //! サイズコード 0
#define SPT_SIZE_1      1       //! サイズコード 1
#define SPT_SIZE_2      2       //! サイズコード 2
#define SPT_SIZE_3      3       //! サイズコード 3

#define SPT_PRIORITY_0  0       //! 最戦前
#define SPT_PRIORITY_1  1       //! 前
#define SPT_PRIORITY_2  2       //! 後
#define SPT_PRIORITY_3  3       //! 奥


//! 使用する範囲などを定義する構造体
typedef struct {
    u16 start;
    u16 end;
} OAMRNG;



//! libgba 内 gba_base.h: OAMの構造体(Sprite定義版)
extern Sprite* OAMSpt;
//#define	OAMSpt  	((Sprite*)0x07000000)    //! OAMの先頭アドレス


//! 
extern void SetOAM_Move( int n, int nX, int nY );
extern void SetOAM_Disable( int n, int nDisable );
extern void SetOAM_Color( int n, int nPal );
extern void SetOAM_Palette( int n, int nPalIndex );
extern void SetOAM_Shape( int n, int nShape );
extern void SetOAM_Size( int n, int nSize );
extern void SetOAM_Flip( int n, int nHFlip, int nVFlip );
extern void SetOAM_Char( int n, int nChr );
extern void SetOAM_Priority( int n, int nPriority );



// --------------------------------------------------------------------------
#ifdef __cplusplus
};
#endif //! __cplusplus
#endif //! SPRITE_H

=======
/*!
 *  @file       Sprite.h
 *  @brief      Sprite header file.
 *  @author     Your Name
 *  @date       2026-03-30
 *  @details    This file contains project-wide definitions and includes.
 *
 *
 */


#ifndef SPRITE_H
#define SPRITE_H

#ifdef __cplusplus
extern "C" {
#endif

#include "gba_sprites.h"


//! 
#define SPT_X           0x01ff
#define SPT_Y           0x00ff
#define SPT_CHAR        0x03ff

#define SPT_VISIBLE     0       //! 0:表示する
#define SPT_DISABLE     1       //! 1:表示しない

#define SPT_COLOR_16    0       //! 16色モードを設定(== OBJ_256_COLOR を落とす)
#define SPT_COLOR_256   1       //! 256色モードを設定

#define SPT_SQUARE      0       //! 正方形
#define SPT_WIDE        1       //! 横長
#define SPT_TALL        2       //! 縦長

#define SPT_HFLIP       1       //! 水平反転
#define SPT_VFLIP       1       //! 垂直反転

#define SPT_SIZE_0      0       //! サイズコード 0
#define SPT_SIZE_1      1       //! サイズコード 1
#define SPT_SIZE_2      2       //! サイズコード 2
#define SPT_SIZE_3      3       //! サイズコード 3

#define SPT_PRIORITY_0  0       //! 最戦前
#define SPT_PRIORITY_1  1       //! 前
#define SPT_PRIORITY_2  2       //! 後
#define SPT_PRIORITY_3  3       //! 奥


//! 使用する範囲などを定義する構造体
typedef struct {
    u16 start;
    u16 end;
} OAMRNG;



//! libgba 内 gba_base.h: OAMの構造体(Sprite定義版)
extern Sprite* OAMSpt;
//#define	OAMSpt  	((Sprite*)0x07000000)    //! OAMの先頭アドレス


//! 
extern void SetOAM_Move( int n, int nX, int nY );
extern void SetOAM_Disable( int n, int nDisable );
extern void SetOAM_Color( int n, int nPal );
extern void SetOAM_Palette( int n, int nPalIndex );
extern void SetOAM_Shape( int n, int nShape );
extern void SetOAM_Size( int n, int nSize );
extern void SetOAM_Flip( int n, int nHFlip, int nVFlip );
extern void SetOAM_Char( int n, int nChr );
extern void SetOAM_Priority( int n, int nPriority );



// --------------------------------------------------------------------------
#ifdef __cplusplus
};
#endif //! __cplusplus
#endif //! SPRITE_H

>>>>>>> 7a597f67b01faba60b5b546452ab24bfdb597044
