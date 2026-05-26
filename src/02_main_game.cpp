<<<<<<< HEAD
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
    dmaCopy( tabletopPal, &BG_PALETTE[ 32 ], tabletopPalLen );

    //! BG2 - パレットパンク 1番
    dmaCopy( tabletopPal, &BG_PALETTE[ 16 ], tabletopPalLen );


    //! 256色
//    dmaCopy( tabletop_256Pal, BG_PALETTE, tabletop_256PalLen );
}



// --------------------------------------------------------------------------
/*!  @fn
 *   @brief  BGxの初期化処理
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

    //! BG1(配置されたテトリミノ)
    {
        REG_BG1CNT  = BG_16_COLOR | 
                      BG_SIZE_0 | 
                      BG_TILE_BASE(1) | 
                      BG_MAP_BASE(MAP01) | 
                      BG_PRIORITY(1);

        // タイル
        dmaCopy( tetriminosTiles, CHAR_BASE_BLOCK(1), tetriminosTilesLen );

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
    //! テトリミノのスプライトを登録する
    int nPalIndex = 1;
    int nChr = (20 + 1);      //! キャラクターデザイン(No.: 0 から 1023)
//    int nOAM = 12;
    int nOAM = nOAMBase;
    OAMRNG oamRngTet;
    oamRngTet.start = nOAMBase;

    //! デバッグ用
    TBL lpTblDebug = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP00),
        .src = (u16*)font_08Map,
        .pal = 0,
        .dstX = 0,
        .dstY = 19
    };
//    SetTilePrintf( &lpTblDebug, nOAM, 5 );
//    SetTilePrintf( &lpTblDebug, nChr, 5 );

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
    op_table[ 0 ] = &MainGameScene::PreGameCountdown;     //! ゲーム前のカウントダウン
    op_table[ 1 ] = &MainGameScene::GameProcessing;
    op_table[ 2 ] = &MainGameScene::GameOver;

    nOp_current = 0;    //! 最初はゲーム前のカウントダウンからスタートする
    nOp_Prog_fps = 0;
    nOp_Prog_Count = 0;   //! ゲーム前のカウントダウンの状態進行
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
int MainGameScene::PreGameCountdown( void )
{
    //! ASCII文字の描画
    TBL TblASCII = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP00),
        .src = (u16*)font_08Map,
        .dstX = 10,
        .dstY = 19
    };
//    SetTileASCII( &TblASCII, "PreGameCountdown" );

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



/*!
 *  @fn
 *  @brief  状態テーブル - ゲーム中の処理
 *  @param  
 *
 */
int MainGameScene::GameProcessing( void )
{
    //! ASCII文字の描画
    TBL TblASCII = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP00),
        .src = (u16*)font_08Map,
        .dstX = 0,
        .dstY = 16
    };
    SetTileASCII( &TblASCII, "Processing" );

    //! ゲーム動いている時だけ UpdateFall() を呼び出す
    if( currentGames.nPause == 0 ){
        //! 自然落下
        UpdateFall();        
    }

    //! 画面にゲーム中のテトリミノを描画する・状態の変化処理を行う関数
    DrawTetriminos();
    DrawTetriminosShaping();

    //! 操作関係の処理
    KeyMainGame();
    return 0;
}



/*!
 *  @fn
 *  @brief  状態テーブル - テトリミノの自然落下
 *  @param  
 *
 */
void MainGameScene::UpdateFall( void )
{
    //! 落下可能 -  落下タイプ(NES or Guidelines)
//    UpdateFall_NES();
    UpdateFall_Guidelines();

    //! 落下(基準点から右に4マスを調べる)
    int nX = 0;
    int nBest = -1;
    for( nX = 0; nX < 4; nX++ ){
        if( currentGames.nBtm[ nX ] == -1 ) {
            //! 0から3まで空白
            continue;
        }
        else {
            //! 0から3までのうち、最も下にあるマスを見つける
            if( currentGames.nBtm[ nX ] > nBest ){
                nBest = currentGames.nBtm[ nX ];
            }

        }
    }

	//! ここでする処理
	//!  - 現在落としているテトと既に配置されているテトの衝突判定
	//!  - テトが揃った行の消去処理・Nodeの変更
	{
#if ENABLED_NODE
		//! Node を底辺側から見る
		Node* tail = currentGames.GetTail( currentGames.nodes );
//		currentGames.nodes[];
		TBL TblASCII = {
			.dst = (u16*)SCREEN_BASE_BLOCK(MAP00),
			.src = (u16*)font_08Map,
			.dstX = 28,
			.dstY = 19
		};
		SetTilePrintf( &TblASCII, tail->nRowIndex, 2 );

		//! 底辺から順に、テトが揃っている行を探す
		//! tail の初期値は、底辺(画面外)の行を指す Node であるため、初めから prev +1 の行を見ていく
		s16 nBitX = 0;
		tail = tail->prev;
		while( tail->prev != NULL ) {
			//! currentGames.nCurTetPos.x は、相対値(今操作しているミノの左上)
			//! これに対して currentGames.uTetSpace が絶対値なる

			//! uTetSpace は、nodes.uTet に置き換える必要がある
			for( nBitX = 0; nBitX < 4; nBitX++ ){
				currentGames.nCurTetPos.x + currentGames.nBtm[ nBitX ];
				//! uTet の 
				//!  - Bit:15から11 と Bit:0 は壁(1固定)
				//!  - Bit:10から1 は盤面(0 or 1)
//				tail->uTet
//				nBitValue = (nBits >> (11 - currentGames.nCurTetPos.x)) & 0x1;
			}

			//! currentGames.nCurTetPos.y
			if( tail->nRowIndex == currentGames.nBtm[ 0 ] ){
				//! 揃っている行を見つけた
				SetTilePrintf( &TblASCII, tail->nRowIndex, 2 );
			}

			//! 次の行を見る
			tail = tail->prev;
		}
#else
		
#endif //! ENABLED_NODE
	}

	//! 下に既にブロックがある場合
//	currentGames.nCurTetPos.x;
//    currentGames.nCurTetPos.y;
    s16 nFallLimit = (LOWEST - 1) - nBest;
    if( nBest == -1 ){
        //! X:0 から X:3 まで全て空白
    }
    else {
        //! uBest が 0から3の時
//        if( (nBest >= 0) && (nBest <= 3) ){
//        nFallLimit = (LOWEST - 1) - nBest;
        if( currentGames.nCurTetPos.y >= nFallLimit ){
            currentGames.nCurTetPos.y = nFallLimit;
            //! 底辺に達した
            currentGames.fallAccum.Clear();
        }
    }

}


/*!
 *  @fn
 *  @brief  NESスタイルの自然落下処理
 *  @note   NESスタイルの自然落下処理は、重力(１フレームあたりの落下量)を整数で管理し、
 *          落下量が1以上になったときにテトリミノを落下させる方法で実装する
 *          これにより、重力が整数の値のときは、落下量が正確に管理される一方で、
 *          重力が小数点以下の値のときは、落下量が1になるまでのフレーム数を管理することになる
 *
 */
void MainGameScene::UpdateFall_NES( void )
{
    //! 現在の重力(１フレームあたりの落下量)を更新する
    currentGames.uFallCount--;
    if( currentGames.uFallCount <= 0 ){
        //! 落下速度が0のとき、一段落下させる
        currentGames.nCurTetPos.y++;

        //! 次のフレームのために、落下カウンタをリセットする
        currentGames.uFallCount = uGravitrTable[ currentGames.nLv ];
    }
}


/*!
 *  @fn
 *  @brief  ガイドラインスタイルの自然落下処理
 *  @note   ガイドラインスタイルの自然落下処理は、重力(１フレームあたりの落下量)を
 *          小数点以下も含めて管理し、落下量が1以上になったときにテトリミノを落下させる方法で実装する
 *          これにより、重力が小数点以下の値のときも、正確に落下量を管理することができる
 *
 */
void MainGameScene::UpdateFall_Guidelines( void )
{
    //! 毎フレーム、落下量を加算
    currentGames.fallAccum += currentGames.gravity;

    //! 何マス落ちる？
    s16 move = currentGames.fallAccum.GetInteger();

    //! 実際に落下
    currentGames.nCurTetPos.y += move;

    //! 使った整数部分を消す
    currentGames.fallAccum.ClearInteger();

}



int MainGameScene::CanMoveDown( void )
{
    int n = 0;
    int x = 0;
    int y = 0;
    int newY = 0;
/*
    for ( n = 0; n < 4; n++) {
        x = block[ n ].x;
        y = block[ n ].y;
        newY = y + 1;

        // ① 画面外チェック
        if (newY >= FIELD_HEIGHT) {
            return 0;
        }

        // ② フィールド衝突チェック
        if (field[newY][x] != EMPTY) {
            return 0;
        }
    }
*/
    return 0; //1;
}



/*!
 *  @fn
 *  @brief  左・右キーの操作
 *  @param  uIsRight ... ゼロ以外(true) / ゼロ(false)
 *
 */
void MainGameScene::KeyHoraizon( u16 uIsRight )
{
    //! DAS(Delay Auto Shift) ... 押しっぱなしの溜め
    //! ARR(Auto Repeat Rate) ... DAS後の移動速度
    u16 uKeys = (uIsRight) ? KEY_RIGHT : KEY_LEFT;
    s16 nDir  = (uIsRight) ? 1 : -1;

    //! 移動処理を共通の変数で管理
    u16 uShouldMove = 0;

    if( uKeyDowns & uKeys ){
        //! 1. 押した瞬間に移動
        uShouldMove = 1;
        currentGames.nDASTimer = 0;
        currentGames.nARRTimer = 0; // ARRもリセットしておくと挙動が安定します
    }
    else if( uKeyHelds & uKeys ){
        //! 2. 長押しによる連続移動
        currentGames.nDASTimer++;
        if( currentGames.nDASTimer > DAS ){
            currentGames.nARRTimer++;
            if( currentGames.nARRTimer >= ARR ){
                uShouldMove = 1;
                currentGames.nARRTimer = 0;
            }
        }
    }

    //! 移動フラグが立っていたら座標を更新
    if( uShouldMove != 0 ){
        s16 nextX = currentGames.nCurTetPos.x + nDir;
        if( (nextX >= currentGames.nLeftX) && (nextX <= (9 - currentGames.nRightX)) ){
            currentGames.nCurTetPos.x = nextX;
        }
    }

}


/*!
 *  @fn
 *  @brief  状態テーブル - ゲーム中の操作関係の処理
 *
 */
void MainGameScene::KeyMainGame( void )
{
#if 1
    char strKey[ 14 ] = { NULL };
    strKey[ 0 ] = (uKeyHelds & KEY_L)      ? 'L' : ' ';
    strKey[ 1 ] = (uKeyHelds & KEY_LEFT)   ? '+' : ' ';
    strKey[ 2 ] = (uKeyHelds & KEY_DOWN)   ? '+' : ' ';
    strKey[ 3 ] = (uKeyHelds & KEY_UP)     ? '+' : ' ';
    strKey[ 4 ] = (uKeyHelds & KEY_RIGHT)  ? '+' : ' ';
    strKey[ 5 ] = (uKeyHelds & KEY_SELECT) ? 'S' : ' ';
    strKey[ 6 ] = (uKeyHelds & KEY_START)  ? 'T' : ' ';
    strKey[ 7 ] = (uKeyHelds & KEY_B)      ? 'B' : ' ';
    strKey[ 8 ] = (uKeyHelds & KEY_A)      ? 'A' : ' ';
    strKey[ 9 ] = (uKeyHelds & KEY_R)      ? 'R' : ' ';
    TBL TblDbg = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP00),
        .src = (u16*)font_08Map,
        .dstX = 0,
        .dstY = 17
    };
    SetTileASCII( &TblDbg, strKey );
#endif //! DEBUG

    //! 現在持っているテトリミノ
    u16 uCurTet = currentGames.nCurrentTet;
    TBL lpTbl = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP00),
        .src = (u16*)font_08Map,
        .pal = 0,
        .dstX = 20,
        .dstY = 19
    };

    //! ゲーム中・一時停止の切り替え
    if( uKeyDowns & (KEY_SELECT | KEY_START) ){
        DrawPause();
    }

    if( currentGames.nPause == 0 ){
        //! 
/*
        if( uKeyDowns & (KEY_L | KEY_R) ){
            // ホールド機能
            if( nHold == 0 ){
            }
        }
*/
        if( uKeyDowns & KEY_A ){
            //! 時計周り
        }
        if( uKeyDowns & KEY_B ){
            //! 逆周り
        }

        //! KEY_RIGHT ... +1
        //! KEY_LEFT  ... -1
        KeyHoraizon( 1/*KEY_RIGHT*/ );      //! 右に移動
        KeyHoraizon( 0/*KEY_LEFT*/ );       //! 左に移動

        if( uKeyDowns & KEY_DOWN ){
            // 速く落とす
        }
        if( uKeyDowns & KEY_UP ){
            // 一瞬で落とす
        }

    }

}



/*!
 *  @fn
 *  @brief  状態テーブルの定義 - ゲームオーバー
 *  @param  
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

    //! 左側
    //! ホールド(落下中のミノを1つだけストックし、後で使える機能)
    lpTblASCII.dstX = 1;
    lpTblASCII.dstY = 1;
    SetTileASCII( &lpTblASCII, "Hold:" );
//    currentGames.nHold

    //! レベル(ミノの落下速度 = 1から20まで)
    lpTblASCII.dstX = 1;
    lpTblASCII.dstY = 4;
    SetTileASCII( &lpTblASCII, "Level:" );
    lpTblASCII.dstX = 7;
    lpTblASCII.dstY = 5;
    SetTilePrintf( &lpTblASCII, currentGames.nLv + 1, 2 );

    //! ライン(消したライン数)
    lpTblASCII.dstX = 1;
    lpTblASCII.dstY = 7;
    SetTileASCII( &lpTblASCII, "Lines:" );
    lpTblASCII.dstX = 1;
    lpTblASCII.dstY = 8;
    SetTilePrintf( &lpTblASCII, currentGames.nLines, 8 );

    //! スコア
    //! 0から8桁(1000万点)まで表示できるようにする予定
    //! SCORE_MAX = 99999999(0x05F5E0FF) カンスト(カウンターストップ)させる予定 
    lpTblASCII.dstX = 1;
    lpTblASCII.dstY = 10;
    SetTileASCII( &lpTblASCII, "Score:" );
    lpTblASCII.dstX = 1;
    lpTblASCII.dstY = 11;
    SetTilePrintf( &lpTblASCII, currentGames.nScore, 8 );

    //! 右側
    //! ネクスト
    lpTblASCII.dstX = 21;
    lpTblASCII.dstY = 1;
    SetTileASCII( &lpTblASCII, "Next:" );

//    currentGames.nNext[ 0 ]

}


/*!
 *  @fn
 *  @brief  画面にゲーム中のテトリミノを描画する・状態の変化処理を行う関数
 *
 */
void MainGameScene::DrawTetriminos( void )
{
    //! テトリミノを配置できる範囲と上下左右に壁を追加(X:0-9(+2), Y:0-19(+6))

    //! [変数のルール]
    //!  - 0: 空き, 1: 塗りつぶし(壁も含む)
    //!  - テトリミノの配置可能範囲は、X:1-10, Y:5-24
    //!  - 変数は下位側を使う
    //!  - 上側の画面外からテトリミノが落ちてくるため、Y:0は空きにする
    //!    画面に表示される範囲は、Y:5-24である
    //!  - テトリミノが揃ったラインを消すときは、上の行を下に落とす
    //!    そのため、6行目から25行目までは動的に位置が変わる
    //!  - currentGames.uTetSpace[ 25 ] は移動しない
    //!  - currentGames.uTetSpace は、
	//!	   左端がBit15になる(Bit11以下は壁)
	//!    右端がBit0になる
    //!  例)
    //!      ＊■□□□□□□□□□＊  →  0b1111 1000 0000 0001
    //!      ＊■■■□□□□□□□＊  →  0b1111 1110 0000 0001
    //!

    //! Test
#if ENABLED_NODE
	currentGames.nodes[  0 ].uTet = 0b1111100000000001;
	currentGames.nodes[  1 ].uTet = 0b1111100000000001;
	currentGames.nodes[  2 ].uTet = 0b1111100000000001;
	currentGames.nodes[  3 ].uTet = 0b1111100000000001;
	currentGames.nodes[  4 ].uTet = 0b1111100000000001;
	currentGames.nodes[  5 ].uTet = 0b1111100000000001;
	currentGames.nodes[  6 ].uTet = 0b1111100000000001;
	currentGames.nodes[  7 ].uTet = 0b1111100000000001;
	currentGames.nodes[  8 ].uTet = 0b1111100000000001;
	currentGames.nodes[  9 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 10 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 11 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 12 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 13 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 14 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 15 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 16 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 17 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 18 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 19 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 20 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 21 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 22 ].uTet = 0b1111100000000101;
	currentGames.nodes[ 23 ].uTet = 0b1111111111111111;
	currentGames.nodes[ 24 ].uTet = 0b1111111100000001;

    //! テトリミノの配置可能範囲を、uTetSpace[ 6 ] から uTetSpace[ 25 ] とする
	TBL lpTblTet = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP01),
        .src = (u16*)tetriminosMap,
        .pal = 2
    };
    lpTblTet.dstX = 10;
    lpTblTet.dstY = 0;

//! 左橋(1+10+1) ... 11
//	nBitValue = (nBits >> (11 - nX)) & 0x1;

    u16 nX, nY, n;
	Node nodes = *currentGames.list.head;
	for( n = 0; n < VERTOUTSIDE; n++){
		if( nodes.next == NULL ){
			//! 終端(次のノードが無い)
			break;
		}
		nodes = *nodes.next;
	}
    for( nY = 0; nY < 20; nY++ ){
        for( nX = 0; nX < 10; nX++ ){
//            if( (currentGames.uTetSpace[ nY + 5 ] >> (10 - nX)) & 0x1 ){
            if( (nodes.uTet >> (10 - nX)) & 0x1 ){
                SetOneTile( &lpTblTet, nX, nY, 2 );    //! 塗りつぶしのタイルを配置する
            }
            else {
                SetOneTile( &lpTblTet, nX, nY, 0 );    //! 空きのタイルを配置する
            }
        }
		nodes = *nodes.next;
    }
#else
	currentGames.uTetSpace[  0 ] = 0b1111100000000001;
	currentGames.uTetSpace[  1 ] = 0b1111100000000001;
	currentGames.uTetSpace[  2 ] = 0b1111100000000001;
	currentGames.uTetSpace[  3 ] = 0b1111100000000001;
	currentGames.uTetSpace[  4 ] = 0b1111100000000001;
	currentGames.uTetSpace[  5 ] = 0b1111100000000001;
	currentGames.uTetSpace[  6 ] = 0b1111100000000001;
	currentGames.uTetSpace[  7 ] = 0b1111100000000001;
	currentGames.uTetSpace[  8 ] = 0b1111100000000001;
	currentGames.uTetSpace[  9 ] = 0b1111100000000001;
	currentGames.uTetSpace[ 10 ] = 0b1111100000000001;
	currentGames.uTetSpace[ 12 ] = 0b1111100000000001;
	currentGames.uTetSpace[ 13 ] = 0b1111100000000001;
	currentGames.uTetSpace[ 14 ] = 0b1111100000000001;
	currentGames.uTetSpace[ 15 ] = 0b1111100000000001;
	currentGames.uTetSpace[ 16 ] = 0b1111100000000001;
	currentGames.uTetSpace[ 17 ] = 0b1111100000000001;
	currentGames.uTetSpace[ 18 ] = 0b1111100000000001;
	currentGames.uTetSpace[ 19 ] = 0b1111100000000001;
	currentGames.uTetSpace[ 20 ] = 0b1111100000000001;
	currentGames.uTetSpace[ 21 ] = 0b1111100000000001;
	currentGames.uTetSpace[ 22 ] = 0b1111100000000101;
	currentGames.uTetSpace[ 23 ] = 0b1111111111111111;
	currentGames.uTetSpace[ 24 ] = 0b1111111100000001;
	currentGames.uTetSpace[ 25 ] = 0xffff;	//! 底辺

    //! テトリミノの配置可能範囲を、uTetSpace[ 6 ] から uTetSpace[ 25 ] とする
	TBL lpTblTet = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP01),
        .src = (u16*)tetriminosMap,
        .pal = 2
    };
    lpTblTet.dstX = 10;
    lpTblTet.dstY = 0;

//! 左橋(1+10+1) ... 11
//	nBitValue = (nBits >> (11 - nX)) & 0x1;

    u16 nX, nY, n;
    for( nY = 0; nY < 20; nY++ ){
        for( nX = 0; nX < 10; nX++ ){
            if( (currentGames.uTetSpace[ nY + 5 ] >> (10 - nX)) & 0x1 ){
                SetOneTile( &lpTblTet, nX, nY, 2 );    //! 塗りつぶしのタイルを配置する
            }
            else {
                SetOneTile( &lpTblTet, nX, nY, 0 );    //! 空きのタイルを配置する
            }
        }
		nodes = *nodes.next;
    }

#endif //! ENABLED_NODE


    //! デバッグ用
    {
        TBL lpTblDebug = {
            .dst = (u16*)SCREEN_BASE_BLOCK(MAP00),
            .src = (u16*)font_08Map,
            .pal = 0,
            .dstX = 20,
            .dstY = 0
        };
        int n = 0;
        for( n = 0; n < 20; n++) {
            SetTilePrintf( &lpTblDebug, currentGames.nTetIndex[ currentGames.nDispRange + n ], 3 );
            lpTblDebug.dstY = (n + 1);
        }
    }

}


/*!
 *  @fn
 *  @brief  テトリミノを描画する関数 - 動いているテトリミノはスプライトで書く
 *
 */
void MainGameScene::DrawTetriminosShaping( void )
{
    OAMRNG oamRngTet;
    oamRngTet.start = 12;   //! テトリミノのスプライトの開始番号

    //! 各テトリミノの番号
    //! oamRngTet.start == 12
    //! Grey(ホールド後) +0-3
    //! I ... +4-7
    //! O ... +8-11
    //! S ... +12-15
    //! Z ... +16-19
    //! J ... +20-23
    //! L ... +24-27
    //! T ... +28-31

    //! nBaseX, nBaseY はスプライト値なので、nCurTetPos(座標(X:0から9))は、拡大(8倍)する
    //! テトリミノの基準X座標(左側X:0 →  9:右側X)
    u16 nBaseX = 80 + ( currentGames.nCurTetPos.x                * 8);
    //! テトリミノの基準Y座標(上側Y:0 ↓ 19:下側) / 画面外あり(上側に5行分、下側に1行分)
    u16 nBaseY =      ((currentGames.nCurTetPos.y - VERTOUTSIDE) * 8);
//    u16 nBaseY =      ((currentGames.nCurTetPos.y - 2) * 8);

    u16 nPosX = nBaseX;
    u16 nPosY = nBaseY;         //! テトリミノは上側の画面外から落ちてくるため、Y座標は-32からスタートする

    u16 nColor = oamRngTet.start + (4 * TET_COLOR_S);
    SetOAM_Disable( nColor, SPT_VISIBLE );
    SetOAM_Move(    nColor, nBaseX, nBaseY );

    int nX, nY, nBit, nSpt;
    u16 uBaseTet = uTetrimino[ TET_BASE_S ];

    //! テトリミノの形(X:4/Y:4)で書く
    nSpt = 0;
    nPosY = nBaseY;

    //! テトリミノの底辺のY座標を管理する配列をリセットする
    int n = 0;
    for( n = 0; n < 4; n++ ) {
        currentGames.nBtm[ n ] = -1;
    }

    for( nY = 0; nY < TET_SQUARE_SIZE_Y; nY++) {
        //! Y行: nY: 0-3
        //! 1行ずつ、4ビットずつ見ていく
        //! 4x4で4枚しかスプライトが形も決まっている、テンプレを作成作るべき

        nPosX = nBaseX;    //! 行の開始位置にX座標をリセット
        for( nX = 0; nX < TET_SQUARE_SIZE_X; nX++) {
            nBit = (uBaseTet >> ((15 - nY * TET_SQUARE_SIZE_X) - nX)) & 0x1;
            if( nBit != 0 ){
                SetOAM_Disable( nColor + nSpt, SPT_VISIBLE );
                SetOAM_Move(    nColor + nSpt, nPosX, nPosY );

                if( currentGames.nLeftX == -1 || nX < currentGames.nLeftX ){
                    currentGames.nLeftX = nX;
                }
                
                // ブロックが存在する最大のnXを記録
                if( currentGames.nRightX == -1 || nX > currentGames.nRightX ){
                    currentGames.nRightX = nX;
                }

                //! 基準(X,Y)になる位置から右に4マスを順に捜査する
                //! Y軸も下に向かって更新される
                currentGames.nBtm[ nX ] = nY;
                
                nSpt++;
                if( nSpt == TET_SRT_MAX ) {
                    break;
                }
            }
            nPosX += 8;    //! 次のスプライトのX座標は、8ドット右になる
        }

        //! nSptが4になったら次の行に行く
        if( nSpt == TET_SRT_MAX ) {
            break;
        }
        nPosY += 8;    //! 次の行のY座標は、8ドット下になる
    }
}



/*!
 *  @fn
 *  @brief  テトリミノを描画する関数 - ゲームの一時停止
 *
 */
void MainGameScene::DrawPause( void )
{
    TBL lpTbl = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP00),
        .src = (u16*)font_08Map,
        .pal = 0,
        .dstX = 11,
        .dstY = 0
    };
    if( currentGames.nPause == 0 ){
        //! 一時停止中は、BG1(テトリミノ)を隠す
        REG_DISPCNT &= ~(BG1_ENABLE | OBJ_ENABLE);
        SetTileASCII( &lpTbl, "Pause" );
        currentGames.nPause = 1;
    }
    else{
        REG_DISPCNT |= (BG1_ENABLE | OBJ_ENABLE);
        SetTileASCII( &lpTbl, "     " );
        currentGames.nPause = 0;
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
    int nSptTetLen = 0;
    nSptCountLen = ArrgtSptCount( 0 );              //!  - カウントダウンのスプライト割当(表示はしない)
    nSptTetLen   = ArrgtSptTet( nSptCountLen );       //!  - テトリミノのスプライト割当(表示はしない)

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



    //! テトリミノの形登録
//    DrawTetriminosShaping();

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



=======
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
    dmaCopy( tabletopPal, &BG_PALETTE[ 32 ], tabletopPalLen );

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

    //! BG1(配置されたテトリミノ)
    {
        REG_BG1CNT  = BG_16_COLOR | 
                      BG_SIZE_0 | 
                      BG_TILE_BASE(1) | 
                      BG_MAP_BASE(MAP01) | 
                      BG_PRIORITY(1);

        // タイル
        dmaCopy( tetriminosTiles, CHAR_BASE_BLOCK(1), tetriminosTilesLen );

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
    //! テトリミノのスプライトを登録する
    int nPalIndex = 1;
    int nChr = (20 + 1);      //! キャラクターデザイン(No.: 0 から 1023)
//    int nOAM = 12;
    int nOAM = nOAMBase;
    OAMRNG oamRngTet;
    oamRngTet.start = nOAMBase;

    //! デバッグ用
    TBL lpTblDebug = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP00),
        .src = (u16*)font_08Map,
        .pal = 0,
        .dstX = 0,
        .dstY = 19
    };
//    SetTilePrintf( &lpTblDebug, nOAM, 5 );
//    SetTilePrintf( &lpTblDebug, nChr, 5 );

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
    op_table[ 0 ] = &MainGameScene::PreGameCountdown;     //! ゲーム前のカウントダウン
    op_table[ 1 ] = &MainGameScene::GameProcessing;
    op_table[ 2 ] = &MainGameScene::GameOver;

    nOp_current = 0;    //! 最初はゲーム前のカウントダウンからスタートする
    nOp_Prog_fps = 0;
    nOp_Prog_Count = 0;   //! ゲーム前のカウントダウンの状態進行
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
int MainGameScene::PreGameCountdown( void )
{
    //! ASCII文字の描画
    TBL TblASCII = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP00),
        .src = (u16*)font_08Map,
        .dstX = 10,
        .dstY = 19
    };
//    SetTileASCII( &TblASCII, "PreGameCountdown" );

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



/*!
 *  @fn
 *  @brief  状態テーブル - ゲーム中の処理
 *  @param  
 *
 */
int MainGameScene::GameProcessing( void )
{
    //! ASCII文字の描画
    TBL TblASCII = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP00),
        .src = (u16*)font_08Map,
        .dstX = 0,
        .dstY = 16
    };
    SetTileASCII( &TblASCII, "Processing" );

    //! ゲーム動いている時だけ UpdateFall() を呼び出す
    if( currentGames.nPause == 0 ){
        //! 自然落下
        UpdateFall();        
    }

    //! 画面にゲーム中のテトリミノを描画する・状態の変化処理を行う関数
    DrawTetriminos();
    DrawTetriminosShaping();

    //! 操作関係の処理
    KeyMainGame();
    return 0;
}



/*!
 *  @fn
 *  @brief  状態テーブル - テトリミノの自然落下
 *  @param  
 *
 */
void MainGameScene::UpdateFall( void )
{
    //! 落下可能 -  落下タイプ(NES or Guidelines)
//    UpdateFall_NES();
    UpdateFall_Guidelines();

    //! 落下(基準点から右に4マスを調べる)
    int nX = 0;
    int nBest = -1;
    for( nX = 0; nX < 4; nX++ ){
        if( currentGames.nBtm[ nX ] == -1 ) {
            //! 0から3まで空白
            continue;
        }
        else {
            //! 0から3までのうち、最も下にあるマスを見つける
            if( currentGames.nBtm[ nX ] > nBest ){
                nBest = currentGames.nBtm[ nX ];
            }

        }
    }

	//! ここでする処理
	//!  - 現在落としているテトと既に配置されているテトの衝突判定
	//!  - テトが揃った行の消去処理・Nodeの変更
	{
		//! Node を底辺側から見る
		Node* tail = currentGames.GetTail( currentGames.nodes );
//		currentGames.nodes[];
		TBL TblASCII = {
			.dst = (u16*)SCREEN_BASE_BLOCK(MAP00),
			.src = (u16*)font_08Map,
			.dstX = 28,
			.dstY = 19
		};
		SetTilePrintf( &TblASCII, tail->nRowIndex, 2 );

		//! 底辺から順に、テトが揃っている行を探す
		//! tail の初期値は、底辺(画面外)の行を指す Node であるため、初めから prev +1 の行を見ていく
		s16 nBitX = 0;
		tail = tail->prev;
		while( tail->prev != NULL ) {
			//! currentGames.nCurTetPos.x は、相対値(今操作しているミノの左上)
			//! これに対して currentGames.uTetSpace が絶対値なる

			//! uTetSpace は、nodes.uTet に置き換える必要がある
			for( nBitX = 0; nBitX < 4; nBitX++ ){
				currentGames.nCurTetPos.x + currentGames.nBtm[ nBitX ];
				//! uTet の 
				//!  - Bit:15から11 と Bit:0 は壁(1固定)
				//!  - Bit:10から1 は盤面(0 or 1)
//				tail->uTet
//				nBitValue = (nBits >> (11 - currentGames.nCurTetPos.x)) & 0x1;
			}

			//! currentGames.nCurTetPos.y
			if( tail->nRowIndex == currentGames.nBtm[ 0 ] ){
				//! 揃っている行を見つけた
				SetTilePrintf( &TblASCII, tail->nRowIndex, 2 );
			}

			//! 次の行を見る
			tail = tail->prev;
		}
	}

	//! 下に既にブロックがある場合
//	currentGames.nCurTetPos.x;
//    currentGames.nCurTetPos.y;
    s16 nFallLimit = (LOWEST - 1) - nBest;
    if( nBest == -1 ){
        //! X:0 から X:3 まで全て空白
    }
    else {
        //! uBest が 0から3の時
//        if( (nBest >= 0) && (nBest <= 3) ){
//        nFallLimit = (LOWEST - 1) - nBest;
        if( currentGames.nCurTetPos.y >= nFallLimit ){
            currentGames.nCurTetPos.y = nFallLimit;
            //! 底辺に達した
            currentGames.fallAccum.Clear();
        }
    }

}


/*!
 *  @fn
 *  @brief  NESスタイルの自然落下処理
 *  @note   NESスタイルの自然落下処理は、重力(１フレームあたりの落下量)を整数で管理し、
 *          落下量が1以上になったときにテトリミノを落下させる方法で実装する
 *          これにより、重力が整数の値のときは、落下量が正確に管理される一方で、
 *          重力が小数点以下の値のときは、落下量が1になるまでのフレーム数を管理することになる
 *
 */
void MainGameScene::UpdateFall_NES( void )
{
    //! 現在の重力(１フレームあたりの落下量)を更新する
    currentGames.uFallCount--;
    if( currentGames.uFallCount <= 0 ){
        //! 落下速度が0のとき、一段落下させる
        currentGames.nCurTetPos.y++;

        //! 次のフレームのために、落下カウンタをリセットする
        currentGames.uFallCount = uGravitrTable[ currentGames.nLv ];
    }
}


/*!
 *  @fn
 *  @brief  ガイドラインスタイルの自然落下処理
 *  @note   ガイドラインスタイルの自然落下処理は、重力(１フレームあたりの落下量)を
 *          小数点以下も含めて管理し、落下量が1以上になったときにテトリミノを落下させる方法で実装する
 *          これにより、重力が小数点以下の値のときも、正確に落下量を管理することができる
 *
 */
void MainGameScene::UpdateFall_Guidelines( void )
{
    //! 毎フレーム、落下量を加算
    currentGames.fallAccum += currentGames.gravity;

    //! 何マス落ちる？
    s16 move = currentGames.fallAccum.GetInteger();

    //! 実際に落下
    currentGames.nCurTetPos.y += move;

    //! 使った整数部分を消す
    currentGames.fallAccum.ClearInteger();

}



int MainGameScene::CanMoveDown( void )
{
    int n = 0;
    int x = 0;
    int y = 0;
    int newY = 0;
/*
    for ( n = 0; n < 4; n++) {
        x = block[ n ].x;
        y = block[ n ].y;
        newY = y + 1;

        // ① 画面外チェック
        if (newY >= FIELD_HEIGHT) {
            return 0;
        }

        // ② フィールド衝突チェック
        if (field[newY][x] != EMPTY) {
            return 0;
        }
    }
*/
    return 0; //1;
}



/*!
 *  @fn
 *  @brief  左・右キーの操作
 *  @param  uIsRight ... ゼロ以外(true) / ゼロ(false)
 *
 */
void MainGameScene::KeyHoraizon( u16 uIsRight )
{
    //! DAS(Delay Auto Shift) ... 押しっぱなしの溜め
    //! ARR(Auto Repeat Rate) ... DAS後の移動速度
    u16 uKeys = (uIsRight) ? KEY_RIGHT : KEY_LEFT;
    s16 nDir  = (uIsRight) ? 1 : -1;

    //! 移動処理を共通の変数で管理
    u16 uShouldMove = 0;

    if( uKeyDowns & uKeys ){
        //! 1. 押した瞬間に移動
        uShouldMove = 1;
        currentGames.nDASTimer = 0;
        currentGames.nARRTimer = 0; // ARRもリセットしておくと挙動が安定します
    }
    else if( uKeyHelds & uKeys ){
        //! 2. 長押しによる連続移動
        currentGames.nDASTimer++;
        if( currentGames.nDASTimer > DAS ){
            currentGames.nARRTimer++;
            if( currentGames.nARRTimer >= ARR ){
                uShouldMove = 1;
                currentGames.nARRTimer = 0;
            }
        }
    }

    //! 移動フラグが立っていたら座標を更新
    if( uShouldMove != 0 ){
        s16 nextX = currentGames.nCurTetPos.x + nDir;
        if( (nextX >= currentGames.nLeftX) && (nextX <= (9 - currentGames.nRightX)) ){
            currentGames.nCurTetPos.x = nextX;
        }
    }

}


/*!
 *  @fn
 *  @brief  状態テーブル - ゲーム中の操作関係の処理
 *
 */
void MainGameScene::KeyMainGame( void )
{
#if 1
    char strKey[ 14 ] = { NULL };
    strKey[ 0 ] = (uKeyHelds & KEY_L)      ? 'L' : ' ';
    strKey[ 1 ] = (uKeyHelds & KEY_LEFT)   ? '+' : ' ';
    strKey[ 2 ] = (uKeyHelds & KEY_DOWN)   ? '+' : ' ';
    strKey[ 3 ] = (uKeyHelds & KEY_UP)     ? '+' : ' ';
    strKey[ 4 ] = (uKeyHelds & KEY_RIGHT)  ? '+' : ' ';
    strKey[ 5 ] = (uKeyHelds & KEY_SELECT) ? 'S' : ' ';
    strKey[ 6 ] = (uKeyHelds & KEY_START)  ? 'T' : ' ';
    strKey[ 7 ] = (uKeyHelds & KEY_B)      ? 'B' : ' ';
    strKey[ 8 ] = (uKeyHelds & KEY_A)      ? 'A' : ' ';
    strKey[ 9 ] = (uKeyHelds & KEY_R)      ? 'R' : ' ';
    TBL TblDbg = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP00),
        .src = (u16*)font_08Map,
        .dstX = 0,
        .dstY = 17
    };
    SetTileASCII( &TblDbg, strKey );
#endif //! DEBUG

    //! 現在持っているテトリミノ
    u16 uCurTet = currentGames.nCurrentTet;
    TBL lpTbl = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP00),
        .src = (u16*)font_08Map,
        .pal = 0,
        .dstX = 20,
        .dstY = 19
    };

    //! ゲーム中・一時停止の切り替え
    if( uKeyDowns & (KEY_SELECT | KEY_START) ){
        DrawPause();
    }

    if( currentGames.nPause == 0 ){
        //! 
/*
        if( uKeyDowns & (KEY_L | KEY_R) ){
            // ホールド機能
            if( nHold == 0 ){
            }
        }
*/
        if( uKeyDowns & KEY_A ){
            //! 時計周り
        }
        if( uKeyDowns & KEY_B ){
            //! 逆周り
        }

        //! KEY_RIGHT ... +1
        //! KEY_LEFT  ... -1
        KeyHoraizon( 1/*KEY_RIGHT*/ );      //! 右に移動
        KeyHoraizon( 0/*KEY_LEFT*/ );       //! 左に移動

        if( uKeyDowns & KEY_DOWN ){
            // 速く落とす
        }
        if( uKeyDowns & KEY_UP ){
            // 一瞬で落とす
        }

    }

}



/*!
 *  @fn
 *  @brief  状態テーブルの定義 - ゲームオーバー
 *  @param  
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

    //! 左側
    //! ホールド(落下中のミノを1つだけストックし、後で使える機能)
    lpTblASCII.dstX = 1;
    lpTblASCII.dstY = 1;
    SetTileASCII( &lpTblASCII, "Hold:" );
//    currentGames.nHold

    //! レベル(ミノの落下速度 = 1から20まで)
    lpTblASCII.dstX = 1;
    lpTblASCII.dstY = 4;
    SetTileASCII( &lpTblASCII, "Level:" );
    lpTblASCII.dstX = 7;
    lpTblASCII.dstY = 5;
    SetTilePrintf( &lpTblASCII, currentGames.nLv + 1, 2 );

    //! ライン(消したライン数)
    lpTblASCII.dstX = 1;
    lpTblASCII.dstY = 7;
    SetTileASCII( &lpTblASCII, "Lines:" );
    lpTblASCII.dstX = 1;
    lpTblASCII.dstY = 8;
    SetTilePrintf( &lpTblASCII, currentGames.nLines, 8 );

    //! スコア
    //! 0から8桁(1000万点)まで表示できるようにする予定
    //! SCORE_MAX = 99999999(0x05F5E0FF) カンスト(カウンターストップ)させる予定 
    lpTblASCII.dstX = 1;
    lpTblASCII.dstY = 10;
    SetTileASCII( &lpTblASCII, "Score:" );
    lpTblASCII.dstX = 1;
    lpTblASCII.dstY = 11;
    SetTilePrintf( &lpTblASCII, currentGames.nScore, 8 );

    //! 右側
    //! ネクスト
    lpTblASCII.dstX = 21;
    lpTblASCII.dstY = 1;
    SetTileASCII( &lpTblASCII, "Next:" );

//    currentGames.nNext[ 0 ]

}


/*!
 *  @fn
 *  @brief  画面にゲーム中のテトリミノを描画する・状態の変化処理を行う関数
 *
 */
void MainGameScene::DrawTetriminos( void )
{
    //! テトリミノを配置できる範囲と上下左右に壁を追加(X:0-9(+2), Y:0-19(+6))

    //! [変数のルール]
    //!  - 0: 空き, 1: 塗りつぶし(壁も含む)
    //!  - テトリミノの配置可能範囲は、X:1-10, Y:5-24
    //!  - 変数は下位側を使う
    //!  - 上側の画面外からテトリミノが落ちてくるため、Y:0は空きにする
    //!    画面に表示される範囲は、Y:5-24である
    //!  - テトリミノが揃ったラインを消すときは、上の行を下に落とす
    //!    そのため、6行目から25行目までは動的に位置が変わる
    //!  - currentGames.uTetSpace[ 25 ] は移動しない
    //!  - currentGames.uTetSpace は、
	//!	   左端がBit15になる(Bit11以下は壁)
	//!    右端がBit0になる
    //!  例)
    //!      ＊■□□□□□□□□□＊  →  0b1111 1000 0000 0001
    //!      ＊■■■□□□□□□□＊  →  0b1111 1110 0000 0001
    //!

    //! Test
	currentGames.nodes[  0 ].uTet = 0b1111100000000001;
	currentGames.nodes[  1 ].uTet = 0b1111100000000001;
	currentGames.nodes[  2 ].uTet = 0b1111100000000001;
	currentGames.nodes[  3 ].uTet = 0b1111100000000001;
	currentGames.nodes[  4 ].uTet = 0b1111100000000001;
	currentGames.nodes[  5 ].uTet = 0b1111100000000001;
	currentGames.nodes[  6 ].uTet = 0b1111100000000001;
	currentGames.nodes[  7 ].uTet = 0b1111100000000001;
	currentGames.nodes[  8 ].uTet = 0b1111100000000001;
	currentGames.nodes[  9 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 10 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 11 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 12 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 13 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 14 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 15 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 16 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 17 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 18 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 19 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 20 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 21 ].uTet = 0b1111100000000001;
	currentGames.nodes[ 22 ].uTet = 0b1111100000000101;
	currentGames.nodes[ 23 ].uTet = 0b1111111111111111;
	currentGames.nodes[ 24 ].uTet = 0b1111111100000001;

    //! テトリミノの配置可能範囲を、uTetSpace[ 6 ] から uTetSpace[ 25 ] とする
	TBL lpTblTet = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP01),
        .src = (u16*)tetriminosMap,
        .pal = 2
    };
    lpTblTet.dstX = 10;
    lpTblTet.dstY = 0;

//! 左橋(1+10+1) ... 11
//	nBitValue = (nBits >> (11 - nX)) & 0x1;

    u16 nX, nY, n;
	Node nodes = *currentGames.list.head;
	for( n = 0; n < VERTOUTSIDE; n++){
		if( nodes.next == NULL ){
			//! 終端(次のノードが無い)
			break;
		}
		nodes = *nodes.next;
	}
    for( nY = 0; nY < 20; nY++ ){
        for( nX = 0; nX < 10; nX++ ){
//            if( (currentGames.uTetSpace[ nY + 5 ] >> (10 - nX)) & 0x1 ){
            if( (nodes.uTet >> (10 - nX)) & 0x1 ){
                SetOneTile( &lpTblTet, nX, nY, 2 );    //! 塗りつぶしのタイルを配置する
            }
            else {
                SetOneTile( &lpTblTet, nX, nY, 0 );    //! 空きのタイルを配置する
            }
        }
		nodes = *nodes.next;
    }


    //! デバッグ用
    {
        TBL lpTblDebug = {
            .dst = (u16*)SCREEN_BASE_BLOCK(MAP00),
            .src = (u16*)font_08Map,
            .pal = 0,
            .dstX = 20,
            .dstY = 0
        };
        int n = 0;
        for( n = 0; n < 20; n++) {
            SetTilePrintf( &lpTblDebug, currentGames.nTetIndex[ currentGames.nDispRange + n ], 3 );
            lpTblDebug.dstY = (n + 1);
        }
    }

}


/*!
 *  @fn
 *  @brief  テトリミノを描画する関数 - 動いているテトリミノはスプライトで書く
 *
 */
void MainGameScene::DrawTetriminosShaping( void )
{
    OAMRNG oamRngTet;
    oamRngTet.start = 12;   //! テトリミノのスプライトの開始番号

    //! 各テトリミノの番号
    //! oamRngTet.start == 12
    //! Grey(ホールド後) +0-3
    //! I ... +4-7
    //! O ... +8-11
    //! S ... +12-15
    //! Z ... +16-19
    //! J ... +20-23
    //! L ... +24-27
    //! T ... +28-31

    //! nBaseX, nBaseY はスプライト値なので、nCurTetPos(座標(X:0から9))は、拡大(8倍)する
    //! テトリミノの基準X座標(左側X:0 →  9:右側X)
    u16 nBaseX = 80 + ( currentGames.nCurTetPos.x                * 8);
    //! テトリミノの基準Y座標(上側Y:0 ↓ 19:下側) / 画面外あり(上側に5行分、下側に1行分)
    u16 nBaseY =      ((currentGames.nCurTetPos.y - VERTOUTSIDE) * 8);
//    u16 nBaseY =      ((currentGames.nCurTetPos.y - 2) * 8);

    u16 nPosX = nBaseX;
    u16 nPosY = nBaseY;         //! テトリミノは上側の画面外から落ちてくるため、Y座標は-32からスタートする

    u16 nColor = oamRngTet.start + (4 * TET_COLOR_S);
    SetOAM_Disable( nColor, SPT_VISIBLE );
    SetOAM_Move(    nColor, nBaseX, nBaseY );

    int nX, nY, nBit, nSpt;
    u16 uBaseTet = uTetrimino[ TET_BASE_S ];

    //! テトリミノの形(X:4/Y:4)で書く
    nSpt = 0;
    nPosY = nBaseY;

    //! テトリミノの底辺のY座標を管理する配列をリセットする
    int n = 0;
    for( n = 0; n < 4; n++ ) {
        currentGames.nBtm[ n ] = -1;
    }

    for( nY = 0; nY < TET_SQUARE_SIZE_Y; nY++) {
        //! Y行: nY: 0-3
        //! 1行ずつ、4ビットずつ見ていく
        //! 4x4で4枚しかスプライトが形も決まっている、テンプレを作成作るべき

        nPosX = nBaseX;    //! 行の開始位置にX座標をリセット
        for( nX = 0; nX < TET_SQUARE_SIZE_X; nX++) {
            nBit = (uBaseTet >> ((15 - nY * TET_SQUARE_SIZE_X) - nX)) & 0x1;
            if( nBit != 0 ){
                SetOAM_Disable( nColor + nSpt, SPT_VISIBLE );
                SetOAM_Move(    nColor + nSpt, nPosX, nPosY );

                if( currentGames.nLeftX == -1 || nX < currentGames.nLeftX ){
                    currentGames.nLeftX = nX;
                }
                
                // ブロックが存在する最大のnXを記録
                if( currentGames.nRightX == -1 || nX > currentGames.nRightX ){
                    currentGames.nRightX = nX;
                }

                //! 基準(X,Y)になる位置から右に4マスを順に捜査する
                //! Y軸も下に向かって更新される
                currentGames.nBtm[ nX ] = nY;
                
                nSpt++;
                if( nSpt == TET_SRT_MAX ) {
                    break;
                }
            }
            nPosX += 8;    //! 次のスプライトのX座標は、8ドット右になる
        }

        //! nSptが4になったら次の行に行く
        if( nSpt == TET_SRT_MAX ) {
            break;
        }
        nPosY += 8;    //! 次の行のY座標は、8ドット下になる
    }
}



/*!
 *  @fn
 *  @brief  テトリミノを描画する関数 - ゲームの一時停止
 *
 */
void MainGameScene::DrawPause( void )
{
    TBL lpTbl = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP00),
        .src = (u16*)font_08Map,
        .pal = 0,
        .dstX = 11,
        .dstY = 0
    };
    if( currentGames.nPause == 0 ){
        //! 一時停止中は、BG1(テトリミノ)を隠す
        REG_DISPCNT &= ~(BG1_ENABLE | OBJ_ENABLE);
        SetTileASCII( &lpTbl, "Pause" );
        currentGames.nPause = 1;
    }
    else{
        REG_DISPCNT |= (BG1_ENABLE | OBJ_ENABLE);
        SetTileASCII( &lpTbl, "     " );
        currentGames.nPause = 0;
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
    int nSptTetLen = 0;
    nSptCountLen = ArrgtSptCount( 0 );              //!  - カウントダウンのスプライト割当(表示はしない)
    nSptTetLen   = ArrgtSptTet( nSptCountLen );       //!  - テトリミノのスプライト割当(表示はしない)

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



    //! テトリミノの形登録
//    DrawTetriminosShaping();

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



>>>>>>> 7a597f67b01faba60b5b546452ab24bfdb597044
