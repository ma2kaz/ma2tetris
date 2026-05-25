<<<<<<< HEAD
/*!
 *  @file   common.h
 *	@brief  Common Processing 
 *	@author Your Name
 *  @date   2026-02-27
 *
 */



#ifndef COMMON_H
#define COMMON_H

#ifdef __cplusplus
extern "C" {
#endif

#include "gba_dma.h"
#include "gba_video.h"





//! --------------------------------------------------------------------------
/*!
 *  @struct     Point
 *  @brief      X,Y点を表す構造体
 *
 */
typedef struct {
    u16 x;
    u16 y;
} Point;


/*!
 *  @struct     Fixed型
 *  @brief      固定小数点数を表す構造体
 *
 */
/*
typedef struct {
    s16 nInt;
    u16 nDec;
} Fixed;
*/



//! --------------------------------------------------------------------------
#include <stdint.h>


//! fixed - 固定小数点
/*
typedef int32_t fixed;

#define Q_SHIFT         14
#define FIX_ONE         (1 << Q_SHIFT)

//! 変換
#define INT_TO_FIX(i)   ((fixed)((i) << Q_SHIFT))
#define FIX_TO_INT(x)   ((int32_t)((x) >> Q_SHIFT))

#define FLOAT_TO_FIX(f) ((fixed)((f) * FIX_ONE))
#define FIX_TO_FLOAT(x) ((float)(x) / FIX_ONE)

//! 四則演算
#define FIX_ADD(a,b)    ((a) + (b))
#define FIX_SUB(a,b)    ((a) - (b))

#define FIX_MUL(a,b)    ((fixed)(((int64_t)(a) * (b)) >> Q_SHIFT))
#define FIX_DIV(a,b)    ((fixed)(((int64_t)(a) << Q_SHIFT) / (b)))


extern void print_fixed(fixed f);
*/


//! --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  BG0,BG1,BG2,BG3のいずれかの位置を設定する関数
 */
static inline void SetBGxPos(u16 n, s16 x, s16 y)
{
    vu16* reg = (vu16*)(REG_BASE + 0x10 + n * 4);

    //! n = 0(BG0), 1(BG1), 2(BG2), 3(BG3)
    reg[ 0 ] = x;   // HOFS
    reg[ 1 ] = y;   // VOFS

// gba_video.h
// (vu16)bg_scroll.x
// (vu16)bg_scroll.y
}



// --------------------------------------------------------------------------
typedef struct {
    u16 UpLeft;
    u16 UpCenter;
    u16 UpRight;
    u16 CenterLeft;
    u16 CenterCenter;
    u16 CenterRight;
    u16 DownLeft;
    u16 DownCenter;
    u16 DownRight;
} EDGE, *LPEDGE;


/*!
 *  テーブル方式で呼び出し機能を変更する際の引数
 *
 */
typedef struct {
    u16* dst;
    const u16* src;
    u16 tileID;
    u16 pal;            //! 16色対応: 0ならパレット0、1ならパレット1(0x1000) ...
    int x;
    int y;
    int srcX;
    int srcY;
    int width;
    int height;
    u16 dstX;
    u16 dstY;

//    void* extra;
} TBL, *LPTBL;



/*!
 *  テーブルから参照できるパターン
 *
 */
typedef enum {
    TILE_NORMAL = 0,            //! 範囲指定してタイルを描画する
    TILE_SINGLE,                //! 単一のタイルを描画
    TILE_EDGE,                  //! 矩形領域の外枠をタイルIDで描画
    TILE_FIELD                  //! フィールドのタイルを描画
} TBL_PATERN;


#define TBL_PATERN_MAX      (sizeof(TileFuncs) / sizeof(TileFunc[0]))

typedef void (*TileFunc)(LPTBL);

extern TileFunc TileFuncs[];    //! タイル描画関数のテーブル(TBL_PATERN_MAX は、パターンの数 + 1)


/*!
 *  @fn
 *  @brief  Init_SetTilePattern に登録されてるタイル描画関数(宣言のみ)
 *
 */
extern void SetTile( LPTBL lpTbl );
extern void SetSingleTile( LPTBL lpTbl );
//extern void SetEdgeTile( LPTBL lpTbl );
extern void SetEdgeTile( LPTBL lpTbl, LPEDGE e );
//extern void SetFieldTile( LPTBL lpTbl );



extern void SetOneTile( LPTBL lpTbl, int x, int y, u16 tileID );



/*!
 *  @fn
 *  @brief  タイルパターンを設定する関数
 *  @param  uID タイル描画関数のテーブル(TileFuncs)のインデックス
 *  @param  lpTbl テーブルへのポインタ
 *          あらかじめ設定が必要な項目は、以下の通り
 *          lpTbl->dst      ... タイルを描画する先のアドレス
 *          lpTbl->src      ... タイルのデータ源
 *          lpTbl->tileID   ... タイルのID
 *          lpTbl->x        ... 描画位置(X)
 *          lpTbl->y        ... 描画位置(Y)
 *          lpTbl->srcX     ... 描画元タイルの位置(X)
 *          lpTbl->srcY     ... 描画元タイルの位置(Y)
 *          lpTbl->width    ... タイルの幅
 *          lpTbl->height   ... タイルの高さ
 *          lpTbl->dstX     ... 描画先の位置(X)
 *          lpTbl->dstY     ... 描画先の位置(Y)
 *          lpTbl->edge     ... タイルの周囲のタイルIDを格納する構造体(EDGE)
 *                              詳細は、SetEdgeTile関数の説明を参照
 *
 */
static inline void SetTilePattern( u16 uID, LPTBL lpTbl )
{
    //! uID
    TileFuncs[ uID ]( lpTbl );
}



// --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  BGxの指定した位置にASCII文字を描画する関数
 *      ※ LPTBL を使っているが、テーブルから参照できるパターンではない
 *  @param  書き込むタイルの
 *      - BGx指定
 *      - 描画先の位置(X, Y)
 *  @param  書き込む文字列は、strで指定する
 *
 */
static inline void SetTileASCII( LPTBL lpTbl, const char* str )
{
    //! 使用できるコードは、0x20 〜 0x7F

    char c = 0;
    int n = 0;
    for(n = 0;str[n] != '\0';n++){
        c = str[n];
        if( c < 0x20 || c > 0x7F ){
            continue;   //! 使用できないコードは無視する
        }
        lpTbl->dst[ (lpTbl->dstY * 32) + lpTbl->dstX + n ] = lpTbl->src[ c - 0x20 ];    //! タイル番号は、文字コードから0x20を引いた値になる
//        lpTbl->dst[ (lpTbl->dstY * 32) + lpTbl->dstX + n ] = (c - 0x20);    //! タイル番号は、文字コードから0x20を引いた値になる
    }

}



/*!
 *  @fn
 *  @brief  自作の数値表示関数
 *  @param  lpTbl   ... 描画に必要な情報を格納した構造体(TBL)へのポインタ
 *  @param  num     ... 表示する数値
 *  @param  digits  ... 表示する桁数
 *  @note   描画に必要な情報は、以下の通り
 *          lpTbl->dst      ... タイルを描画する先のアドレス
 *          lpTbl->dstX     ... 描画先の位置(X)
 *          lpTbl->dstY     ... 描画先の位置(Y)
 *          lpTbl->src      ... タイルのデータ源(ASCII文字のタイルデータ)
 *          lpTbl->pal      ... タイルのパレット番号
 *  @note   表示する数値は、0以上の整数である必要がある
 *
 */
 static inline void SetTilePrintf( LPTBL lpTbl, const int nNum, const int nDigits )
{
    int i = 0;
    int d = 0;
    int nDecom = (nNum < 0) ? -nNum : nNum; // 正の数として処理
    int isFinished = 0;

    //! 符号の決定
//    int sign = (nNum >= 0) ? '+' : '-';
    int sign = (nNum >= 0) ? ' ' : '-';

    for( i = nDigits - 1; i >= 0; i--) {
        int addr = (lpTbl->dstY * 32) + lpTbl->dstX + i;

        if ( isFinished == 0 ) {
            d = nDecom % 10;
            lpTbl->dst[addr] = ('0' - 0x20) + d;
            nDecom /= 10;

            // 数値の抽出が終わったらフラグを立てる
            // ※0自体を表示するために nDecom == 0 かつ i が一の位でない判定などが必要な場合があります
            if (nDecom == 0) {
                isFinished = 1;
            }
        }
        else {
            // 数値が終わった次の1桁に符号を入れ、それより左は空白にする
            if (isFinished == 1) {
                lpTbl->dst[ addr ] = (sign - 0x20);
                isFinished = 2; // 「符号書き込み済み」状態へ
            } else {
                lpTbl->dst[addr] = (' ' - 0x20); // それより左は空白
            }
        }
    }
}



// --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  BGxすべての位置を初期化(0,0)にする関数
 *
 */
static inline void ResetBGxPos(void)
{
    SetBGxPos(0, 0, 0);
    SetBGxPos(1, 0, 0);
    SetBGxPos(2, 0, 0);
    SetBGxPos(3, 0, 0);
}
// --------------------------------------------------------------------------
static inline void dmaFill16(void* dst, u16 value, u32 size)
{
    REG_DMA3SAD = (u32)&value;
    REG_DMA3DAD = (u32)dst;
    REG_DMA3CNT = DMA_ENABLE | DMA_SRC_FIXED | DMA16 | (size >> 1);
}



static inline void dmaFill32(void* dst, u32 value, u32 size)
{
    REG_DMA3SAD = (u32)&value;
    REG_DMA3DAD = (u32)dst;
    REG_DMA3CNT = DMA_ENABLE | DMA_SRC_FIXED | DMA32 | (size >> 2);
}





// --------------------------------------------------------------------------
#ifdef __cplusplus
};
#endif //! __cplusplus
#endif //! COMMON_H

=======
/*!
 *  @file   common.h
 *	@brief  Common Processing 
 *	@author Your Name
 *  @date   2026-02-27
 *
 */



#ifndef COMMON_H
#define COMMON_H

#ifdef __cplusplus
extern "C" {
#endif

#include "gba_dma.h"
#include "gba_video.h"





//! --------------------------------------------------------------------------
/*!
 *  @struct     Point
 *  @brief      X,Y点を表す構造体
 *
 */
typedef struct {
    u16 x;
    u16 y;
} Point;


/*!
 *  @struct     Fixed型
 *  @brief      固定小数点数を表す構造体
 *
 */
/*
typedef struct {
    s16 nInt;
    u16 nDec;
} Fixed;
*/



//! --------------------------------------------------------------------------
#include <stdint.h>


//! fixed - 固定小数点
/*
typedef int32_t fixed;

#define Q_SHIFT         14
#define FIX_ONE         (1 << Q_SHIFT)

//! 変換
#define INT_TO_FIX(i)   ((fixed)((i) << Q_SHIFT))
#define FIX_TO_INT(x)   ((int32_t)((x) >> Q_SHIFT))

#define FLOAT_TO_FIX(f) ((fixed)((f) * FIX_ONE))
#define FIX_TO_FLOAT(x) ((float)(x) / FIX_ONE)

//! 四則演算
#define FIX_ADD(a,b)    ((a) + (b))
#define FIX_SUB(a,b)    ((a) - (b))

#define FIX_MUL(a,b)    ((fixed)(((int64_t)(a) * (b)) >> Q_SHIFT))
#define FIX_DIV(a,b)    ((fixed)(((int64_t)(a) << Q_SHIFT) / (b)))


extern void print_fixed(fixed f);
*/


//! --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  BG0,BG1,BG2,BG3のいずれかの位置を設定する関数
 */
static inline void SetBGxPos(u16 n, s16 x, s16 y)
{
    vu16* reg = (vu16*)(REG_BASE + 0x10 + n * 4);

    //! n = 0(BG0), 1(BG1), 2(BG2), 3(BG3)
    reg[ 0 ] = x;   // HOFS
    reg[ 1 ] = y;   // VOFS

// gba_video.h
// (vu16)bg_scroll.x
// (vu16)bg_scroll.y
}



// --------------------------------------------------------------------------
typedef struct {
    u16 UpLeft;
    u16 UpCenter;
    u16 UpRight;
    u16 CenterLeft;
    u16 CenterCenter;
    u16 CenterRight;
    u16 DownLeft;
    u16 DownCenter;
    u16 DownRight;
} EDGE, *LPEDGE;


/*!
 *  テーブル方式で呼び出し機能を変更する際の引数
 *
 */
typedef struct {
    u16* dst;
    const u16* src;
    u16 tileID;
    u16 pal;            //! 16色対応: 0ならパレット0、1ならパレット1(0x1000) ...
    int x;
    int y;
    int srcX;
    int srcY;
    int width;
    int height;
    u16 dstX;
    u16 dstY;

//    void* extra;
} TBL, *LPTBL;



/*!
 *  テーブルから参照できるパターン
 *
 */
typedef enum {
    TILE_NORMAL = 0,            //! 範囲指定してタイルを描画する
    TILE_SINGLE,                //! 単一のタイルを描画
    TILE_EDGE,                  //! 矩形領域の外枠をタイルIDで描画
    TILE_FIELD                  //! フィールドのタイルを描画
} TBL_PATERN;


#define TBL_PATERN_MAX      (sizeof(TileFuncs) / sizeof(TileFunc[0]))

typedef void (*TileFunc)(LPTBL);

extern TileFunc TileFuncs[];    //! タイル描画関数のテーブル(TBL_PATERN_MAX は、パターンの数 + 1)


/*!
 *  @fn
 *  @brief  Init_SetTilePattern に登録されてるタイル描画関数(宣言のみ)
 *
 */
extern void SetTile( LPTBL lpTbl );
extern void SetSingleTile( LPTBL lpTbl );
//extern void SetEdgeTile( LPTBL lpTbl );
extern void SetEdgeTile( LPTBL lpTbl, LPEDGE e );
//extern void SetFieldTile( LPTBL lpTbl );



extern void SetOneTile( LPTBL lpTbl, int x, int y, u16 tileID );



/*!
 *  @fn
 *  @brief  タイルパターンを設定する関数
 *  @param  uID タイル描画関数のテーブル(TileFuncs)のインデックス
 *  @param  lpTbl テーブルへのポインタ
 *          あらかじめ設定が必要な項目は、以下の通り
 *          lpTbl->dst      ... タイルを描画する先のアドレス
 *          lpTbl->src      ... タイルのデータ源
 *          lpTbl->tileID   ... タイルのID
 *          lpTbl->x        ... 描画位置(X)
 *          lpTbl->y        ... 描画位置(Y)
 *          lpTbl->srcX     ... 描画元タイルの位置(X)
 *          lpTbl->srcY     ... 描画元タイルの位置(Y)
 *          lpTbl->width    ... タイルの幅
 *          lpTbl->height   ... タイルの高さ
 *          lpTbl->dstX     ... 描画先の位置(X)
 *          lpTbl->dstY     ... 描画先の位置(Y)
 *          lpTbl->edge     ... タイルの周囲のタイルIDを格納する構造体(EDGE)
 *                              詳細は、SetEdgeTile関数の説明を参照
 *
 */
static inline void SetTilePattern( u16 uID, LPTBL lpTbl )
{
    //! uID
    TileFuncs[ uID ]( lpTbl );
}



// --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  BGxの指定した位置にASCII文字を描画する関数
 *      ※ LPTBL を使っているが、テーブルから参照できるパターンではない
 *  @param  書き込むタイルの
 *      - BGx指定
 *      - 描画先の位置(X, Y)
 *  @param  書き込む文字列は、strで指定する
 *
 */
static inline void SetTileASCII( LPTBL lpTbl, const char* str )
{
    //! 使用できるコードは、0x20 〜 0x7F

    char c = 0;
    int n = 0;
    for(n = 0;str[n] != '\0';n++){
        c = str[n];
        if( c < 0x20 || c > 0x7F ){
            continue;   //! 使用できないコードは無視する
        }
        lpTbl->dst[ (lpTbl->dstY * 32) + lpTbl->dstX + n ] = lpTbl->src[ c - 0x20 ];    //! タイル番号は、文字コードから0x20を引いた値になる
//        lpTbl->dst[ (lpTbl->dstY * 32) + lpTbl->dstX + n ] = (c - 0x20);    //! タイル番号は、文字コードから0x20を引いた値になる
    }

}



/*!
 *  @fn
 *  @brief  自作の数値表示関数
 *  @param  lpTbl   ... 描画に必要な情報を格納した構造体(TBL)へのポインタ
 *  @param  num     ... 表示する数値
 *  @param  digits  ... 表示する桁数
 *  @note   描画に必要な情報は、以下の通り
 *          lpTbl->dst      ... タイルを描画する先のアドレス
 *          lpTbl->dstX     ... 描画先の位置(X)
 *          lpTbl->dstY     ... 描画先の位置(Y)
 *          lpTbl->src      ... タイルのデータ源(ASCII文字のタイルデータ)
 *          lpTbl->pal      ... タイルのパレット番号
 *  @note   表示する数値は、0以上の整数である必要がある
 *
 */
 static inline void SetTilePrintf( LPTBL lpTbl, const int nNum, const int nDigits )
{
    int i = 0;
    int d = 0;
    int nDecom = (nNum < 0) ? -nNum : nNum; // 正の数として処理
    int isFinished = 0;

    //! 符号の決定
//    int sign = (nNum >= 0) ? '+' : '-';
    int sign = (nNum >= 0) ? ' ' : '-';

    for( i = nDigits - 1; i >= 0; i--) {
        int addr = (lpTbl->dstY * 32) + lpTbl->dstX + i;

        if ( isFinished == 0 ) {
            d = nDecom % 10;
            lpTbl->dst[addr] = ('0' - 0x20) + d;
            nDecom /= 10;

            // 数値の抽出が終わったらフラグを立てる
            // ※0自体を表示するために nDecom == 0 かつ i が一の位でない判定などが必要な場合があります
            if (nDecom == 0) {
                isFinished = 1;
            }
        }
        else {
            // 数値が終わった次の1桁に符号を入れ、それより左は空白にする
            if (isFinished == 1) {
                lpTbl->dst[ addr ] = (sign - 0x20);
                isFinished = 2; // 「符号書き込み済み」状態へ
            } else {
                lpTbl->dst[addr] = (' ' - 0x20); // それより左は空白
            }
        }
    }
}



// --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  BGxすべての位置を初期化(0,0)にする関数
 *
 */
static inline void ResetBGxPos(void)
{
    SetBGxPos(0, 0, 0);
    SetBGxPos(1, 0, 0);
    SetBGxPos(2, 0, 0);
    SetBGxPos(3, 0, 0);
}
// --------------------------------------------------------------------------
static inline void dmaFill16(void* dst, u16 value, u32 size)
{
    REG_DMA3SAD = (u32)&value;
    REG_DMA3DAD = (u32)dst;
    REG_DMA3CNT = DMA_ENABLE | DMA_SRC_FIXED | DMA16 | (size >> 1);
}



static inline void dmaFill32(void* dst, u32 value, u32 size)
{
    REG_DMA3SAD = (u32)&value;
    REG_DMA3DAD = (u32)dst;
    REG_DMA3CNT = DMA_ENABLE | DMA_SRC_FIXED | DMA32 | (size >> 2);
}





// --------------------------------------------------------------------------
#ifdef __cplusplus
};
#endif //! __cplusplus
#endif //! COMMON_H

>>>>>>> 7a597f67b01faba60b5b546452ab24bfdb597044
