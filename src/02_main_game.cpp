/*!
 *	@file   02_main_game.cpp
 *	@brief  Main rendering functions.
 *	@author Your Name
 *  @date   2026-01-30
 *
 */


#include "ma2tetris.h"
#include "SceneManager.h"
#include "02_main_game.h"
#include "02_main_current.h"


//! タイルIDの定義(tabletop.pngのタイルIDに対応)
#define GAMEBOARD   1
#define EDGE_UL     2
#define EDGE_UC     3
#define EDGE_UR     4
#define EDGE_CL     5
#define EDGE_CC     6
#define EDGE_CR     7
#define EDGE_DL     8
#define EDGE_DC     9
#define EDGE_DR     10

#define COUNT_DOWN
#define CD_X0Y0 13
#define CD_X1Y0 14
#define CD_X2Y0 15
#define CD_X3Y0 16

#define CD_X0Y1 17
#define CD_X1Y1 18
#define CD_X2Y1 18
#define CD_X3Y1 19

#define CD_X0Y2 20
#define CD_X1Y2 18
#define CD_X2Y2 18
#define CD_X3Y2 21

#define CD_X0Y3 22
#define CD_X1Y3 23
#define CD_X2Y3 24
#define CD_X3Y3 25




extern SceneManager mgr;



// --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  FPSを表示する関数(onUpdate 関数から呼び出す)
 *  @note   この関数は、各***Sceneクラスの Init_BGx()関数で、 \
 *          BG0にフォントを設定していることを前提とする
 *  @note   FPS(フレームレート)は、1秒間の枚数(例：60fpsは1秒間に60枚) \
 *          値の参照は、xxxから行う予定
 *
 */
void GetFPS( void )
{
    TBL lpTbl = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP00),
        .src = (u16*)font_08Map,
        .pal = 0,
        .dstX = 0,
        .dstY = 0
    };
    SetTileASCII( &lpTbl, "FPS: " );
    lpTbl.dstX = 4;
    SetTilePrintf( &lpTbl, current_fps, 3 );
}



// --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  パレットを設定する関数
 *
 */
void MainGameScene::SetPalette ( void )
{
    //! [定義] dmaCory( const void* source, void* dest, u32 size );
    //! BG_PALETTE -> BGパレット全体の先頭(index 0)
    //! &BG_PALETTE[ 0 ] -> パレットパンク 0番
    //! &BG_PALETTE[ 16 ] -> パレットパンク 1番
    //!   ⋮
    //! &BG_PALETTE[ 240 ] -> パレットパンク 15番

    //! &BG_PALETTE[  0 ] -> font
    //! &BG_PALETTE[ 16 ] -> 盤(Game background)
    //! &BG_PALETTE[ 32 ] -> テトリミノ用(スプライト側で使う)

    //! パレット(0x05000000 - 0x050003FF)
    //! BG0 - パレットパンク 0番
    dmaCopy( font_08Pal, &BG_PALETTE[ 0 ], font_08PalLen );

    //! BG1 - パレットパンク 2番
//    dmaCopy( objectsPal, &BG_PALETTE[ 32 ], objectsPalLen );
//    dmaCopy( tabletopPal, &BG_PALETTE[ 32 ], tabletopPalLen );
	dmaCopy( tetriminosPal, &BG_PALETTE[ 32 ], tetriminosPalLen );

    //! BG2 - パレットパンク 1番
    dmaCopy( tabletopPal, &BG_PALETTE[ 16 ], tabletopPalLen );


    //! 256色
//    dmaCopy( tabletop_256Pal, BG_PALETTE, tabletop_256PalLen );
}



// --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  BGxの初期化処理
 *
 */
void MainGameScene::Init_BGx(void)
{
    //! BG全部クリア
/*
    int n = 0;
    for( n = 0; n < 32; n++){
        dmaFill16( SCREEN_BASE_BLOCK(n), 0, 32 * 32 );
    }
*/
    //! BG0(フォント)
    {
        REG_BG0CNT  = BG_16_COLOR | 
                      BG_SIZE_0 | 
                      BG_TILE_BASE(0) | 
                      BG_MAP_BASE(MAP00) | 
                      BG_PRIORITY(0);

        // タイル
        dmaCopy( font_08Tiles, CHAR_BASE_BLOCK(0), font_08TilesLen );

        // マップをクリア
        dmaCopy( font_08Map, SCREEN_BASE_BLOCK(MAP00), font_08MapLen );
        dmaFill16( SCREEN_BASE_BLOCK(MAP00), 0, 32 * 32 );

    }

    //! BG1(配置されたミノ)
    {
        REG_BG1CNT  = BG_16_COLOR | 
                      BG_SIZE_0 | 
                      BG_TILE_BASE(1) | 
                      BG_MAP_BASE(MAP01) | 
                      BG_PRIORITY(1);
		//! TODO: ミノの盤面の原点(X:0,Y:0)は画面中の(X:80,Y:nDispRange * 8(-4 * 8))
		//!		  Y の原点が画面外になる(盤面が、4行の存在する)
		SetBGxPos( 1, -80, currentGames.GetDispRange() * 8 );

        // タイル
        dmaCopy( tetriminosTiles, CHAR_BASE_BLOCK(1), tetriminosTilesLen );
		currentGames.SetBG1TileBase(1);

        // マップをクリア
        dmaCopy( tetriminosMap, SCREEN_BASE_BLOCK(MAP01), tetriminosMapLen );
        dmaFill16( SCREEN_BASE_BLOCK(MAP01), 0, 32 * 32 );

    }

    //! BG2(ゲームの盤面 - テトリス: 10x20)
    {
        REG_BG2CNT  = BG_16_COLOR | 
                      BG_SIZE_0 | 
                      BG_TILE_BASE(2) | 
                      BG_MAP_BASE(MAP02) | 
                      BG_PRIORITY(2);
        dmaCopy( tabletopTiles, CHAR_BASE_BLOCK(2), tabletopTilesLen );             // タイル
        dmaCopy( tabletopMap, SCREEN_BASE_BLOCK(MAP02), tabletopMapLen );           // マップをクリア
        dmaFill16( SCREEN_BASE_BLOCK(MAP02), 0, 32 * 32 );
    }

    //! BG3(背景)
    {
        REG_BG3CNT  = BG_16_COLOR | BG_SIZE_0 | BG_TILE_BASE(3) | BG_MAP_BASE(MAP03);

    }

    //! パレットの設定
    SetPalette();

}



// --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  スプライトの初期化処理
 *
 */
void MainGameScene::Init_Sprite( void )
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


/*!
 *  @fn
 *  @brief  スプライト割当(この段階では非表示) - カウントダウン
 *  @param  nOAMBase ... 割当開始OAM番号
 *  @return 割当されたスプライト数
 *
 */
int MainGameScene::ArrgtSptCount( int nOAMBase )
{
    int nPalIndex = 0;

//    int nBaseX = -32;       //!  X: -32 / 画面外
//    int nBaseY = -32;       //!  Y: -32 / 画面外

    //! 32x32 のスプライトを、240x160の画面中心に配置する場合の、左上の座標
    int nBaseX = 104;       //! X: 104
    int nBaseY = 64;        //! Y: 64

    //! スプライト側パレット - 0x5000200
    dmaCopy( objectsPal, &SPRITE_PALETTE[ nPalIndex ], objectsPalLen );

    //! タイル
    dmaCopy( objectsTiles, &SPRITE_GFX[ 0 ], objectsTilesLen );

    //! 外側上下: WIDE -> OBJ_SIZE( 0 ) -> 16x8
    int n = 0;

    //! キャラクターデザイン(No.: 0 から 1023)
    //! ただし、タイルは 1番から(0番目は透明)
    int nChr = 1;
    int nOAM = nOAMBase;

    //! 上下
    for( n = 0; n < 4; n++ ){
        //! 共通の設定
        SetOAM_Char( nOAM, nChr );
        SetOAM_Shape( nOAM, SPT_WIDE );
        SetOAM_Size( nOAM, SPT_SIZE_0 );
        SetOAM_Palette( nOAM, nPalIndex );
        SetOAM_Disable( nOAM, SPT_DISABLE );

        //! 
        switch( n ){
            case 0:     //! 左上
                SetOAM_Move( nOAM, nBaseX, nBaseY );
                SetOAM_Flip( nOAM, 0, 0 );
                break;
            case 1:     //! 右上
                SetOAM_Move( nOAM, nBaseX + 16, nBaseY );
                SetOAM_Flip( nOAM, SPT_HFLIP, 0 );
                break;
            case 2:     //! 左下
                SetOAM_Move( nOAM, nBaseX, nBaseY + 24 );
                SetOAM_Flip( nOAM, 0, SPT_VFLIP );
                break;
            case 3:     //! 右下
                SetOAM_Move( nOAM, nBaseX + 16, nBaseY + 24 );
                SetOAM_Flip( nOAM, SPT_HFLIP, SPT_VFLIP );
                break;
        }
        nOAM = nOAMBase + n + 1;
    }

    //! 外側左右: 
    //!   SQUARE のSIZE_0(8x8)を縦に2つ並べる
    //!   下側は垂直反転(右側は更に上側・下側共に水平反転)
    //!   これは、1つのスプライトを作る時に反転を使うことが出来ないため
//    nOAM = 4;
    nOAM = nOAMBase + 4;
    nChr = 3;
    for( n = 0; n < 4; n++ ){
        //! 共通の設定
        SetOAM_Char( nOAM, nChr );
        SetOAM_Shape( nOAM, SPT_SQUARE );
        SetOAM_Size( nOAM, SPT_SIZE_0 );
        SetOAM_Palette( nOAM, nPalIndex );
        SetOAM_Disable( nOAM, SPT_DISABLE );

        //! 
        switch( n ){
            case 0:
                 //! 左側の上
                SetOAM_Move( nOAM, nBaseX, nBaseY + 8 );
                SetOAM_Flip( nOAM, 0, 0 );
                break;
            case 1:
                //! 左側の下
                SetOAM_Move( nOAM, nBaseX, nBaseY + 16 );
                SetOAM_Flip( nOAM, 0, SPT_VFLIP );
                break;
            case 2:
                 //! 右側の上
                SetOAM_Move( nOAM, nBaseX + 24, nBaseY + 8 );
                SetOAM_Flip( nOAM, SPT_HFLIP, 0 );
                break;
            case 3:
                //! 右側の下
                SetOAM_Move( nOAM, nBaseX + 24, nBaseY + 16 );
                SetOAM_Flip( nOAM, SPT_HFLIP, SPT_VFLIP );
                break;
        }
//        nOAM++;
        nOAM = nOAMBase + 4 + n + 1;
        
    }

    //! カウントダウン(「３」「２」「１」「GO!」)のスプライトは、後半(8-11)を使用する
    //! キャラクタ番号は 4, 8, 12, 16 になる
    nChr = 4;
    for( n = 0; n < 4; n++ ){
        //! 共通の設定
        SetOAM_Char( nOAM, nChr );
        SetOAM_Shape( nOAM, SPT_SQUARE );
        SetOAM_Size( nOAM, SPT_SIZE_1 );
        SetOAM_Palette( nOAM, nPalIndex );
        SetOAM_Disable( nOAM, SPT_DISABLE );

        //! 
        SetOAM_Move( nOAM, nBaseX + 8, nBaseY + 8 );
//        nOAM++;
        nOAM = nOAMBase + 8 + n + 1;
        nChr += 4;
    }

    //! 使用するスプライトの範囲を保存する
    //! 0-7: 外枠、8-11: カウントダウン
//    oamRngCount.start = 0;
//    oamRngCount.end = 12;
    oamRngCount.start = nOAMBase;
    oamRngCount.end = nOAMBase + 12;

    return oamRngCount.end;
}


/*!
 *  @fn
 *  @brief  スプライト割当(この段階では非表示) - テトリミノ
 *  @param  nOAMBase ... 割当開始OAM番号
 *  @return 割当されたスプライト数
 *
 */
int MainGameScene::ArrgtSptTet( int nOAMBase )
{
    //! ミノのスプライトを登録する
    int nPalIndex = 1;
    int nChr = (20 + 1);      //! キャラクターデザイン(No.: 0 から 1023)
//    int nOAM = 12;
    int nOAM = nOAMBase;
    OAMRNG oamRngTet;
    oamRngTet.start = nOAMBase;

    //! デバッグ用
#if 0
	TBL lpTblDebug = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP00),
        .src = (u16*)font_08Map,
        .pal = 0,
        .dstX = 0,
        .dstY = 19
    };
//    SetTilePrintf( &lpTblDebug, nOAM, 5 );
//    SetTilePrintf( &lpTblDebug, nChr, 5 );
#endif //!

    //! スプライト側パレット
    dmaCopy( tetriminosPal, &SPRITE_PALETTE[ nPalIndex * 16 ], tetriminosPalLen );

    //! タイル
    //!  ここでの "nChr * 32 / 2" は、キャラクター番号(nChr)
    //! -16 は、gritが追加した透明タイル分を考慮して減らしている
    dmaCopy( tetriminosTiles, &SPRITE_GFX[ (nChr * 32 / 2) - 16 ], tetriminosTilesLen );

    int n = 0;
    int m = 0;
    for( n = 0; n < 8; n++ ){
        //! 共通の設定
        //!  - nOAM ... OAMインデックス
        //!  - nChr ... キャラクタ番号(tetriminosTilesのタイル番号に対応させる)
        for( m = 0; m < 4; m++ ){
            SetOAM_Char( nOAM, nChr );
            SetOAM_Shape( nOAM, SPT_SQUARE );
            SetOAM_Size( nOAM, SPT_SIZE_0 );
            SetOAM_Palette( nOAM, nPalIndex );
            SetOAM_Disable( nOAM, SPT_DISABLE );
            nOAM++;
        }

        //! 
//        nOAM = nOAMBase + n + 1;
        nChr++;

    }
    oamRngTet.end = nOAMBase + 12;
//    oamRngTet.end = nOAMBase + 28;

    return oamRngTet.end;
}



/*!
 *  @fn
 *  @brief  カウントダウンのスプライトを設定する
 *  @param  nVisible  ... 表示するかどうか
 *                        (0:非表示, 1:表示「３」, 2:表示「２」, 3:表示「１」, 4:表示「GO!」)
 *  @param  nX        ... X座標
 *  @param  nY        ... Y座標
 *
 */
void MainGameScene::SetSptCount( int nVisible, int nX, int nY )
{
    //! この関数は ArrgtSptCount で割り当てが完了しているスプライトを表示/非表示するための関数

    int n = 0;

    //! カウントダウンのスプライトは、ArrgtSptCount で割り当てた番号の後半(8-11)を使用する
    int nOAM = oamRngCount.start + 8;

    //! 外側
    int nOuterOAM = (nVisible == 0) ? SPT_DISABLE : SPT_VISIBLE;
    for( n = 0; n < 8; n++){
        SetOAM_Disable( oamRngCount.start + n, nOuterOAM );
    }

    // 一旦 4つ全てのカウントスプライト(3, 2, 1, GO!) を非表示にする
    for( n = 0; n < 4; n++) {
        SetOAM_Disable( nOAM + n, SPT_DISABLE );
    }

    // nVisibleが 1〜4 のときだけ表示処理をする
    // if文を使いたくない場合は、範囲チェック用の計算を入れる
    int isVisibleRange = (nVisible >= 1) && (nVisible <= 4);
    
    // 正しい添字計算：単純に (nVisible - 1)
    if( isVisibleRange != 0 ){ 
        int nActiveCount = nOAM + (nVisible - 1); 
        SetOAM_Disable( nActiveCount, SPT_VISIBLE );
    }

}



// --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  状態テーブルの初期化
 *  @note   「状態テーブル」とは、class MainGameScene 内の状態を番号で管理するテーブルである。
 *
 */
void MainGameScene::Table_Init( void )
{
    //! 状態テーブルの初期化
    op_table[ 0 ] = &MainGameScene::GamePreCountdown;     //! ゲーム前のカウントダウン
	op_table[ 1 ] = &MainGameScene::GameProcessing;
    op_table[ 2 ] = &MainGameScene::GameOver;

    nOp_current = 0;		//! 最初はゲーム前のカウントダウンからスタートする
    nOp_Prog_fps = 0;
    nOp_Prog_Count = 0;		//! ゲーム前のカウントダウンの状態進行
}


//! 状態テーブルの定義 --------------------------------------------------------
/*!
 *  @fn
 *  @brief  状態テーブル - ゲーム前のカウントダウン
 *  @note   ゲーム開始前に、カウントダウン(「３」、「２」、「１」、「Go!」)の表示がされる \
 *          このカウント表示は、時間に応じて(2秒から3秒ぐらい？)変化して最終的には「Go!」の \
 *          表示が出て(2秒から3秒ぐらい？)で、ゲーム本編に GameProcessing() に移動する
 * @note    カウント表示のための時間は、xxxから値を参照する
 *
 */
int MainGameScene::GamePreCountdown( void )
{
    //! ASCII文字の描画
/*
	TBL TblASCII = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP00),
        .src = (u16*)font_08Map,
        .dstX = 10,
        .dstY = 19
    };
//    SetTileASCII( &TblASCII, "PreGameCountdown" );
*/
/*
    TBL lpTbl = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP02),
        .src = (u16*)tabletopMap,
        .tileID = 16,
        .pal = 0,
        .width = 4,
        .height = 4,
        .dstX = 0,
        .dstY = 5
    };
//    SetTilePattern( TILE_NORMAL, &lpTbl );
*/
/*
    TBL lpTblDebug = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP00),
        .src = (u16*)font_08Map,
        .pal = 0,
        .dstX = 0,
        .dstY = 19
    };
    lpTblDebug.dstX = 0;
    lpTblDebug.dstY = 18;
    SetTileASCII( &lpTblDebug, "nOp1:" );
    lpTblDebug.dstX = 5;
    SetTilePrintf( &lpTblDebug, nOp_Prog_Count, 5 );

    lpTblDebug.dstX = 0;
    lpTblDebug.dstY = 19;
    SetTileASCII( &lpTblDebug, "nOp2:" );
    lpTblDebug.dstX = 5;
    SetTilePrintf( &lpTblDebug, nOp_Prog_fps, 5 );
*/
    nOp_Prog_fps++; 

    // 64フレーム(1秒)ごとに1増える (64は 2の6乗なので右シフトで計算可能)
    // 0~63=0, 64~127=1, 128~191=2, 192~255=3, 256~319=4, 320~511=5
    // ただし、初期値を 1 にするために +1 する
    nOp_Prog_Count = (nOp_Prog_fps >> 6) + 1;

    // スプライト表示
    SetSptCount( nOp_Prog_Count, 104, 64 );

    //! nOp_current を 0 から 1 にすることで、状態テーブルの次の処理に移る  
    int isFinished = (nOp_Prog_Count / 5);

    //! ボタン操作による状態遷移の処理も入れる
    //! カウントダウン途中でも遷移は可能

    u16 uKeys = keysDown();
    //! 1. Bボタンでタイトルに戻る(キャンセル)
    if( uKeys & KEY_B ){
        // シーンチェンジ
        SetSptCount( 0, 104, 64 );  //! カウントダウンのスプライトを非表示にする
        mgr.change( &title );
        return -1;
    }

    //! 2. A, 十字, START, SELECTボタンでカウントダウンをスキップしてゲーム中の処理に移る
    if( uKeys & (KEY_START | KEY_SELECT | KEY_A | DPAD) ){
        //! カウントダウンが終わったら、ゲーム中の処理に移る
        currentGames.Reset();       //! ゲームの状態をリセットする
        SetSptCount( 0, 104, 64 );  //! カウントダウンのスプライトを非表示にする
        nOp_current = 1;            //! ゲーム中の処理に移る(GameProcessing)
        return 1;
    }

    //! 3. カウントダウンを最後まで見て、ゲーム中の処理に移る
    if( isFinished != 0 ){
        currentGames.Reset();       //! ゲームの状態をリセットする
        SetSptCount( 0, 104, 64 );  //! カウントダウンのスプライトを非表示にする
        isFinished = 1;
        nOp_current = 1;            //! ゲーム中の処理に移る(GameProcessing)
    }
        
    return 0;
}


// --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  状態テーブル - ゲーム中の処理
 *  @param  
 *
 */
int MainGameScene::GameProcessing( void )
{
	return currentGames.GameProc();
}



/*!
 *  @fn
 *  @brief  状態テーブルの定義 - ゲームオーバー
 *  @param  
 *  @return 
 *
 */
int MainGameScene::GameOver( void )
{
    return 0;
}



//! -------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  画面にゲーム中の情報を描画する関数
 *
 */
void MainGameScene::DrawInfo( void )
{
    TBL lpTblASCII = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP00),
        .src = (u16*)font_08Map,
        .pal = 0
    };

	//! ミノ(ホールド表示)
	TBL lpTblBG1 = {
		.dst = (u16*)SCREEN_BASE_BLOCK(MAP01),
		.src = (u16*)tetriminosMap,
        .pal = 2				
	};

	//! ゲーム情報 - 左側
	const u16 uAscBaseY = 1;
	const u16 uAscLv = uAscBaseY + 6;
	const u16 uAscLvNumY = uAscLv + 1;
	const u16 uAscNineY = uAscLvNumY + 2;
	const u16 uAscNinrNumY = uAscNineY + 1;
	const u16 uAscScoreY = uAscNinrNumY + 2;
	const u16 uAscScoreNumY = uAscScoreY + 1;

	//! ゲーム情報 - 右側
	const u16 uAscNextY = uAscBaseY + 1;

	//! ゲーム情報 - ミノ
	const u16 uHoldY = currentGames.GetDispRange() + 4;			//! (BG1)ミノ
	const u16 uNextY = currentGames.GetDispRange() + 3;			//! (BG1)ミノ

    //! 左側
    //! ホールド(落下中のミノを1つだけストックし、後で使える機能)
    lpTblASCII.dstX = 1;
    lpTblASCII.dstY = uAscBaseY;
    SetTileASCII( &lpTblASCII, "Hold:" );

	lpTblBG1.dstX = 0;
	lpTblBG1.dstY = 0;

//char str[256] = "\0";
//sprintf(str, "DrawInfo: %d", currentGames.nHoldTet);
//mgbalog(DEBUG, str);

	//! currentGames.DrawTetHoldは nOp_current == 1 の部分で呼び出されるので、ここでは呼び出さない

	//! レベル(ミノの落下速度 = 1から20まで)
    lpTblASCII.dstX = 1;
    lpTblASCII.dstY = uAscLv;
    SetTileASCII( &lpTblASCII, "Level:" );
    lpTblASCII.dstX = 7;
    lpTblASCII.dstY = uAscLvNumY;
    SetTilePrintf( &lpTblASCII, currentGames.GetLevel() + 1, 2 );

    //! ライン(消したライン数)
    lpTblASCII.dstX = 1;
    lpTblASCII.dstY = uAscNineY;
    SetTileASCII( &lpTblASCII, "Lines:" );
    lpTblASCII.dstX = 1;
    lpTblASCII.dstY = uAscNinrNumY;
    SetTilePrintf( &lpTblASCII, currentGames.GetLines(), 8 );

    //! スコア
    //! 0から8桁(1000万点)まで表示できるようにする予定
    //! SCORE_MAX = 99999999(0x05F5E0FF) カンスト(カウンターストップ)させる予定 
    lpTblASCII.dstX = 1;
    lpTblASCII.dstY = uAscScoreY;
    SetTileASCII( &lpTblASCII, "Score:" );
    lpTblASCII.dstX = 1;
    lpTblASCII.dstY = uAscScoreNumY;
    SetTilePrintf( &lpTblASCII, currentGames.GetScoreInc(), 8 );

    //! 右側
    //! ネクスト
    lpTblASCII.dstX = 21;
    lpTblASCII.dstY = 1;
    SetTileASCII( &lpTblASCII, "Next:" );

	if( nOp_current == 1 ) {
		lpTblBG1.dstX = 0;
		lpTblBG1.dstY = 0;

		//! BG1のスクロール左上が(X:-80,Y:0) -> ミノの表示位置の左上が(X:0,Y:0)にある
		//! その場合、Holdのミノの表示位置は、(X:-12,Y:uHoldY) になる
		//! その場合、Nextのミノの表示位置は、(X:12,Y:uNextY) になる
		currentGames.DrawTetHold( &lpTblBG1, -8, uHoldY );
		currentGames.DrawTetNext( &lpTblBG1, 12, uNextY );
	}

}


//! -------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  シーンの初期化処理
 *
 */
void MainGameScene::onEnter( void )
{
    //! 画面設定中なので表示はOFFにする
    REG_DISPCNT = MODE_0 | OBJ_1D_MAP;

    //! 各BGの初期化
	Init_BGx();
	Init_Sprite();          //! スプライトの初期化
    
    int nSptCountLen = 0;
//	int nSptTetLen = 0;
    nSptCountLen = ArrgtSptCount( 0 );              //!  - カウントダウンのスプライト割当(表示はしない)
//	nSptTetLen   = ArrgtSptTet( nSptCountLen );		//!  - テトリミノのスプライト割当(表示はしない)
	ArrgtSptTet( nSptCountLen );		//!  - テトリミノのスプライト割当(表示はしない)

    //! 状態テーブルの初期化
    Table_Init();

    // ゲームの盤面を描画 - TBL構造体は使い回す
    TBL lpTbl = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP02),
        .src = (u16*)tabletopMap,
        .tileID = GAMEBOARD,    //! 盤面のタイルID
        .pal = 1,
        .width = 10,
        .height = 20,
        .dstX = 10,     //! 盤面の左上に配置
        .dstY = 0
    };
    SetSingleTile( &lpTbl );

    //! 左右の外枠を描画
    lpTbl.dstY = 0;

    //! 1. EDGEを定義
    EDGE e = {
        .UpLeft       = EDGE_UL,
        .UpCenter     = EDGE_UC,
        .UpRight      = EDGE_UR,
        .CenterLeft   = EDGE_CL,
        .CenterCenter = EDGE_CC,    //! 内部のタイルID
        .CenterRight  = EDGE_CR,
        .DownLeft     = EDGE_DL,
        .DownCenter   = EDGE_DC,
        .DownRight    = EDGE_DR
    };

    //! 左枠を描画
    lpTbl.dstX = 0;
    SetEdgeTile( &lpTbl, &e );

    //! 右枠を描画
    lpTbl.dstX = 20;
    lpTbl.dstY = 0;
    SetEdgeTile( &lpTbl, &e );

    //! 画面設定が完了
    REG_DISPCNT = 
        MODE_0 | OBJ_1D_MAP | OBJ_ENABLE | 
        BG0_ENABLE | BG1_ENABLE | BG2_ENABLE ;

//    SetMode( MODE_0 | 
//        OBJ_ENABLE | OBJ_1D_MAP | 
//        BG0_ENABLE | BG1_ENABLE | BG2_ENABLE /*| BG3_ENABLE*/ );

}


/*!
 *  @fn
 *  @brief  ゲームシーンの更新処理
 *
 */
void MainGameScene::onUpdate( void )
{
    //! FPS(フレームレート)は、1秒間の枚数(例：60fpsは1秒間に60枚)
    GetFPS();

    //! キー状態取得
    uKeyUps = keysUp();
    uKeyDowns = keysDown();
	uKeyHelds = keysHeld();

//    currentGames.uKeyUps = uKeyUps;
//    currentGames.uKeyDowns = uKeyDowns;
//    currentGames.uKeyHelds = uKeyHelds;
    currentGames.SetKeyUps(uKeyUps);
    currentGames.SetKeyDowns(uKeyDowns);
    currentGames.SetKeyHelds(uKeyHelds);

//char str[256] = "\0";			
//sprintf(str, ">>uKeyDowns: 0x%x", currentGames.uKeyDowns);
//mgbalog(DEBUG, str);

    //! 状態テーブル
    DrawInfo();

    // 「状態テーブル」から、状態に応じた処理を呼び出す
    (this->*op_table[ nOp_current ])();

}


/*!
 *  @fn
 *  @brief  ゲームシーンの終了処理
 *
 */
void MainGameScene::onExit( void )
{
    //! 画面のシーン変更になるので表示はOFFにする
    REG_DISPCNT = MODE_0;
    ResetBGxPos();

}



