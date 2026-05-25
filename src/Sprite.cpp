<<<<<<< HEAD
/*!
 *  @file   Sprite.cpp
 *  @brief  Sprite management functions.
 *  @author Your Name
 *  @date   2026-03-30
 *
 */


#include "ma2tetris.h"
#include "Sprite.h"


// --------------------------------------------------------------------------
/*!
 *  ATTR0:
 *   OBJ_Y   			-> 0-7   Y(0-255)
 *   OBJ_ROT_SCALE_ON	-> 8     表示サイズの変更(0=通常サイズ / 1=ダブル)
 *   OBJ_DISABLE		-> 9     OBJ_ROT_SCALE_ON 無効な場合 (0:表示する	/ 1:表示しない)
 *   OBJ_DOUBLE		    -> 9     OBJ_ROT_SCALE_ON 有効な場合 表示サイズの変更(0=通常サイズ / 1=ダブル)
 *   OBJ_MODE           -> 10-11
 *   OBJ_MOSAIC         -> 12
 *   OBJ_16_COLOR       -> 13    (0=16/16)
 *   OBJ_256_COLOR      -> 13    (1=256/1)
 *   OBJ_SHAPE          -> 15-14 (00 Bit) ATTR0_SQUARE
 *                               (01 Bit) ATTR0_WIDE
 *                               (10 Bit) ATTR0_TALL
 * 
 *  ATTR1:
 *   OBJ_X             -> 0-8   X(0-51)           (0-511)
 *   OBJ_ROT_SCALE     -> 9     回転/拡大縮小機能使用時(ATTR0 の、Bit 8 設定時):
 *                               - 回転/拡大縮小パラメータ選択(0～31分画の回転/拡大縮小パラメータから1つを選択します。
 *                     -> 9-11  ATTR"0" の、Bit 8 が ゼロの場合): Not used.
 *   OBJ_HFLIP         -> 12    水平反転(X方向に反転)      (0=Normal, 1=Mirrored)
 *   OBJ_VFLIP         -> 13    Vertical Flip        (0=Normal, 1=Mirrored)
 *   OBJ_SIZE          -> 14-15 OBJ Size               (0..3, depends on OBJ Shape, see Attr 0)
 *     Size | Square | Horizontal | Vertical
 *     ===================================
 *       0  |   8x8  | 16x8       |  8x16
 *       1  | 16x16  | 32x8       |  8x32
 *       2  | 32x32  | 32x16      | 16x32
 *       3  | 64x64  | 64x32      | 32x64
 * 
 *  ATTR2:
 *   OBJ_CHAR          -> 0-9   Character Name          (0-1023=Tile Number)
 *   OBJ_PRIORITY      -> 10-11 Priority relative to BG (0-3; 0=Highest)
 *   OBJ_PALETT        -> 12-15 Palette Number   (0-15) (Not used in 256 color/1 palette mode)
 * 
 */
// --------------------------------------------------------------------------



/*!
 *  @fn
 *  @brief  OAMの位置を設定する関数
 *  @param  n       OAMインデックス
 *  @param  nX      X座標
 *  @param  nY      Y座標
 *
 */
void SetOAM_Move( int n, int nX, int nY )
{
    OAM[ n ].attr1 = (OAM[ n ].attr1 & ~SPT_X) | (nX & SPT_X); // X座標を上書き
    OAM[ n ].attr0 = (OAM[ n ].attr0 & ~SPT_Y) | (nY & SPT_Y); // Y座標を上書き
}


/*!
 *  @fn
 *  @brief  OAMの表示/非表示を設定する関数
 *  @param  n        OAMインデックス
 *  @param  nDisable 0:表示する / 1:表示しない
 *
 */
void SetOAM_Disable( int n, int nDisable )
{
    if( nDisable == 0 ){
        OAM[ n ].attr0 &= ~OBJ_DISABLE;      //! 表示する
    }
    else{
        OAM[ n ].attr0 |= OBJ_DISABLE;       //! 表示しない
    }
}


/*!
 *  @fn
 *  @brief  OAMの色数を設定する関数
 *  @param  n        OAMインデックス
 *  @param  nPal     0:16色 / 1:256色
 *
 */
void SetOAM_Color( int n, int nPal )
{
    if( nPal == 0 ){
        OAM[ n ].attr0 &= ~OBJ_256_COLOR;       //! 16色モードを設定(== OBJ_256_COLOR を落とす)
    }
    else{
        OAM[ n ].attr0 |= OBJ_256_COLOR;        //! 256色モードを設定
    }
}


/*!
 *  @fn
 *  @brief  OAMのパレットを設定する関数(16色モードで使用)
 *  @param  n       OAMインデックス
 *  @param  nIndex  パレットバンクの番号(0-15)
 *
 */
void SetOAM_Palette( int n, int nIndex )
{
    OAM[ n ].attr2 = 
        (OAM[ n ].attr2 & ~OBJ_PALETTE(nIndex)) | 
        ((nIndex << 12) & OBJ_PALETTE(nIndex));
}


/*!
 *  @fn
 *  @brief  OAMの形状を設定する関数
 *  @param  n       OAMインデックス
 *  @param  nShape  形状
 *
 */
void SetOAM_Shape( int n, int nShape )
{
    //! 形状を設定(OBJ_SHAPEはBit 14-15)
    OAM[ n ].attr0 = 
        (OAM[ n ].attr0 & ~OBJ_SHAPE(nShape)) | 
        ((nShape << 14) & OBJ_SHAPE(nShape));
}


/*!
 *  @fn
 *  @brief  OAMのサイズを設定する関数
 *  @param  n       OAMインデックス
 *  @param  nSize   サイズ
 *
 */
void SetOAM_Size( int n, int nSize )
{
    //! サイズを設定(OBJ_SIZEはBit 14-15)
    OAM[ n ].attr1 = 
        (OAM[ n ].attr1 & ~OBJ_SIZE(nSize)) | 
        ((nSize << 14) & OBJ_SIZE(nSize));
}


/*!
 *  @fn
 *  @brief  OAMの反転を設定する関数
 *  @param  n       OAMインデックス
 *  @param  nHFlip  水平反転
 *  @param  nVFlip  垂直反転
 *
 */
void SetOAM_Flip( int n, int nHFlip, int nVFlip )
{
    OAM[ n ].attr1 = (OAM[ n ].attr1 & ~OBJ_HFLIP) | ((nHFlip ? 1 : 0) << 12);
    OAM[ n ].attr1 = (OAM[ n ].attr1 & ~OBJ_VFLIP) | ((nVFlip ? 1 : 0) << 13);
}


/*!
 *  @fn
 *  @brief  OAMのキャラクタを設定する関数
 *  @param  n       OAMインデックス
 *  @param  nChr    キャラクタ番号
 *
 */
void SetOAM_Char( int n, int nChr )
{
    OAM[ n ].attr2 = 
        (OAM[ n ].attr2 & ~OBJ_CHAR(nChr)) | 
        ((nChr << 0) & OBJ_CHAR(nChr));
}


/*!
 *  @fn
 *  @brief  OAMの優先度を設定する関数
 *  @param  n       OAMインデックス
 *  @param  nPriority 優先度(0-3)
 *
 */
void SetOAM_Priority( int n, int nPriority )
{
    OAM[ n ].attr2 = 
        (OAM[ n ].attr2 & ~OBJ_PRIORITY(nPriority)) | 
        ((nPriority << 10) & OBJ_PRIORITY(nPriority));
}



=======
/*!
 *  @file   Sprite.cpp
 *  @brief  Sprite management functions.
 *  @author Your Name
 *  @date   2026-03-30
 *
 */


#include "ma2tetris.h"
#include "Sprite.h"


// --------------------------------------------------------------------------
/*!
 *  ATTR0:
 *   OBJ_Y   			-> 0-7   Y(0-255)
 *   OBJ_ROT_SCALE_ON	-> 8     表示サイズの変更(0=通常サイズ / 1=ダブル)
 *   OBJ_DISABLE		-> 9     OBJ_ROT_SCALE_ON 無効な場合 (0:表示する	/ 1:表示しない)
 *   OBJ_DOUBLE		    -> 9     OBJ_ROT_SCALE_ON 有効な場合 表示サイズの変更(0=通常サイズ / 1=ダブル)
 *   OBJ_MODE           -> 10-11
 *   OBJ_MOSAIC         -> 12
 *   OBJ_16_COLOR       -> 13    (0=16/16)
 *   OBJ_256_COLOR      -> 13    (1=256/1)
 *   OBJ_SHAPE          -> 15-14 (00 Bit) ATTR0_SQUARE
 *                               (01 Bit) ATTR0_WIDE
 *                               (10 Bit) ATTR0_TALL
 * 
 *  ATTR1:
 *   OBJ_X             -> 0-8   X(0-51)           (0-511)
 *   OBJ_ROT_SCALE     -> 9     回転/拡大縮小機能使用時(ATTR0 の、Bit 8 設定時):
 *                               - 回転/拡大縮小パラメータ選択(0～31分画の回転/拡大縮小パラメータから1つを選択します。
 *                     -> 9-11  ATTR"0" の、Bit 8 が ゼロの場合): Not used.
 *   OBJ_HFLIP         -> 12    水平反転(X方向に反転)      (0=Normal, 1=Mirrored)
 *   OBJ_VFLIP         -> 13    Vertical Flip        (0=Normal, 1=Mirrored)
 *   OBJ_SIZE          -> 14-15 OBJ Size               (0..3, depends on OBJ Shape, see Attr 0)
 *     Size | Square | Horizontal | Vertical
 *     ===================================
 *       0  |   8x8  | 16x8       |  8x16
 *       1  | 16x16  | 32x8       |  8x32
 *       2  | 32x32  | 32x16      | 16x32
 *       3  | 64x64  | 64x32      | 32x64
 * 
 *  ATTR2:
 *   OBJ_CHAR          -> 0-9   Character Name          (0-1023=Tile Number)
 *   OBJ_PRIORITY      -> 10-11 Priority relative to BG (0-3; 0=Highest)
 *   OBJ_PALETT        -> 12-15 Palette Number   (0-15) (Not used in 256 color/1 palette mode)
 * 
 */
// --------------------------------------------------------------------------



/*!
 *  @fn
 *  @brief  OAMの位置を設定する関数
 *  @param  n       OAMインデックス
 *  @param  nX      X座標
 *  @param  nY      Y座標
 *
 */
void SetOAM_Move( int n, int nX, int nY )
{
    OAM[ n ].attr1 = (OAM[ n ].attr1 & ~SPT_X) | (nX & SPT_X); // X座標を上書き
    OAM[ n ].attr0 = (OAM[ n ].attr0 & ~SPT_Y) | (nY & SPT_Y); // Y座標を上書き
}


/*!
 *  @fn
 *  @brief  OAMの表示/非表示を設定する関数
 *  @param  n        OAMインデックス
 *  @param  nDisable 0:表示する / 1:表示しない
 *
 */
void SetOAM_Disable( int n, int nDisable )
{
    if( nDisable == 0 ){
        OAM[ n ].attr0 &= ~OBJ_DISABLE;      //! 表示する
    }
    else{
        OAM[ n ].attr0 |= OBJ_DISABLE;       //! 表示しない
    }
}


/*!
 *  @fn
 *  @brief  OAMの色数を設定する関数
 *  @param  n        OAMインデックス
 *  @param  nPal     0:16色 / 1:256色
 *
 */
void SetOAM_Color( int n, int nPal )
{
    if( nPal == 0 ){
        OAM[ n ].attr0 &= ~OBJ_256_COLOR;       //! 16色モードを設定(== OBJ_256_COLOR を落とす)
    }
    else{
        OAM[ n ].attr0 |= OBJ_256_COLOR;        //! 256色モードを設定
    }
}


/*!
 *  @fn
 *  @brief  OAMのパレットを設定する関数(16色モードで使用)
 *  @param  n       OAMインデックス
 *  @param  nIndex  パレットバンクの番号(0-15)
 *
 */
void SetOAM_Palette( int n, int nIndex )
{
    OAM[ n ].attr2 = 
        (OAM[ n ].attr2 & ~OBJ_PALETTE(nIndex)) | 
        ((nIndex << 12) & OBJ_PALETTE(nIndex));
}


/*!
 *  @fn
 *  @brief  OAMの形状を設定する関数
 *  @param  n       OAMインデックス
 *  @param  nShape  形状
 *
 */
void SetOAM_Shape( int n, int nShape )
{
    //! 形状を設定(OBJ_SHAPEはBit 14-15)
    OAM[ n ].attr0 = 
        (OAM[ n ].attr0 & ~OBJ_SHAPE(nShape)) | 
        ((nShape << 14) & OBJ_SHAPE(nShape));
}


/*!
 *  @fn
 *  @brief  OAMのサイズを設定する関数
 *  @param  n       OAMインデックス
 *  @param  nSize   サイズ
 *
 */
void SetOAM_Size( int n, int nSize )
{
    //! サイズを設定(OBJ_SIZEはBit 14-15)
    OAM[ n ].attr1 = 
        (OAM[ n ].attr1 & ~OBJ_SIZE(nSize)) | 
        ((nSize << 14) & OBJ_SIZE(nSize));
}


/*!
 *  @fn
 *  @brief  OAMの反転を設定する関数
 *  @param  n       OAMインデックス
 *  @param  nHFlip  水平反転
 *  @param  nVFlip  垂直反転
 *
 */
void SetOAM_Flip( int n, int nHFlip, int nVFlip )
{
    OAM[ n ].attr1 = (OAM[ n ].attr1 & ~OBJ_HFLIP) | ((nHFlip ? 1 : 0) << 12);
    OAM[ n ].attr1 = (OAM[ n ].attr1 & ~OBJ_VFLIP) | ((nVFlip ? 1 : 0) << 13);
}


/*!
 *  @fn
 *  @brief  OAMのキャラクタを設定する関数
 *  @param  n       OAMインデックス
 *  @param  nChr    キャラクタ番号
 *
 */
void SetOAM_Char( int n, int nChr )
{
    OAM[ n ].attr2 = 
        (OAM[ n ].attr2 & ~OBJ_CHAR(nChr)) | 
        ((nChr << 0) & OBJ_CHAR(nChr));
}


/*!
 *  @fn
 *  @brief  OAMの優先度を設定する関数
 *  @param  n       OAMインデックス
 *  @param  nPriority 優先度(0-3)
 *
 */
void SetOAM_Priority( int n, int nPriority )
{
    OAM[ n ].attr2 = 
        (OAM[ n ].attr2 & ~OBJ_PRIORITY(nPriority)) | 
        ((nPriority << 10) & OBJ_PRIORITY(nPriority));
}



>>>>>>> 7a597f67b01faba60b5b546452ab24bfdb597044
