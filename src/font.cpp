<<<<<<< HEAD
/*!
 *	@file   font.cpp
 *	@brief  Font rendering functions.
 *	@author Your Name
 *  @date   2026-01-28
 *
 */


#include "ma2tetris.h"



void initFont( void )
{
    //! スプライトの初期化
//    dmaCopy( font08Tiles, SPRITE_GFX, font08TilesLen );
//    dmaCopy( font08Pal, SPRITE_PALETTE, font08PalLen );
    dmaCopy( font_08Tiles, SPRITE_GFX, font_08TilesLen );
    dmaCopy( font_08Pal, SPRITE_PALETTE, font_08PalLen );

    //! OAMの初期化
    int i = 0;
    for(i = 0; i < 128; i++){
        OAM[i].attr0 = OBJ_DISABLE;
    }
}




void drawChar( char c, int x, int y, int palette )
{
    int index = c - 32; // ASCIIコードからフォントインデックスへ
    OAM[ 0 ].attr0 = OBJ_Y(y) | ATTR0_COLOR_16 | ATTR0_SQUARE;
    OAM[ 0 ].attr1 = OBJ_X(x) | ATTR1_SIZE_8;
    OAM[ 0 ].attr2 = index | ATTR2_PALETTE(palette);
}



/*!
 *  @fn
 *  @brief  スプライト機能を使って文字を書く
 *  @detail
 *      文字として使うスプライトの番号は、関数内で定義する -> 例: 0 から 63 まで
 *
 */
void str8x8( const char* str, int x, int y, int pal )
{
    u16 index = (u16)(str[ 0 ] - 32); // ASCIIコードからフォントインデックスへ
    char oldindex = 0;
    int i = 0;
    int org_x = x;
    const int STR_BASE = 0;
    const int STR_MAX = 32;
    const int STR_WIDTH = 8;
    const int STR_HEIGHT = 8;

    for( i = STR_BASE; str[ i ] != '\0'; i++ ){
        if( i >= STR_MAX ){
            //! 最大文字数を超えたら終了
            break;
        }

        if( str[ i ] == 0x0d ){
            //! 改行コードの場合
            //! 0x0d -> CR '\r' キャリッジ・リターン
            oldindex = 1;
            x = org_x;
            y += STR_HEIGHT;
            continue;
        }
        else if( str[ i ] == 0x0a ){
            //! 0x0a -> LF '\n' ライン・フィード            
            if( oldindex == 0 ){
                //! 直前が CR でない場合は改行処理を行う
                x = org_x;
                y += STR_HEIGHT;
            }
            else {
                //! 直前が CR の場合は処理済みなのでスキップ
                oldindex = 0;
            }
            continue;
        }
        oldindex = 0;

        index = str[ i ] - 32;
        OAM[ i ].attr0 = OBJ_Y(y) | ATTR0_COLOR_16 | ATTR0_SQUARE;
        OAM[ i ].attr1 = OBJ_X(x) | ATTR1_SIZE_8;
        OAM[ i ].attr2 = index | ATTR2_PALETTE(pal);
        x += STR_WIDTH;
    }
}


=======
/*!
 *	@file   font.cpp
 *	@brief  Font rendering functions.
 *	@author Your Name
 *  @date   2026-01-28
 *
 */


#include "ma2tetris.h"



void initFont( void )
{
    //! スプライトの初期化
//    dmaCopy( font08Tiles, SPRITE_GFX, font08TilesLen );
//    dmaCopy( font08Pal, SPRITE_PALETTE, font08PalLen );
    dmaCopy( font_08Tiles, SPRITE_GFX, font_08TilesLen );
    dmaCopy( font_08Pal, SPRITE_PALETTE, font_08PalLen );

    //! OAMの初期化
    int i = 0;
    for(i = 0; i < 128; i++){
        OAM[i].attr0 = OBJ_DISABLE;
    }
}




void drawChar( char c, int x, int y, int palette )
{
    int index = c - 32; // ASCIIコードからフォントインデックスへ
    OAM[ 0 ].attr0 = OBJ_Y(y) | ATTR0_COLOR_16 | ATTR0_SQUARE;
    OAM[ 0 ].attr1 = OBJ_X(x) | ATTR1_SIZE_8;
    OAM[ 0 ].attr2 = index | ATTR2_PALETTE(palette);
}



/*!
 *  @fn
 *  @brief  スプライト機能を使って文字を書く
 *  @detail
 *      文字として使うスプライトの番号は、関数内で定義する -> 例: 0 から 63 まで
 *
 */
void str8x8( const char* str, int x, int y, int pal )
{
    u16 index = (u16)(str[ 0 ] - 32); // ASCIIコードからフォントインデックスへ
    char oldindex = 0;
    int i = 0;
    int org_x = x;
    const int STR_BASE = 0;
    const int STR_MAX = 32;
    const int STR_WIDTH = 8;
    const int STR_HEIGHT = 8;

    for( i = STR_BASE; str[ i ] != '\0'; i++ ){
        if( i >= STR_MAX ){
            //! 最大文字数を超えたら終了
            break;
        }

        if( str[ i ] == 0x0d ){
            //! 改行コードの場合
            //! 0x0d -> CR '\r' キャリッジ・リターン
            oldindex = 1;
            x = org_x;
            y += STR_HEIGHT;
            continue;
        }
        else if( str[ i ] == 0x0a ){
            //! 0x0a -> LF '\n' ライン・フィード            
            if( oldindex == 0 ){
                //! 直前が CR でない場合は改行処理を行う
                x = org_x;
                y += STR_HEIGHT;
            }
            else {
                //! 直前が CR の場合は処理済みなのでスキップ
                oldindex = 0;
            }
            continue;
        }
        oldindex = 0;

        index = str[ i ] - 32;
        OAM[ i ].attr0 = OBJ_Y(y) | ATTR0_COLOR_16 | ATTR0_SQUARE;
        OAM[ i ].attr1 = OBJ_X(x) | ATTR1_SIZE_8;
        OAM[ i ].attr2 = index | ATTR2_PALETTE(pal);
        x += STR_WIDTH;
    }
}


>>>>>>> 7a597f67b01faba60b5b546452ab24bfdb597044
