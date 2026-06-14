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
int MainGameScene::GamePreCountdown( void )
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
		UpdateTetriminoShape();		//! 最初のミノが生成された状態にする
        SetSptCount( 0, 104, 64 );  //! カウントダウンのスプライトを非表示にする
        nOp_current = 1;            //! ゲーム中の処理に移る(GameProcessing)
        return 1;
    }

    //! 3. カウントダウンを最後まで見て、ゲーム中の処理に移る
    if( isFinished != 0 ){
        currentGames.Reset();       //! ゲームの状態をリセットする
		UpdateTetriminoShape();		//! 最初のミノが生成された状態にする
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
	return currentGames.GameProc();
}



/*!
 *  @fn
 *  @brief  状態テーブル - ゲーム中の処理
 *  @param
 *
 */
int MainGameScene::CurrentGames::GameProc(void)
{
	//! 操作関係の処理
	KeyMainGame();

	//! ゲーム動いている時だけ UpdateFall() を呼び出す
	if(nPause == 0){
		//! 自然落下
		UpdateFall();
	}

	//! 画面にゲーム中のテトリミノを描画する・状態の変化処理を行う関数
	DrawTet();
//	DrawTetSpt();

	return 0;
}


/*!
 *  @fn
 *  @brief  状態テーブル - テトリミノの自然落下
 *  @param  
 *
 */
void MainGameScene::CurrentGames::UpdateFall(void)
{
	//! 落下可能 -  落下タイプ(NES or Guidelines)
	UpdateFall_NES();
//	UpdateFall_Guidelines();

	//! 現在動かしているミノの状態更新
	UpdateTet();
//	UpdateTetSpt();

	//! 現在落としているテトと既に配置されているテトの衝突判定
	CheckFall();
}


/*!
 *  @fn
 *  @brief  状態テーブル - ミノの衝突判定
 *  @param
 *	@return	
 *
 */
int MainGameScene::CurrentGames::CheckFall(void)
{
	//! nCurTetPos.x は、相対値(今操作しているミノの左上)
	//! これに対して currentGames.uTetSpace が絶対値なる
	//! SptTet.nBtm は 各列の最低位置
	//! 例)
	//!              □□□□
	//!              □■■□
	//!              ■■□□
	//!              □□□□
	//! SptTet.nBtm : 2,2,1,-1

	s16 nAbsX = -1;
	s16 nBitX = 0;
	s16 nBitY = 0;
	s16 nCheckY = 0;

	s16 nX = nCurTetPos.x;
	s16 nY = nCurTetPos.y;
	u16 nBitValue = 0;

	for(nBitX = 0; nBitX < 4; nBitX++){
		//! その列にブロックがない場合はチェック不要
		if(sptTet.nBtm[nBitX] == -1) {
			continue;
		}

		//! 1. 操作中ミノの各列の「底」にあたる絶対座標を計算
		nAbsX = nX + nBitX;

		//! 2. 1マス下を調べる
		nCheckY = nY + sptTet.nBtm[nBitX] + 0;

		//! 3. 各行の左側・右側の外側のチェック

		//! 盤面の範囲外（画面外の上など）ならチェックをスキップ
		if(nCheckY < 0 || nCheckY >= 25) {
			continue;
		}

		//! 2. 1マス下の盤面(uTetSpace)のビットを取り出す
		// Bit10がX=0なので、(10 - nAbsX) 分だけ右シフトする
		nBitValue = (uTetSpace[nCheckY] >> (10 - nAbsX)) & 0x1;
//		SetTileASCII( &lpTblDebug, "0" );

		//! 3. もし1マス下に既にブロック(または底辺 = Y:25)があれば衝突
		if(nBitValue == 1){
			//! 一つでも衝突があれば、全体として衝突とみなす
//			SetTileASCII( &lpTblDebug, "1" );
			break;
		}
	}

	//! 4. 衝突しているかどうかの判定
	if(nBitValue == 1){

		//! ミノの移動猶予判定
		if(CanMoveDown() == 0) {
			//! 移動猶予がない場合は、テトを盤面に固定する処理を行う

			//! 盤面側(BG1)にテトを書き込む
			UpdateLineFilled();

			//! 次のテトに変更
			UpdateNext();
		}
		else {
			//! 移動猶予がある場合は、テトを動かす事ができる
		}
	}
	return 0;
}


/*!
 *  @fn
 *  @brief	(BG2)１行すべて揃った場所の削除
 *  @note   
 *
 */
void MainGameScene::CurrentGames::UpdateLineFilled(void)
{
	u16 uMask = 0b0000011111111110;	//! 0x07FE
	u16 uNewData = 0x0;				//! 書き込むデータ(消去時はすべて0)
	u16 uTargetBits = 0;			//! 盤面の10ビットだけを抽出した値

	s16 nLine = 0;
	for(nLine = 24; nLine >= 0; nLine--){
		//! 1. 元のデータを壊さずに、盤面の10ビットだけを抽出する
		uTargetBits = uTetSpace[nLine] & uMask;

		//! 2. 10ビットすべてにブロックがある（＝マスク値と同じ）か判定
		if(uTargetBits == uMask){
			//! 一行全て埋まっている
			//! その行の10ビットだけを uNewData (0x0) に書き換える
			uTetSpace[nLine] = (uTetSpace[nLine] & ~uMask) | ((uNewData << 1) & uMask);

			// TODO: ここにスコア加算や、上の行を下に落とす処理を入れる
		}
	}
}


/*!
 *  @fn
 *  @brief	次のテトに変更
 *  @note   
 *
 */
void MainGameScene::CurrentGames::UpdateNext(void /*s16 nAbsX, s16 nCheckY*/)
{
	//! 次のテトに変更
	nCurTetOps = tetpat[ rand() % 6 ];	//! ランダム値(0 から 6)
	nCurTetPos.x = CNTPOS_X;
	nCurTetPos.y = VERTOUTSIDE;
	//	sptTet.nBtm[]
	//	sptTet.nLeftX
	//	sptTet.nRightX
	UpdateTet();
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
void MainGameScene::CurrentGames::UpdateFall_NES( void )
{
    //! 現在の重力(１フレームあたりの落下量)を更新する
    uFallCount--;
    if( uFallCount <= 0 ){
        //! 落下速度が0のとき、一段落下させる
        nCurTetPos.y++;

        //! 次のフレームのために、落下カウンタをリセットする
        uFallCount = uGravitrTable[ nLv ];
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
void MainGameScene::CurrentGames::UpdateFall_Guidelines( void )
{
    //! 毎フレーム、落下量を加算
    fallAccum += gravity;

    //! 何マス落ちる？
    s16 move = fallAccum.GetInteger();

    //! 実際に落下
    nCurTetPos.y += move;

    //! 使った整数部分を消す
    fallAccum.ClearInteger();

}


void MainGameScene::UpdateTetriminoShape( void )
{
/*
	//! 配列のリセット
	int n = 0;
	for( n = 0; n < 4; n++ ) {
		sptTet.nBtm[ n ] = -1;
	}
	currentGames.nLeftX = -1;
	currentGames.nRightX = -1;

	u16 nOps = currentGames.nCurTetOps;
	u16 uBaseTet = uTetrimino[ tetpat[ nOps ].uBase ];
	int nSpt = 0;
	int nY = 0;
	int nX = 0;
	int nBit = 0;
	for( nY = 0; nY < TET_SQUARE_SIZE_Y; nY++) {
		for( nX = 0; nX < TET_SQUARE_SIZE_X; nX++) {
			nBit = (uBaseTet >> ((15 - nY * TET_SQUARE_SIZE_X) - nX)) & 0x1;
			if( nBit != 0 ){
				if( currentGames.nLeftX == -1 || nX < currentGames.nLeftX ){
					currentGames.nLeftX = nX;
				}
				if( currentGames.nRightX == -1 || nX > currentGames.nRightX ){
					currentGames.nRightX = nX;
				}
				currentGames.nBtm[ nX ] = nY; // 底辺位置を記録
				
				nSpt++;
				if( nSpt == TET_SRT_MAX ) {
					break;
				}
			}
		}
		if( nSpt == TET_SRT_MAX ) {
			break;
		}
	}
*/
}


/*!
 *  @fn
 *  @brief  ミノの形状を更新する
 *	@note	現在の形状はここの関数で作成して
 *			nBtm、nLeftX、nRightX、nBest にコピーする
 *
 */
int MainGameScene::CurrentGames::UpdateTet(void)
{
	int nRes = -1;
	//! 現在動かしているミノの形状を更新する(回転も含む)
	//! 初期値は、SptTet.nBtm[] すべて -1
	int n = 0;
	for( n = 0; n < 4; n++) {
		sptTet.nBtm[n] = -1;
	}
	sptTet.nLeftX  = -1;
	sptTet.nRightX = -1;
	sptTet.nBest   = -1;

	//lpTetPtn->uBase = uBaseTet = uTetrimino[]
	u16 nBaseX = 80 + (nCurTetPos.x                * 8);
	u16 nBaseY =      ((nCurTetPos.y - VERTOUTSIDE) * 8);
	int nX = 0;
	int nY = 0;
	u16 uPosX = nBaseX;
	u16 uPosY = nBaseY;		//! テトリミノは上側の画面外から落ちてくるため、Y座標は-32からスタートする
	int nBit = 0;
	int nSpt = 0;
	u16 uBaseTet = nCurTetOps.uBase;
	
	u16 uTet = uTetrimino[uBaseTet];
	int nValue = 0;

	//! nBtm  ... X:0 から X:3 までの深い位置
	//! nBest ... 最も深い位置を見つける
	for(nY = 0; nY < 4; nY++){
		for(nX = 0; nX < 4; nX++){
			//! 1. X:0からX:3 までの各深さを上から順に調べる
			nValue = -1;
			nBit = (uTet >> ((15 - nY * TET_SQUARE_SIZE_X) - nX) & 0x1);
			if( (uTet >> ((15 - nY * TET_SQUARE_SIZE_X) - nX) & 0x1) != 0 ) {
				//! 壁
				nValue = 1;
			}

			//! 2. 一番深い値を更新
			if(nValue == -1) {
				//! 0から3まで空白
				continue;
			}
			else {
				//! 0から3までのうち、最も下にあるマスを見つける
				sptTet.nBtm[nX] = nY;
				if(sptTet.nBtm[nX] > sptTet.nBest){
					sptTet.nBest = sptTet.nBtm[nX];
				}
			}
		}
	}

	//! 左値・右値
	for( nX = 0; nX < 4; nX++){
		if( sptTet.nBtm[nX] != -1 ){
			//! 列のドコかが "1" になっている
			sptTet.nLeftX = nX;
			break;
		}
	}
	for( nX = 3; nX >= 0; nX--){
		if(sptTet.nBtm[nX] != -1 ){
			//! 列のドコかが "1" になっている
			sptTet.nRightX = nX;
			break;
		}
	}
	return 0; // nRes;
}


/*!
 *  @fn
 *  @brief  (Spt)現在動いているミノの設定・場所
 *
 */
void MainGameScene::CurrentGames::UpdateTetSpt(void)
{
	//! スプライトの位置
	u16 nBaseX = 80 + (nCurTetPos.x * 8);
	u16 nBaseY = ((nCurTetPos.y - VERTOUTSIDE) * 8);

	int nX = 0;
	int nY = 0;
	u16 uPosX = nBaseX;
	u16 uPosY = nBaseY;		//! テトリミノは上側の画面外から落ちてくるため、Y座標は-32からスタートする
	int nBit = 0;
	int nSpt = 0;

	//! ミノの形を uTetrimino[nCurTetOps.uBase] から形成する
	for(nY = 0; nY < TET_SQUARE_SIZE_Y; nY++) {
		for(nX = 0; nX < TET_SQUARE_SIZE_X; nX++) {
			//! nBit は lpTetPtn->uBase を参照している
			//!  nY=0 で 15,14,13,12 を参照
			//!  nY=1 で 11,10, 9, 8 を参照
			//!  nY=2 で  7, 6, 5, 4 を参照
			//!  nY=3 で  3, 2, 1, 0 を参照
			nBit = (uTetrimino[nCurTetOps.uBase] >> ((15 - nY * TET_SQUARE_SIZE_X) - nX)) & 0x1;
			if(nBit != 0){
				nSpt++;
				if(nSpt == TET_SRT_MAX) {
					break;
				}
			}
			uPosX += 8;
		}
		if(nSpt == TET_SRT_MAX) {
			break;
		}
		uPosY += 8;
	}
}


/*!
 *  @fn
 *  @brief  ミノの移動猶予判定
 *
 */
int MainGameScene::CurrentGames::CanMoveDown( void )
{
/*
    int n = 0;
    int x = 0;
    int y = 0;
    int newY = 0;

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
void MainGameScene::CurrentGames::KeyHoraizon(s16 uIsLR)
{
	//! DAS(Delay Auto Shift) ... 押しっぱなしの溜め
	//! ARR(Auto Repeat Rate) ... DAS後の移動速度

	u16 uKeys = uIsLR; // (uIsRight) ? KEY_RIGHT : KEY_LEFT;
	s16 nDir  = uKeys;
	u16 uShouldMove = 0;

#ifdef _WIN32
	if(nDir == KEY_RIGHT) {
		uShouldMove = GetAsyncKeyState(VK_RIGHT) < 0;
		uKeys = KEY_RIGHT;
	}
	else if(nDir == KEY_LEFT){
		uShouldMove = GetAsyncKeyState(VK_LEFT) < 0;
		uKeys = KEY_LEFT;
	}

#else
	if(uKeyDowns & uKeys){
		//! 1. 押した瞬間に移動
		uShouldMove = 1;
		nDASTimer = 0;
		nARRTimer = 0; // ARRもリセットしておくと挙動が安定します
	}
	else if(uKeyHelds & uKeys){
		//! 2. 長押しによる連続移動
		nDASTimer++;
		if(nDASTimer > DAS){
			nARRTimer++;
			if(nARRTimer >= ARR){
				uShouldMove = 1;
				nARRTimer = 0;
			}
		}
	}
#endif //! _WIN32
	if(uKeys != 0){
		//! 移動フラグが立っていたら座標を更新
		int nNextL, nNextR;
		if(uShouldMove == 1){
			if(nDir == KEY_LEFT) {
				nNextL = (nCurTetPos.x - 1) + sptTet.nLeftX;
				if(nNextL >= 0) {
					//! 実際のミノをまだ左に移動させることができる
					nCurTetPos.x--;
				}
				else {
					//! これ以上左にいくと実際のミノが壁にめり込む（移動させない）
				}
			}

			if(nDir == KEY_RIGHT) {
				nNextR = (nCurTetPos.x + 1) + sptTet.nRightX;
				if(nNextR <= 9) {
					//! 実際のミノをまだ右に移動させることができる
					nCurTetPos.x++;
				}
				else {
					//! これ以上右にいくと実際のミノが壁にめり込む（移動させない）
				}
			}
		}
	}
}


void MainGameScene::CurrentGames::KeyMainGame(void)
{
#if 0
	char strKey[14] = {0};
	strKey[0] = (uKeyHelds & KEY_L)      ? 'L' : ' ';
	strKey[1] = (uKeyHelds & KEY_LEFT)   ? '+' : ' ';
	strKey[2] = (uKeyHelds & KEY_DOWN)   ? '+' : ' ';
	strKey[3] = (uKeyHelds & KEY_UP)     ? '+' : ' ';
	strKey[4] = (uKeyHelds & KEY_RIGHT)  ? '+' : ' ';
	strKey[5] = (uKeyHelds & KEY_SELECT) ? 'S' : ' ';
	strKey[6] = (uKeyHelds & KEY_START)  ? 'T' : ' ';
	strKey[7] = (uKeyHelds & KEY_B)      ? 'B' : ' ';
	strKey[8] = (uKeyHelds & KEY_A)      ? 'A' : ' ';
	strKey[9] = (uKeyHelds & KEY_R)      ? 'R' : ' ';
	TBL TblDbg = {
		.dst = (u16*)SCREEN_BASE_BLOCK(MAP00),
		.src = (u16*)font_08Map,
		.dstX = 0,
		.dstY = 17
	};
	SetTileASCII(&TblDbg,strKey);
#endif //! DEBUG

	//! 現在持っているテトリミノ
//	u16 uCurTet = nCurTetOps;

	//! ゲーム中・一時停止の切り替え
#ifdef _WIN32
	u16 key = 0xFFFF; // 初期化

	OutputDebugString(_T("* "));
	if(GetAsyncKeyState(',') < 0) {
		//! Aボタン
		key &= ~(1 << 0);
		OutputDebugString(_T("A"));
	}
	if(GetAsyncKeyState('.') < 0) {
		//! Bボタン
		key &= ~(1 << 1);
		OutputDebugString(_T("B"));
	}

	if(GetAsyncKeyState(VK_SPACE) < 0) {
		//! SELECT
		key &= ~(1 << 2);
		OutputDebugString(_T("<Sel>"));
	}
	if(GetAsyncKeyState(VK_RETURN) < 0) {
		//! START
		key &= ~(1 << 3);
		OutputDebugString(_T("<Start>"));
	}

	if(GetAsyncKeyState(VK_RIGHT) < 0) {
		//! 右方向キー
		key &= ~(1 << 4);
		OutputDebugString(_T("→"));
	}
	if(GetAsyncKeyState(VK_LEFT) < 0) {
		//! 左方向キー
		key &= ~(1 << 5);
		OutputDebugString(_T("←"));
	}
	if(GetAsyncKeyState(VK_UP) < 0) {
		//! 上方向キー
		key &= ~(1 << 6);
		OutputDebugString(_T("↑"));
	}
	if(GetAsyncKeyState(VK_DOWN) < 0) {
		//! 下方向キー
		key &= ~(1 << 7);
		OutputDebugString(_T("↓"));
	}

	if(GetAsyncKeyState('O') < 0) {
		//! Rボタン
		key &= ~(1 << 8);
		OutputDebugString(_T("R"));
	}
	if(GetAsyncKeyState('P') < 0) {
		//! Lボタン	
		key &= ~(1 << 9);
		OutputDebugString(_T("L"));
	}
	OutputDebugString(_T("\n"));

	uKeyDowns = key;
	uKeyDowns = ~uKeyDowns;

#endif //! _WIN32
	if(uKeyDowns & (KEY_SELECT | KEY_START)){
		DrawPause();
	}

	if(nPause == 0){
		//! テトリミノの回転と移動の処理
		if(uKeyDowns & (KEY_A | KEY_B | KEY_RIGHT | KEY_LEFT)){
			UpdateTet();
		}

		//! 
/*
		if( uKeyDowns & (KEY_L | KEY_R) ){
			// ホールド機能
			if( nHold == 0 ){
			}
		}
*/
		if(uKeyDowns & KEY_A){
			//! 時計周り
		}
		if(uKeyDowns & KEY_B){
			//! 逆周り
		}
		
		if(uKeyDowns & KEY_LEFT/*32*/ ){
			//! KEY_RIGHT | KEY_LEFT  ... -1
			KeyHoraizon( KEY_LEFT);	//! 左に移動
		}
		if(uKeyDowns & (KEY_RIGHT/*16*/)){
			KeyHoraizon( KEY_RIGHT);	//! 右に移動
			//			KeyHoraizon( uKeyDowns );	//! 左・右に移動
		}

		if(uKeyDowns & KEY_DOWN){
			// 速く落とす
		}
		if(uKeyDowns & KEY_UP){
			// 一瞬で落とす
		}
	}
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
void MainGameScene::CurrentGames::DrawTet(void)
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
	uTetSpace[0] = 0b1111100000000001;

	uTetSpace[9] = 0b1111111110000001;


	uTetSpace[23] = 0b1111111111111111;
	uTetSpace[24] = 0b1111111100000001;
	uTetSpace[25] = 0xffff;	//! 底辺
	//! テトリミノの配置可能範囲を、uTetSpace[ 6 ] から uTetSpace[ 25 ] とする
#ifdef _WIN32
#else
	TBL lpTblTet = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP01),
        .src = (u16*)tetriminosMap,
        .pal = 2
    };
    lpTblTet.dstX = 10;
    lpTblTet.dstY = 0;
#endif //! _WIN32

	//! テトリミノの配置可能範囲を、uTetSpace[ 6 ] から uTetSpace[ 25 ] とする
	u16 nX,nY;
	for(nY = 0; nY < 20; nY++){
		for(nX = 0; nX < 10; nX++){
#ifdef _WIN32
			if((uTetSpace[nY + VERTOUTSIDE] >> (10 - nX)) & 0x1){
				//! 塗りつぶしのタイルを配置する

			}
			else {
				//! 空きのタイルを配置する

			}
#else
			if((uTetSpace[nY + VERTOUTSIDE] >> (10 - nX)) & 0x1){
				//! 塗りつぶしのタイルを配置する
				SetOneTile(&lpTblTet,nX,nY,2);
			}
			else {
				//! 空きのタイルを配置する
				SetOneTile(&lpTblTet,nX,nY,0);
			}
#endif //! _WIN32
		}
	}
}


/*!
 *  @fn
 *  @brief  テトリミノを描画する関数 - 動いているテトリミノはスプライトで書く
 *
 */
void MainGameScene::CurrentGames::DrawTetSpt(void)
{
#ifdef _WIN32
#else
    OAMRNG oamRngTet;
    oamRngTet.start = 12;   //! テトリミノのスプライトの開始番号
#endif //! _WIN32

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
    u16 nBaseX = 80 + ( nCurTetPos.x                * 8);
    //! テトリミノの基準Y座標(上側Y:0 ↓ 19:下側) / 画面外あり(上側に5行分、下側に1行分)
    u16 nBaseY =      ((nCurTetPos.y - VERTOUTSIDE) * 8);
//    u16 nBaseY =      ((currentGames.nCurTetPos.y - 2) * 8);

	u16 nPosX = nBaseX;
    u16 nPosY = nBaseY;         		//! テトリミノは上側の画面外から落ちてくるため、Y座標は-32からスタートする

//	u16 nOps = nCurTetOps;		//! tetpat[ nOps ] を参照する
//	u16 uBaseTet = uTetrimino[ tetpat[ nOps ].uBase ];

	//! nCurTetOps = tetpat[8] を参照
	u16 uBaseTet = nCurTetOps.uBase;
#ifdef _WIN32
#else
	u16 nColor = oamRngTet.start + (4 * tetpat[ nCurTetOps.uColor ].uColor);
#endif //! _WIN32

	//! OAMへの配置だけに専念する
    //! テトリミノの形(X:4/Y:4)で書く
	int nX = 0;
	int nY = 0;
	int nBit = 0;
	int nSpt = 0;

	for( nY = 0; nY < TET_SQUARE_SIZE_Y; nY++) {
		nPosX = nBaseX;
		for( nX = 0; nX < TET_SQUARE_SIZE_X; nX++) {
			nBit = (uBaseTet >> ((15 - nY * TET_SQUARE_SIZE_X) - nX)) & 0x1;
			if( nBit != 0 ){
#ifdef _WIN32
#else
				SetOAM_Disable( nColor + nSpt, SPT_VISIBLE );
				SetOAM_Move( nColor + nSpt, nPosX, nPosY );
#endif //! _WIN@!
				nSpt++;
				if( nSpt == TET_SRT_MAX ) {
					break;
				}
			}
			nPosX += 8;
		}
		if( nSpt == TET_SRT_MAX ) break;
		nPosY += 8;
	}
}


/*!
 *  @fn
 *  @brief  テトリミノを描画する関数 - ゲームの一時停止
 *
 */
void MainGameScene::CurrentGames::DrawPause( void )
{
    TBL lpTbl = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP00),
        .src = (u16*)font_08Map,
        .pal = 0,
        .dstX = 11,
        .dstY = 0
    };
    if( nPause == 0 ){
        //! 一時停止中は、BG1(テトリミノ)を隠す
        REG_DISPCNT &= ~(BG1_ENABLE | OBJ_ENABLE);
        SetTileASCII( &lpTbl, "Pause" );
        nPause = 1;
    }
    else{
        REG_DISPCNT |= (BG1_ENABLE | OBJ_ENABLE);
        SetTileASCII( &lpTbl, "     " );
        nPause = 0;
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



