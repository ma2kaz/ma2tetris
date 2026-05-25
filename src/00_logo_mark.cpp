<<<<<<< HEAD
/*!
 *	@file   00_logo_mark.cpp
 *	@brief  Group logo rendering functions.
 *	@author Your Name
 *  @date   2026-01-30
 *
 */


#include "ma2tetris.h"


extern SceneManager mgr;


// --------------------------------------------------------------------------
void LogoScene::SetPalette(void)
{
    //! パレット(0x05000000 - 0x050003FF)
#if 1
    //! 16色(0 - 15)
//    dmaCopy( font08Pal, BG_PALETTE, font08PalLen );
    dmaCopy( logoPal, &BG_PALETTE[ 0 ], logoPalLen );

#else
    //! 256色
#endif
}


// --------------------------------------------------------------------------
void LogoScene::Init_BGx(void)
{
    //! BG全部クリア
    int n = 0;
    for( n = 0; n < 32; n++){
        dmaFill16( SCREEN_BASE_BLOCK(n), 0, 32 * 32 );
    }

    //! BG0(フォント)
    {
        // タイル
        dmaCopy( font_08Tiles, CHAR_BASE_BLOCK(0), font_08TilesLen );

        // マップをクリア
        dmaCopy( font_08Map, SCREEN_BASE_BLOCK(MAP00), font_08MapLen );
        dmaFill16( SCREEN_BASE_BLOCK(MAP00), 0, 1024 );

    }

    //! BG1(ロゴ)
    {
        // タイル
        dmaCopy( logoTiles, CHAR_BASE_BLOCK(1), logoTilesLen );

        //! logoMap は、grit が自動生成する logo.h 内のある
        dmaFill16( SCREEN_BASE_BLOCK(MAP01), 0, 1024 );
        TBL Tbl = { NULL };
        Tbl.dst = (u16*)SCREEN_BASE_BLOCK(MAP01);
        Tbl.src = logoMap;
        Tbl.width = 10;
        Tbl.height = 3;
        Tbl.dstX = 0;
        Tbl.dstY = 0;
        SetTile( &Tbl );

    }

    //! BG2, BG3 は使用しない
 
    //! パレットの設定
    SetPalette();

}



void LogoScene::Init_Sprite( void )
{

}


// --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  ロゴシーンの初期化処理
 *
 */
void LogoScene::onEnter( void )
{
    //! 画面設定中なので表示はOFFにする
    REG_DISPCNT = MODE_0;

    REG_BG0CNT  = BG_16_COLOR | BG_SIZE_0 | BG_TILE_BASE(0) | BG_MAP_BASE(MAP00);
    REG_BG1CNT  = BG_16_COLOR | BG_SIZE_0 | BG_TILE_BASE(1) | BG_MAP_BASE(MAP01);

    // ロゴマークのスプライト設定
	Init_BGx();

    TBL Tbl = { NULL };
    Tbl.dst = (u16*)SCREEN_BASE_BLOCK(MAP01);
    Tbl.src = logoMap;
    Tbl.width = 10;
    Tbl.height = 3;
    Tbl.dstX = 0;
    Tbl.dstY = 0;
    SetTile( &Tbl );

    //! ASCII文字の描画
    TBL TblASCII = { NULL };
    TblASCII.dst = (u16*)SCREEN_BASE_BLOCK(MAP00);
    TblASCII.src = (u16*)font_08Map;
    TblASCII.dstX = 0;
    TblASCII.dstY = 0;
    SetTileASCII( &TblASCII, "- GPMFactory -" );

    //! ロゴの初期値とする
    nBaseX = -((240 - 80) / 2);
    nBaseY = 24;

    nCondition = 0;

    //! 位置
    SetBGxPos( 0, nBaseX, nBaseY );
    SetBGxPos( 1, nBaseX, nBaseY );

    //! 画面設定が完了
    REG_DISPCNT = MODE_0 | BG0_ENABLE | BG1_ENABLE;

}



/*!
 *  @fn
 *  @brief  ロゴシーンの更新処理
 *
 */
void LogoScene::onUpdate( void )
{
    if( nCondition == 0 ){
        SetBGxPos( 0, nBaseX + 16, nBaseY - 25 );
        SetBGxPos( 1, nBaseX, nBaseY );

        nPosY = (0xffff & nBaseY);  //! マイナス値になる場合のため
        if( nPosY == -62 ){
            //! ロゴが所定の位置まで移動したら、止まる
            nCondition = 1;
        }
        nBaseY--;

    }

    if( keysDown() & (KEY_START | KEY_RIGHT | KEY_LEFT | KEY_UP | KEY_DOWN) ){
        // シーンチェンジ
        mgr.change( &title );
    }
}



/*!
 *  @fn
 *  @brief  ロゴシーンの終了処理
 *
 */
void LogoScene::onExit( void )
{
    //! 画面のシーン変更になるので表示はOFFにする
    REG_DISPCNT = MODE_0;

//    mmStart( MOD_SLUMBERJACK, MM_PLAY_LOOP );
    ResetBGxPos();

}



=======
/*!
 *	@file   00_logo_mark.cpp
 *	@brief  Group logo rendering functions.
 *	@author Your Name
 *  @date   2026-01-30
 *
 */


#include "ma2tetris.h"


extern SceneManager mgr;


// --------------------------------------------------------------------------
void LogoScene::SetPalette(void)
{
    //! パレット(0x05000000 - 0x050003FF)
#if 1
    //! 16色(0 - 15)
//    dmaCopy( font08Pal, BG_PALETTE, font08PalLen );
    dmaCopy( logoPal, &BG_PALETTE[ 0 ], logoPalLen );

#else
    //! 256色
#endif
}


// --------------------------------------------------------------------------
void LogoScene::Init_BGx(void)
{
    //! BG全部クリア
    int n = 0;
    for( n = 0; n < 32; n++){
        dmaFill16( SCREEN_BASE_BLOCK(n), 0, 32 * 32 );
    }

    //! BG0(フォント)
    {
        // タイル
        dmaCopy( font_08Tiles, CHAR_BASE_BLOCK(0), font_08TilesLen );

        // マップをクリア
        dmaCopy( font_08Map, SCREEN_BASE_BLOCK(MAP00), font_08MapLen );
        dmaFill16( SCREEN_BASE_BLOCK(MAP00), 0, 1024 );

    }

    //! BG1(ロゴ)
    {
        // タイル
        dmaCopy( logoTiles, CHAR_BASE_BLOCK(1), logoTilesLen );

        //! logoMap は、grit が自動生成する logo.h 内のある
        dmaFill16( SCREEN_BASE_BLOCK(MAP01), 0, 1024 );
        TBL Tbl = { NULL };
        Tbl.dst = (u16*)SCREEN_BASE_BLOCK(MAP01);
        Tbl.src = logoMap;
        Tbl.width = 10;
        Tbl.height = 3;
        Tbl.dstX = 0;
        Tbl.dstY = 0;
        SetTile( &Tbl );

    }

    //! BG2, BG3 は使用しない
 
    //! パレットの設定
    SetPalette();

}



void LogoScene::Init_Sprite( void )
{

}


// --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  ロゴシーンの初期化処理
 *
 */
void LogoScene::onEnter( void )
{
    //! 画面設定中なので表示はOFFにする
    REG_DISPCNT = MODE_0;

    REG_BG0CNT  = BG_16_COLOR | BG_SIZE_0 | BG_TILE_BASE(0) | BG_MAP_BASE(MAP00);
    REG_BG1CNT  = BG_16_COLOR | BG_SIZE_0 | BG_TILE_BASE(1) | BG_MAP_BASE(MAP01);

    // ロゴマークのスプライト設定
	Init_BGx();

    TBL Tbl = { NULL };
    Tbl.dst = (u16*)SCREEN_BASE_BLOCK(MAP01);
    Tbl.src = logoMap;
    Tbl.width = 10;
    Tbl.height = 3;
    Tbl.dstX = 0;
    Tbl.dstY = 0;
    SetTile( &Tbl );

    //! ASCII文字の描画
    TBL TblASCII = { NULL };
    TblASCII.dst = (u16*)SCREEN_BASE_BLOCK(MAP00);
    TblASCII.src = (u16*)font_08Map;
    TblASCII.dstX = 0;
    TblASCII.dstY = 0;
    SetTileASCII( &TblASCII, "- GPMFactory -" );

    //! ロゴの初期値とする
    nBaseX = -((240 - 80) / 2);
    nBaseY = 24;

    nCondition = 0;

    //! 位置
    SetBGxPos( 0, nBaseX, nBaseY );
    SetBGxPos( 1, nBaseX, nBaseY );

    //! 画面設定が完了
    REG_DISPCNT = MODE_0 | BG0_ENABLE | BG1_ENABLE;

}



/*!
 *  @fn
 *  @brief  ロゴシーンの更新処理
 *
 */
void LogoScene::onUpdate( void )
{
    if( nCondition == 0 ){
        SetBGxPos( 0, nBaseX + 16, nBaseY - 25 );
        SetBGxPos( 1, nBaseX, nBaseY );

        nPosY = (0xffff & nBaseY);  //! マイナス値になる場合のため
        if( nPosY == -62 ){
            //! ロゴが所定の位置まで移動したら、止まる
            nCondition = 1;
        }
        nBaseY--;

    }

    if( keysDown() & (KEY_START | KEY_RIGHT | KEY_LEFT | KEY_UP | KEY_DOWN) ){
        // シーンチェンジ
        mgr.change( &title );
    }
}



/*!
 *  @fn
 *  @brief  ロゴシーンの終了処理
 *
 */
void LogoScene::onExit( void )
{
    //! 画面のシーン変更になるので表示はOFFにする
    REG_DISPCNT = MODE_0;

//    mmStart( MOD_SLUMBERJACK, MM_PLAY_LOOP );
    ResetBGxPos();

}



>>>>>>> 7a597f67b01faba60b5b546452ab24bfdb597044
