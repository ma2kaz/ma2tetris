<<<<<<< HEAD
/*!
 *	@file   common.cpp
 *	@brief  common rendering functions.
 *	@author Your Name
 *  @date   2026-02-28
 *
 */



#include "ma2tetris.h"
#include "common.h"



//! --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  固定(fixed型)小数点の値を整数部と小数部に分けて表示する関数
 *  @param  x   ... 固定(fixed型)小数点の値
 *
 */
/*
void print_fixed( fixed x )
{
    //! integer部分=整数部 / fraction部分=小数部
    long integer = x >> Q_SHIFT;
    unsigned long fraction = ((x & (FIX_ONE - 1)) * 100000) >> Q_SHIFT;

    printf("%ld.%05lu\n",integer,fraction);
}
*/



//! --------------------------------------------------------------------------
void SetOneTile( LPTBL lpTbl, int x, int y, u16 tileID )
{
    //! タイルは1行に32個までしか配置できないため、
    //! マップの幅を32で割った値を元にコピー先のアドレスを計算する
    lpTbl->x = x;
    lpTbl->y = y;
    lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] =
        tileID | CHAR_PALETTE(lpTbl->pal);

}





//! --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  (TILE_NORMAL) - タイルを描画する関数
 *
 */
void SetTile( LPTBL lpTbl )
{
    int x = 0;
    int y = 0;

    lpTbl->srcX = 0;
    lpTbl->srcY = 0;
    for(y = 0;y < lpTbl->height;y++){
        for(x = 0;x < lpTbl->width;x++){
            //! タイルは1行に32個までしか配置できないため、
            //! マップの幅を32で割った値を元にコピー先のアドレスを計算する
            lpTbl->x = x;
            lpTbl->y = y;
            lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] =
                lpTbl->src[lpTbl->y * lpTbl->width + lpTbl->x] | CHAR_PALETTE(lpTbl->pal);
        }
    }

}



/*!
 *  @fn
 *  @brief  (TILE_SINGLE) - タイルを描画する関数
 *
 */
void SetSingleTile( LPTBL lpTbl )
{
    int x = 0;
    int y = 0;

    lpTbl->srcX = 0;
    lpTbl->srcY = 0;
    for(y = 0;y < lpTbl->height;y++){
        for(x = 0;x < lpTbl->width;x++){
            //! タイルは1行に32個までしか配置できないため、
            //! マップの幅を32で割った値を元にコピー先のアドレスを計算する
            lpTbl->x = x;
            lpTbl->y = y;
            lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] = 
                lpTbl->tileID | CHAR_PALETTE(lpTbl->pal);
        }
    }

}





/*!
 *  @fn
 *  @brief  (TILE_EDGE) - 矩形領域の外枠と内部を描画する関数
 *  @param  lpTbl   ... 描画に必要な情報を格納した構造体(TBL)へのポインタ
 *          あらかじめ設定が必要な項目は、以下の通り
 *          lpTbl->dst      ... タイルを描画する先のアドレス
 *          lpTbl->pal      ... タイルのパレット番号
 *          lpTbl->width    ... 矩形領域の幅
 *          lpTbl->height   ... 矩形領域の高さ
 *          lpTbl->dstX     ... 描画先の位置(X)
 *          lpTbl->dstY     ... 描画先の位置(Y)
 *          lpTbl->extra    ... 矩形領域の外枠を構成するタイルIDを格納する構造体(EDGE)へのポインタ
 *                              詳細は、SetEdgeTile関数の説明を参照
 *
 */

static inline void SafeSetTile(u16* dst, int x, int y, u16 value)
{
    if ((unsigned)x < 32 && (unsigned)y < 32) {
        dst[y * 32 + x] = value;
    }
}
/*
void SetEdgeTile( LPTBL lpTbl )
{
    int x = 0;
    int y = 0;
    int width  = lpTbl->width;
    int height = lpTbl->height;

    if (width < 2 || height < 2) return;

    EDGE* e = (EDGE*)lpTbl->extra;
    if( !e ){
        return;   //! これも重要（NULL防止）
    }

    int baseX = lpTbl->dstX;
    int baseY = lpTbl->dstY;
    u16* dst  = lpTbl->dst;
    u16 pal   = CHAR_PALETTE(lpTbl->pal);

    //! --- 四隅 ---
    SafeSetTile( dst, baseX + 0,           baseY + 0,            e->UpLeft    | pal );
    SafeSetTile( dst, baseX + (width - 1), baseY + 0,            e->UpRight   | pal );
    SafeSetTile( dst, baseX + 0,           baseY + (height - 1), e->DownLeft  | pal );
    SafeSetTile( dst, baseX + (width - 1), baseY + (height - 1), e->DownRight | pal );

    //! --- 上下辺 ---
    if ( width > 2 ) {
        for (x = 1; x < width - 1; x++) {
            SafeSetTile( dst, baseX + x, baseY + 0,            e->UpCenter   | pal );
            SafeSetTile( dst, baseX + x, baseY + (height - 1), e->DownCenter | pal );
        }
    }

    //! --- 左右辺 ---
    if ( height > 2 ) {
        for (y = 1; y < height - 1; y++) {
            SafeSetTile( dst, baseX + 0,           baseY + y, e->CenterLeft  | pal );
            SafeSetTile( dst, baseX + (width - 1), baseY + y, e->CenterRight | pal );
        }
    }

    //! --- 中央 ---
    if ( (width > 2) && (height > 2) ) {
        for (y = 1; y < height - 1; y++) {
            for (x = 1; x < width - 1; x++) {
                SafeSetTile(dst, baseX + x, baseY + y, e->CenterCenter | pal);
            }
        }
    }

}
*/
void SetEdgeTile( LPTBL lpTbl, LPEDGE lpEdge )
{
    int x = 0;
    int y = 0;
    int width = lpTbl->width;
    int height = lpTbl->height;

    if( width < 2 || height < 2 ){
        //! 矩形領域の外枠を描画するためには、幅と高さが2以上必要
        return;
    }
    
    lpTbl->srcX = 0;
    lpTbl->srcY = 0;

    if( lpEdge == NULL ){
        return;   //! NULL防止
    }

    //! 外枠を描画(絶対に描画する必要があるため四隅)
    //! 上左
    lpTbl->x = 0;
    lpTbl->y = 0;
    lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] = 
        lpEdge->UpLeft | CHAR_PALETTE(lpTbl->pal);

    //! 上右
    lpTbl->x = (lpTbl->width - 1);
    lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] = 
        lpEdge->UpRight | CHAR_PALETTE(lpTbl->pal);

    //! 下左
    lpTbl->y = (lpTbl->height - 1);
    lpTbl->x = 0;
    lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] = 
        lpEdge->DownLeft | CHAR_PALETTE(lpTbl->pal);

    //! 下右
    lpTbl->x = (lpTbl->width - 1);
    lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] = 
        lpEdge->DownRight | CHAR_PALETTE(lpTbl->pal);

    //! 上辺・下辺
    if( width > 2 ){
        for(x = 1;x < width - 1;x++){
            lpTbl->x = x;
            lpTbl->y = 0;
            lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] = 
                lpEdge->UpCenter | CHAR_PALETTE(lpTbl->pal);

            lpTbl->y = (lpTbl->height - 1);
            lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] = 
                lpEdge->DownCenter | CHAR_PALETTE(lpTbl->pal);
        }
    }

    //! 左辺・右辺
    if( height > 2 ){
        for(y = 1;y < height - 1;y++){
            lpTbl->y = y;
            lpTbl->x = 0;
            lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] = 
                lpEdge->CenterLeft | CHAR_PALETTE(lpTbl->pal);

            lpTbl->x = (lpTbl->width - 1);
            lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] = 
                lpEdge->CenterRight | CHAR_PALETTE(lpTbl->pal);
        }
    }

    //! 中央部
    if( width > 2 && height > 2 ){
        for(y = 1;y < height - 1;y++){
            for(x = 1;x < width - 1;x++){
                lpTbl->x = x;
                lpTbl->y = y;
                lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] = 
                    lpEdge->CenterCenter | CHAR_PALETTE(lpTbl->pal);
            }
        }
    }

}




/*!
 *  @fn
 *  @brief  (TILE_FIELD) - フィールドのタイルを描画する関数
 *  @param  lpTbl   ... 描画に必要な情報を格納した構造体(TBL)へのポインタ
 *          あらかじめ設定が必要な項目は、以下の通り
 *
 */
/*void SetFieldTile( LPTBL lpTbl )
{
    //! TBL_PATERN_FIELD: フィールドのタイルを描画
    int x = 0;
    int y = 0;

    lpTbl->srcX = 0;
    lpTbl->srcY = 0;

    u16* field = (u16*)lpTbl->extra;
    for(y = 0;y < 4;y++){
        for(x = 0;x < 4;x++){
            //! タイルは1行に32個までしか配置できないため、
            //! マップの幅を32で割った値を元にコピー先のアドレスを計算する
            lpTbl->x = x;
            lpTbl->y = y;
            lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] = 
                lpTbl->src[ field[ y * 4 + x ] ];

        }
    }

}*/



// --------------------------------------------------------------------------


=======
/*!
 *	@file   common.cpp
 *	@brief  common rendering functions.
 *	@author Your Name
 *  @date   2026-02-28
 *
 */



#include "ma2tetris.h"
#include "common.h"



//! --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  固定(fixed型)小数点の値を整数部と小数部に分けて表示する関数
 *  @param  x   ... 固定(fixed型)小数点の値
 *
 */
/*
void print_fixed( fixed x )
{
    //! integer部分=整数部 / fraction部分=小数部
    long integer = x >> Q_SHIFT;
    unsigned long fraction = ((x & (FIX_ONE - 1)) * 100000) >> Q_SHIFT;

    printf("%ld.%05lu\n",integer,fraction);
}
*/



//! --------------------------------------------------------------------------
void SetOneTile( LPTBL lpTbl, int x, int y, u16 tileID )
{
    //! タイルは1行に32個までしか配置できないため、
    //! マップの幅を32で割った値を元にコピー先のアドレスを計算する
    lpTbl->x = x;
    lpTbl->y = y;
    lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] =
        tileID | CHAR_PALETTE(lpTbl->pal);

}





//! --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  (TILE_NORMAL) - タイルを描画する関数
 *
 */
void SetTile( LPTBL lpTbl )
{
    int x = 0;
    int y = 0;

    lpTbl->srcX = 0;
    lpTbl->srcY = 0;
    for(y = 0;y < lpTbl->height;y++){
        for(x = 0;x < lpTbl->width;x++){
            //! タイルは1行に32個までしか配置できないため、
            //! マップの幅を32で割った値を元にコピー先のアドレスを計算する
            lpTbl->x = x;
            lpTbl->y = y;
            lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] =
                lpTbl->src[lpTbl->y * lpTbl->width + lpTbl->x] | CHAR_PALETTE(lpTbl->pal);
        }
    }

}



/*!
 *  @fn
 *  @brief  (TILE_SINGLE) - タイルを描画する関数
 *
 */
void SetSingleTile( LPTBL lpTbl )
{
    int x = 0;
    int y = 0;

    lpTbl->srcX = 0;
    lpTbl->srcY = 0;
    for(y = 0;y < lpTbl->height;y++){
        for(x = 0;x < lpTbl->width;x++){
            //! タイルは1行に32個までしか配置できないため、
            //! マップの幅を32で割った値を元にコピー先のアドレスを計算する
            lpTbl->x = x;
            lpTbl->y = y;
            lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] = 
                lpTbl->tileID | CHAR_PALETTE(lpTbl->pal);
        }
    }

}





/*!
 *  @fn
 *  @brief  (TILE_EDGE) - 矩形領域の外枠と内部を描画する関数
 *  @param  lpTbl   ... 描画に必要な情報を格納した構造体(TBL)へのポインタ
 *          あらかじめ設定が必要な項目は、以下の通り
 *          lpTbl->dst      ... タイルを描画する先のアドレス
 *          lpTbl->pal      ... タイルのパレット番号
 *          lpTbl->width    ... 矩形領域の幅
 *          lpTbl->height   ... 矩形領域の高さ
 *          lpTbl->dstX     ... 描画先の位置(X)
 *          lpTbl->dstY     ... 描画先の位置(Y)
 *          lpTbl->extra    ... 矩形領域の外枠を構成するタイルIDを格納する構造体(EDGE)へのポインタ
 *                              詳細は、SetEdgeTile関数の説明を参照
 *
 */

static inline void SafeSetTile(u16* dst, int x, int y, u16 value)
{
    if ((unsigned)x < 32 && (unsigned)y < 32) {
        dst[y * 32 + x] = value;
    }
}
/*
void SetEdgeTile( LPTBL lpTbl )
{
    int x = 0;
    int y = 0;
    int width  = lpTbl->width;
    int height = lpTbl->height;

    if (width < 2 || height < 2) return;

    EDGE* e = (EDGE*)lpTbl->extra;
    if( !e ){
        return;   //! これも重要（NULL防止）
    }

    int baseX = lpTbl->dstX;
    int baseY = lpTbl->dstY;
    u16* dst  = lpTbl->dst;
    u16 pal   = CHAR_PALETTE(lpTbl->pal);

    //! --- 四隅 ---
    SafeSetTile( dst, baseX + 0,           baseY + 0,            e->UpLeft    | pal );
    SafeSetTile( dst, baseX + (width - 1), baseY + 0,            e->UpRight   | pal );
    SafeSetTile( dst, baseX + 0,           baseY + (height - 1), e->DownLeft  | pal );
    SafeSetTile( dst, baseX + (width - 1), baseY + (height - 1), e->DownRight | pal );

    //! --- 上下辺 ---
    if ( width > 2 ) {
        for (x = 1; x < width - 1; x++) {
            SafeSetTile( dst, baseX + x, baseY + 0,            e->UpCenter   | pal );
            SafeSetTile( dst, baseX + x, baseY + (height - 1), e->DownCenter | pal );
        }
    }

    //! --- 左右辺 ---
    if ( height > 2 ) {
        for (y = 1; y < height - 1; y++) {
            SafeSetTile( dst, baseX + 0,           baseY + y, e->CenterLeft  | pal );
            SafeSetTile( dst, baseX + (width - 1), baseY + y, e->CenterRight | pal );
        }
    }

    //! --- 中央 ---
    if ( (width > 2) && (height > 2) ) {
        for (y = 1; y < height - 1; y++) {
            for (x = 1; x < width - 1; x++) {
                SafeSetTile(dst, baseX + x, baseY + y, e->CenterCenter | pal);
            }
        }
    }

}
*/
void SetEdgeTile( LPTBL lpTbl, LPEDGE lpEdge )
{
    int x = 0;
    int y = 0;
    int width = lpTbl->width;
    int height = lpTbl->height;

    if( width < 2 || height < 2 ){
        //! 矩形領域の外枠を描画するためには、幅と高さが2以上必要
        return;
    }
    
    lpTbl->srcX = 0;
    lpTbl->srcY = 0;

    if( lpEdge == NULL ){
        return;   //! NULL防止
    }

    //! 外枠を描画(絶対に描画する必要があるため四隅)
    //! 上左
    lpTbl->x = 0;
    lpTbl->y = 0;
    lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] = 
        lpEdge->UpLeft | CHAR_PALETTE(lpTbl->pal);

    //! 上右
    lpTbl->x = (lpTbl->width - 1);
    lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] = 
        lpEdge->UpRight | CHAR_PALETTE(lpTbl->pal);

    //! 下左
    lpTbl->y = (lpTbl->height - 1);
    lpTbl->x = 0;
    lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] = 
        lpEdge->DownLeft | CHAR_PALETTE(lpTbl->pal);

    //! 下右
    lpTbl->x = (lpTbl->width - 1);
    lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] = 
        lpEdge->DownRight | CHAR_PALETTE(lpTbl->pal);

    //! 上辺・下辺
    if( width > 2 ){
        for(x = 1;x < width - 1;x++){
            lpTbl->x = x;
            lpTbl->y = 0;
            lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] = 
                lpEdge->UpCenter | CHAR_PALETTE(lpTbl->pal);

            lpTbl->y = (lpTbl->height - 1);
            lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] = 
                lpEdge->DownCenter | CHAR_PALETTE(lpTbl->pal);
        }
    }

    //! 左辺・右辺
    if( height > 2 ){
        for(y = 1;y < height - 1;y++){
            lpTbl->y = y;
            lpTbl->x = 0;
            lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] = 
                lpEdge->CenterLeft | CHAR_PALETTE(lpTbl->pal);

            lpTbl->x = (lpTbl->width - 1);
            lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] = 
                lpEdge->CenterRight | CHAR_PALETTE(lpTbl->pal);
        }
    }

    //! 中央部
    if( width > 2 && height > 2 ){
        for(y = 1;y < height - 1;y++){
            for(x = 1;x < width - 1;x++){
                lpTbl->x = x;
                lpTbl->y = y;
                lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] = 
                    lpEdge->CenterCenter | CHAR_PALETTE(lpTbl->pal);
            }
        }
    }

}




/*!
 *  @fn
 *  @brief  (TILE_FIELD) - フィールドのタイルを描画する関数
 *  @param  lpTbl   ... 描画に必要な情報を格納した構造体(TBL)へのポインタ
 *          あらかじめ設定が必要な項目は、以下の通り
 *
 */
/*void SetFieldTile( LPTBL lpTbl )
{
    //! TBL_PATERN_FIELD: フィールドのタイルを描画
    int x = 0;
    int y = 0;

    lpTbl->srcX = 0;
    lpTbl->srcY = 0;

    u16* field = (u16*)lpTbl->extra;
    for(y = 0;y < 4;y++){
        for(x = 0;x < 4;x++){
            //! タイルは1行に32個までしか配置できないため、
            //! マップの幅を32で割った値を元にコピー先のアドレスを計算する
            lpTbl->x = x;
            lpTbl->y = y;
            lpTbl->dst[(lpTbl->dstY + lpTbl->y) * 32 + (lpTbl->dstX + lpTbl->x)] = 
                lpTbl->src[ field[ y * 4 + x ] ];

        }
    }

}*/



// --------------------------------------------------------------------------


>>>>>>> 7a597f67b01faba60b5b546452ab24bfdb597044
