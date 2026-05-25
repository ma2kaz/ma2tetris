<<<<<<< HEAD
/*!
 *	@file   01_title.cpp
 *	@brief  Game Title rendering functions.
 *	@author Your Name
 *  @date   2026-01-30
 *
 */


#include "ma2tetris.h"


extern SceneManager mgr;


// --------------------------------------------------------------------------
void TitleScene::SetPalette(void)
{
    //! パレット(0x05000000 - 0x050003FF)
#if 1
    //! 16色(0 - 15)
    dmaCopy( font_08Pal, &BG_PALETTE[ 0 ], font_08PalLen );
    //! 16色(16 - 31)
    dmaCopy( titlePal, &BG_PALETTE[ 16 ], titlePalLen );

#else
    //! 256色
#endif
}



// --------------------------------------------------------------------------
void TitleScene::Init_BGx(void)
{
    //! BG全部クリア
    int n = 0;
    for( n = 0; n < 32; n++){
//        dmaFill16( SCREEN_BASE_BLOCK(n), 0, 32 * 32 );
    }

    //! BG0(フォント)
    {
        REG_BG0CNT  = BG_16_COLOR | BG_SIZE_0 | BG_TILE_BASE(0) | BG_MAP_BASE(MAP00);

        // タイル
        dmaFill16( SCREEN_BASE_BLOCK(MAP00), 0, 32 * 32 );
        dmaCopy( font_08Tiles, CHAR_BASE_BLOCK(0), font_08TilesLen );

        // マップをクリア
        dmaCopy( font_08Map, SCREEN_BASE_BLOCK(MAP00), font_08MapLen );
        dmaFill16( SCREEN_BASE_BLOCK(MAP00), 0, 1024 );

        SetBGxPos(0, 0, 0);

    }

    //! BG1(タイトル)
    {
        REG_BG1CNT  = BG_16_COLOR | BG_SIZE_0 | BG_TILE_BASE(1) | BG_MAP_BASE(MAP01);

        // タイル
        dmaCopy( titleTiles, CHAR_BASE_BLOCK(1), titleTilesLen );

        //! titleMap は、grit が自動生成する title.h 内のある
        dmaFill16( SCREEN_BASE_BLOCK(MAP01), 0, 1024 );

        TBL Tbl = {
            .dst = (u16*)SCREEN_BASE_BLOCK(MAP01),
            .src = titleMap,
            .pal = 0,
            .width = 30,
            .height = 16,
            .dstX = 0,
            .dstY = 0
        };
        SetTile( &Tbl );

        SetBGxPos(1, 0, 0);

    }

    //! BG2, BG3 は使用しない
 
    //! パレットの設定
    SetPalette();

}



void TitleScene::Init_Sprite( void )
{
    int n = 0;
    int nX = 0;         //! オブジェクトX位置: 0 から 512
    int nY = 0;         //! オブジェクトY位置: 0 から 256
    int nPalIndex = 0;

    //! 初期化
    for( n = 0;n < 128;n++){
        SetOAM_Char( n, 0 );                    //! キャラクタ番号を設定
        SetOAM_Move( n, nX, nY );               //! 画面外に配置
        SetOAM_Disable( n, SPT_DISABLE );       //! 非表示にする
        SetOAM_Color( n, SPT_COLOR_16 );        //! 16色モードを設定
        SetOAM_Shape( n, SPT_SQUARE );          //! 形状を設定(サイズは8x8)
        SetOAM_Flip( n, 0, 0 );                 //! X: 反転なし / Y: 反転なし
        SetOAM_Palette( n, nPalIndex );         //! パレットインデックスを設定
        SetOAM_Priority( n, SPT_PRIORITY_0 );   //! 優先度を設定(0: 最戦前 / 1: 前 / 2: 後 / 3: 奥)
    }

}



// --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  タイトルシーンの初期化処理
 *
 */
void TitleScene::onEnter( void )
{
    //! 画面設定中なので表示はOFFにする
    REG_DISPCNT = MODE_0;

    Init_BGx();
    Init_Sprite();

    TBL lpTbl = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP01),
        .src = titleMap,
        .pal = 1,
        .x = 0,
        .y = 0,
        .width = 30,
        .height = 16,
        .dstX = 0,
        .dstY = 0
    };
    SetTile( &lpTbl );

    //! BG00(フォント)
    TBL TblASCII = { NULL };
    TblASCII.dst = (u16*)SCREEN_BASE_BLOCK(MAP00);
    TblASCII.src = (u16*)font_08Map;

    //! タイルの位置 - 右端(X:29(X:30は見えない))、下端(Y:15(Y:16は見えない))
    //!               中央が(15, 7)になる
    //!
    //! 表示する言葉が "Game Start" なので、中央に表示するためには、
    //! タイルの位置は(X:15 - 5)になる
    TblASCII.dstX = 10;
    TblASCII.dstY = 13;
    SetTileASCII( &TblASCII, "Game Start" );

    TblASCII.dstX = 10;
    TblASCII.dstY = 14;
    SetTileASCII( &TblASCII, "Config" );

    //! 選択のマーク
    uMenu = 0;
    TblASCII.dstX = 8;
    TblASCII.dstY = 13 + uMenu;
    SetTileASCII( &TblASCII, "*" );

    //! 画面設定が完了
    REG_DISPCNT = MODE_0 | BG0_ENABLE | BG1_ENABLE;

}


/*!
 *  @fn
 *  @brief  ロゴシーンの更新処理
 *
 */
void TitleScene::onUpdate( void )
{
    TBL TblASCII = { NULL };
    TblASCII.dst = (u16*)SCREEN_BASE_BLOCK(MAP00);
    TblASCII.src = (u16*)font_08Map;
    TblASCII.dstX = 8;
    TblASCII.dstY = 13 + uMenu;
    SetTileASCII( &TblASCII, "*" );

    u16 uKeyDowns;

//    scanKeys();
    uKeyDowns = keysDown();
    if( uKeyDowns & (KEY_START | KEY_A) ){
        // シーンチェンジ
        mgr.change( &mainGame );
    }

    if( uKeyDowns & KEY_UP ){
        uMenu = 0;
        TblASCII.dstY = 13 + 0;
        SetTileASCII( &TblASCII, "*" );
        TblASCII.dstY = 13 + 1;
        SetTileASCII( &TblASCII, " " );
    }
    if( uKeyDowns & KEY_DOWN ){
        uMenu = 1;
        TblASCII.dstY = 13 + 0;
        SetTileASCII( &TblASCII, " " );
        TblASCII.dstY = 13 + 1;
        SetTileASCII( &TblASCII, "*" );
    }


}


/*!
 *  @fn
 *  @brief  ロゴシーンの終了処理
 *
 */
void TitleScene::onExit( void )
{
    //! 画面のシーン変更になるので表示はOFFにする
    REG_DISPCNT = MODE_0;
    ResetBGxPos();
}



=======
/*!
 *	@file   01_title.cpp
 *	@brief  Game Title rendering functions.
 *	@author Your Name
 *  @date   2026-01-30
 *
 */


#include "ma2tetris.h"


extern SceneManager mgr;


// --------------------------------------------------------------------------
void TitleScene::SetPalette(void)
{
    //! パレット(0x05000000 - 0x050003FF)
#if 1
    //! 16色(0 - 15)
    dmaCopy( font_08Pal, &BG_PALETTE[ 0 ], font_08PalLen );
    //! 16色(16 - 31)
    dmaCopy( titlePal, &BG_PALETTE[ 16 ], titlePalLen );

#else
    //! 256色
#endif
}



// --------------------------------------------------------------------------
void TitleScene::Init_BGx(void)
{
    //! BG全部クリア
    int n = 0;
    for( n = 0; n < 32; n++){
//        dmaFill16( SCREEN_BASE_BLOCK(n), 0, 32 * 32 );
    }

    //! BG0(フォント)
    {
        REG_BG0CNT  = BG_16_COLOR | BG_SIZE_0 | BG_TILE_BASE(0) | BG_MAP_BASE(MAP00);

        // タイル
        dmaFill16( SCREEN_BASE_BLOCK(MAP00), 0, 32 * 32 );
        dmaCopy( font_08Tiles, CHAR_BASE_BLOCK(0), font_08TilesLen );

        // マップをクリア
        dmaCopy( font_08Map, SCREEN_BASE_BLOCK(MAP00), font_08MapLen );
        dmaFill16( SCREEN_BASE_BLOCK(MAP00), 0, 1024 );

        SetBGxPos(0, 0, 0);

    }

    //! BG1(タイトル)
    {
        REG_BG1CNT  = BG_16_COLOR | BG_SIZE_0 | BG_TILE_BASE(1) | BG_MAP_BASE(MAP01);

        // タイル
        dmaCopy( titleTiles, CHAR_BASE_BLOCK(1), titleTilesLen );

        //! titleMap は、grit が自動生成する title.h 内のある
        dmaFill16( SCREEN_BASE_BLOCK(MAP01), 0, 1024 );

        TBL Tbl = {
            .dst = (u16*)SCREEN_BASE_BLOCK(MAP01),
            .src = titleMap,
            .pal = 0,
            .width = 30,
            .height = 16,
            .dstX = 0,
            .dstY = 0
        };
        SetTile( &Tbl );

        SetBGxPos(1, 0, 0);

    }

    //! BG2, BG3 は使用しない
 
    //! パレットの設定
    SetPalette();

}



void TitleScene::Init_Sprite( void )
{
    int n = 0;
    int nX = 0;         //! オブジェクトX位置: 0 から 512
    int nY = 0;         //! オブジェクトY位置: 0 から 256
    int nPalIndex = 0;

    //! 初期化
    for( n = 0;n < 128;n++){
        SetOAM_Char( n, 0 );                    //! キャラクタ番号を設定
        SetOAM_Move( n, nX, nY );               //! 画面外に配置
        SetOAM_Disable( n, SPT_DISABLE );       //! 非表示にする
        SetOAM_Color( n, SPT_COLOR_16 );        //! 16色モードを設定
        SetOAM_Shape( n, SPT_SQUARE );          //! 形状を設定(サイズは8x8)
        SetOAM_Flip( n, 0, 0 );                 //! X: 反転なし / Y: 反転なし
        SetOAM_Palette( n, nPalIndex );         //! パレットインデックスを設定
        SetOAM_Priority( n, SPT_PRIORITY_0 );   //! 優先度を設定(0: 最戦前 / 1: 前 / 2: 後 / 3: 奥)
    }

}



// --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  タイトルシーンの初期化処理
 *
 */
void TitleScene::onEnter( void )
{
    //! 画面設定中なので表示はOFFにする
    REG_DISPCNT = MODE_0;

    Init_BGx();
    Init_Sprite();

    TBL lpTbl = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP01),
        .src = titleMap,
        .pal = 1,
        .x = 0,
        .y = 0,
        .width = 30,
        .height = 16,
        .dstX = 0,
        .dstY = 0
    };
    SetTile( &lpTbl );

    //! BG00(フォント)
    TBL TblASCII = { NULL };
    TblASCII.dst = (u16*)SCREEN_BASE_BLOCK(MAP00);
    TblASCII.src = (u16*)font_08Map;

    //! タイルの位置 - 右端(X:29(X:30は見えない))、下端(Y:15(Y:16は見えない))
    //!               中央が(15, 7)になる
    //!
    //! 表示する言葉が "Game Start" なので、中央に表示するためには、
    //! タイルの位置は(X:15 - 5)になる
    TblASCII.dstX = 10;
    TblASCII.dstY = 13;
    SetTileASCII( &TblASCII, "Game Start" );

    TblASCII.dstX = 10;
    TblASCII.dstY = 14;
    SetTileASCII( &TblASCII, "Config" );

    //! 選択のマーク
    uMenu = 0;
    TblASCII.dstX = 8;
    TblASCII.dstY = 13 + uMenu;
    SetTileASCII( &TblASCII, "*" );

    //! 画面設定が完了
    REG_DISPCNT = MODE_0 | BG0_ENABLE | BG1_ENABLE;

}


/*!
 *  @fn
 *  @brief  ロゴシーンの更新処理
 *
 */
void TitleScene::onUpdate( void )
{
    TBL TblASCII = { NULL };
    TblASCII.dst = (u16*)SCREEN_BASE_BLOCK(MAP00);
    TblASCII.src = (u16*)font_08Map;
    TblASCII.dstX = 8;
    TblASCII.dstY = 13 + uMenu;
    SetTileASCII( &TblASCII, "*" );

    u16 uKeyDowns;

//    scanKeys();
    uKeyDowns = keysDown();
    if( uKeyDowns & (KEY_START | KEY_A) ){
        // シーンチェンジ
        mgr.change( &mainGame );
    }

    if( uKeyDowns & KEY_UP ){
        uMenu = 0;
        TblASCII.dstY = 13 + 0;
        SetTileASCII( &TblASCII, "*" );
        TblASCII.dstY = 13 + 1;
        SetTileASCII( &TblASCII, " " );
    }
    if( uKeyDowns & KEY_DOWN ){
        uMenu = 1;
        TblASCII.dstY = 13 + 0;
        SetTileASCII( &TblASCII, " " );
        TblASCII.dstY = 13 + 1;
        SetTileASCII( &TblASCII, "*" );
    }


}


/*!
 *  @fn
 *  @brief  ロゴシーンの終了処理
 *
 */
void TitleScene::onExit( void )
{
    //! 画面のシーン変更になるので表示はOFFにする
    REG_DISPCNT = MODE_0;
    ResetBGxPos();
}



>>>>>>> 7a597f67b01faba60b5b546452ab24bfdb597044
