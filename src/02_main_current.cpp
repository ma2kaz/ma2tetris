/*!
 *	@file   02_main_current.cpp
 *	@brief  Main rendering functions.
 *	@author Your Name
 *  @date   2026-06-16
 *
 */


#ifdef _WIN32
#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <tchar.h>
//#include <debugapi.h>
#include "02_main_current.h"
#else
#include "ma2tetris.h"
#include "SceneManager.h"
#include "02_main_game.h"
#include "02_main_current.h"
#endif //! _WIN32
#include "tetspace.h"

#include "debug.h"


#define _DRAWTETSPT		0
#define _ULFColor		0


extern const TETPTN tetpat[ 8 ];


//! --------------------------------------------------------------------------
#ifdef _WIN32
//! TETCUR
TETCUR CurrentGames::TetCur(void)
{
	return uCurTet;
}


TETSPACE CurrentGames::TetSpace(void)
{
	return uTetSpace;
}


#endif //! _WIN32


//! --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  状態テーブル - ゲーム中の処理
 *  @param
 *
 */
int CurrentGames::GameProc(void)
{

//	mgbalog(DEBUG, "ABC");

	int nRes = 0;
	if( nReset != 0 ){
		nRes = Reset();
	}
	else {
		//! 操作関係の処理
		KeyMainGame();

		//! ゲーム動いている時だけ UpdateFall() を呼び出す
		if(nPause == 0){
			//! 自然落下の処理(UpdateFall関数)では以下の処理を呼んでいる

			if( UpdateFall() != 0 ) {
				//!  - ホールド
				//!		SetHold
				//!
				//!  - 落下タイプ(NES or Guidelines)
				//!		UpdateFall_*関数
				//!
				//!  - 現在動かしているミノの状態更新
				//!		UpdateFall関数
				//!
				//!  - 現在落としているテトと既に配置されているテトの衝突判定
				//!		CheckFall関数
				
				//! Memo
				//! UpdateFall -> CheckFall -> CanMoveDown -> UpdateLineFilled -> UpdateNext

			}
			//! 画面にゲーム中のミノを描画する・状態の変化処理を行う関数
//			DrawTet();
#ifdef _DRAWTETSPT
			DrawTetSpt();	//! 動いているミノはSptで書く場合
#else
			DrawTetMove();	//! 動いているミノはBG1で書く場合
#endif	//! _DRAWTETSPT
			//! 消去する行
			//! TODO: Hoid発生時の処理
			DrawTetReview();
		}
	}
	return nRes;
}


/*!
 *  @fn
 *  @brief	前回のゲームからの初期化
 *  @param
 *	@return	int ... 0(リセット処理が終わった)
 *	@note	Reset関数が呼ばれるタイミングは２つある
 *			1. 別のシーンからゲーム本編に変わった時
 *			2. ゲームオーバーになり、再度ゲーム本編に戻ってくる時
 *
 */
int CurrentGames::Reset( void )
{
	nLv = TET_START_LV;
	nLines = 0;
	nScore = 0;
	nHold = 0;
	nHoldTet = HOLD_NONE;

	int n = 0;
#if 1
	SetTetNextAll();
#else
	//! デバッグモード
	n = 2;
#endif //!
	uTetNextPlace = 1;
	n = uTetNext[uTetNextPlace];
	
	//! 現在のミノの種類を取得
	s16 uTetColor = 0;
	uTetColor = GetCurrentTet();

	//! 現在のミノのNext状の位置を初期化
	SetTetNextUpdate(&uTetNextPrev,&uTetNextPlace);
	uCurTet.SetOps(uTetNextPrev,0);
	uCurTet.nPos.x = TET_CUR_X;
	uCurTet.nPos.y = TET_CUR_Y;

	//! 表示範囲
	nDispRange = VERTOUTSIDE;  //! 表示範囲の開始位置(Y:4からスタートするため)

	//! ガイドラインスタイルの初期化
#ifdef _SDL
#else
	gravity = fixTable[0];    //! 重力テーブル(fixGravityTable)のLv.1が初期値
	fallAccum = Fixed(0,0);  //! 落下量の蓄積を初期化
#endif //! _SDL

	//! 最初のミノ作成
	InitTetSpt();
	InitTetField();

	//! 初期化完了
	nReset = 0;
	return nReset;
}


const int CurrentGames::GetDispRange(void)
{
	return nDispRange;
}


//! --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  スプライトの初期化
 *  @param
 *	@note	Reset関数から呼ばれる
 *
 */
void CurrentGames::InitTetSpt( void )
{
    //! 各ミノの番号
    //! oamRngTet.start == 12
    //! Grey(ホールド後) +0-3
    //! I ... +4-7
    //! O ... +8-11
    //! S ... +12-15
    //! Z ... +16-19
    //! J ... +20-23
    //! L ... +24-27
    //! T ... +28-31

	//! 配列のリセット
}


/*!
 *  @fn
 *  @brief  フィールドの初期化
 *	@note	Reset関数から呼ばれる
 *
 */
void CurrentGames::InitTetField( void )
{
	//! 
	u16 n = 0;
	u8 nX = 0;
	u8 nY = 0;

	uTetSpace.Initialization();
	for(n = 0; n < 24; n++) {
		uTetSpace.SetTetSpace( n, 0 );
	}
	for(n = 24; n < TET_SPACE_MAX; n++) {
		uTetSpace.SetTetSpace( n, 0xffff );
	}


	//! Test
	{
		uTetSpace.SetTetSpace( 0, 0);
		uTetSpace.SetTetSpace( 1, 0);
		uTetSpace.SetTetSpace( 2, 0);
		uTetSpace.SetTetSpace( 3, 0);

		uTetSpace.SetTetSpace( 4, 0b0000000000);
		uTetSpace.SetTetSpace( 5, 0b0000000000);
//		uTetSpace.SetTetSpace( 6, 0b0000111111);
//		uTetSpace.SetTetSpace( 7, 0b1000011111);
//		uTetSpace.SetTetSpace( 8, 0b0000111111);

		uTetSpace.SetTetSpace( 9, 0b0000000000);

		uTetSpace.SetTetSpace(18, 0b1001111111);
		uTetSpace.SetTetSpace(19, 0b1001111111);

		uTetSpace.SetTetSpace(20, 0b1101111111);
		uTetSpace.SetTetSpace(21, 0b1101111111);
		uTetSpace.SetTetSpace(22, 0b0000111111);
		uTetSpace.SetTetSpace(23, 0b1101111111);

		uTetSpace.SetTetSpace(24, 0xffff);	//! 底辺
	}

	//! 初期状態(ミノの色)
	u16 uTet = 0;
	uTet = GetBG1TileBase() + 7/*色:Gray*/;
//	InitTetFieldColor();
	DrawTet( uTet );
	
}


/*!
 *  @fn
 *  @brief  フィールドの初期化(ミノの色)
 *  @note   InitTetField関数内部で使われる
 *
 */
void CurrentGames::InitTetFieldColor(void)
{
	//! 初期状態(ミノの色)
#ifdef _SDL
#else
	TBL lpTblTet = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP01),
        .src = (u16*)tetriminosMap,
        .pal = 2
    };
#endif //! _SDL
	s16 nX = 0;
	s16 nY = 0;
	s16 nBaseY = VERTOUTSIDE;
	u16 uRes = 0;
	u16 uColor = 7;

	for(nY = 0; nY < 24; nY++){
		for(nX = 0; nX < 10; nX++){
#ifdef _SDL
			if(uTetSpace.GetTetSpaceBit(nBaseY,nX) != 0){
				uTetSpace.uColor[nY][nX].uTet = uColor + 0;
			}
			else {
				uTetSpace.uColor[nY][nX].uTet = 0;
			}
#else
			if(uTetSpace.GetTetSpaceBit(nBaseY,nX) != 0){
				uTetSpace.uColor[nY][nX].uTet = uColor; 
				SetOneTile( &lpTblTet, nX, nY, uColor );
			}
			else {
				uTetSpace.uColor[nY][nX].uTet = 0; 
				SetOneTile( &lpTblTet, nX, nY, 0 );
			}
#endif //! _SDL
		}
		nBaseY++;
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
void CurrentGames::UpdateFall_NES( void )
{
    //! 現在の重力(１フレームあたりの落下量)を更新する
    uFallCount--;
    if( uFallCount <= 0 ){
        //! 落下速度が0のとき、一段落下させる
		uCurTet.nPos.y++;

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
void CurrentGames::UpdateFall_Guidelines( void )
{
/*
	//! 毎フレーム、落下量を加算
    fallAccum += gravity;

    //! 何マス落ちる？
    s16 move = fallAccum.GetInteger();

    //! 実際に落下
    nCurTetPos.y += move;

    //! 使った整数部分を消す
    fallAccum.ClearInteger();
*/
}


/*!
 *  @fn
 *  @brief  ミノの自然落下
 *	@return
 *  @note
 *
 */
u16 CurrentGames::UpdateFall(void)
{
	//! TODO: uCurTet.CheckSptTet と CheckFall を使った処理を共通化する
	//! 現在動かしているミノの状態更新

//mgbalog(DEBUG, "UpdateFall");

	s16 nChk = 0;
#if 1
	//! 衝突判定(縦:自然落下, ソフトドロップ, ハードドロップ)
	nChk = uCurTet.CheckSptTet(uTetSpace,0,1,0);
#endif //! 機能確認のため一時的に無効にするS

	//! 現在落としているテトと既に配置されているテトの衝突判定
	if(nChk == 0){
		//! 衝突なし
#if 1
		//! 落下可能 - 落下タイプ(NES or Guidelines)
		UpdateFall_NES();
		//	UpdateFall_Guidelines();
#endif //! _DEBUG
	}
	else {
		//! 衝突あり(=落下しない)
		
	}

	if(nChk != 0){
		//! 衝突後の猶予状態
		CheckFall();
		return 1;
	}
	return 0;
}


//! --------------------------------------------------------------------------
//! TODO: Issues #10 - ミノの色について関係の関数
/*!
 *  @fn
 *  @brief  ミノの衝突判定
 *  @param
 *	@return	0 ... 衝突していない
 *			1 ... 衝突しているがまだ移動猶予がある
 *			2 ... 衝突していて、もう移動猶予の時間も無い
 *	@note	操作しているミノとその下に既に盤面側ミノがあるかの判定。
 *			ミノの左右判定はここではやらない。
 *
 */
int CurrentGames::CheckFall(void)
{
	u16 uTet = 3;
#ifdef _SDL
#else
	TBL lpTblBG1 = {
		.dst = (u16*)SCREEN_BASE_BLOCK(MAP01),
		.src = (u16*)tetriminosMap,
        .pal = 2				
	};
#endif	//! _SDL
	u16 uColor = 0;

	//! ミノの移動猶予判定
	if( CanMoveDown() == 0 ) {

		//! 移動猶予がない場合は、テトを盤面に固定する処理を行う
		//! 盤面側(BG1)にテトを書き込む
		UpdateConfirm();

		//! TODO: 消去前でないと、ミノの形が参照元と違ってしまう場合がある
		uColor = GetCurrentTet();

		//! 消去する行の判定
		UpdateLineFilled();

#if 0
		DrawTet(uColor);
#else
		DrawTetUpdated();
#endif //! 
//char str[256] = "\0";
//sprintf(str, "DrawTetReview:" );
//mgbalog(DEBUG, str);
//		DrawTetReview();

#if 1
		//! 次のテトに変更
		UpdateNext();
#endif //! 一時的の無効

		return 2;
	}
	else {
		//! 移動猶予がある場合は、テトを動かす事ができる
		return 1;
	}
	return 0;	//! ここには来ない
}


/*!
 *  @fn
 *  @brief  ミノの移動猶予判定
 *	@return	CheckFall関数からの続き
 *			0 ... 衝突していて、もう移動猶予の時間も無い
 *			0以外 ... 衝突しているがまだ移動猶予がある
 *
 */
int CurrentGames::CanMoveDown( void )
{
	int nRes = 1;
	if(nMovingPeriod > 0 ) {
		//! 移動猶予がある場合は、テトを動かす事ができる
		nMovingPeriod--;
		if(nMovingPeriod <= 0) {
			nMovingPeriod = 0;
			nRes = 0;	//! もう移動猶予の時間も無い
		}
	}
    return nRes;
}


/*!
 *  @fn
 *  @brief	盤面側(BG1)にテトを書き込む
 *  @note   UpdateNext関数の前に呼び出す
 *
 */
void CurrentGames::UpdateConfirm(void)
{
	//! Spt -> BG1 に書き込む(場所)
	//! TETCUR -> TETSPACE
	uCurTet.ToTetSpace(uTetSpace);
}


/*!
 *  @fn
 *  @brief	(BG1)１行すべて揃った場所の削除
 *	@note	行が埋まった場合の処理を、リンクリストを使って実装する
 *			uSpace は、最初に連結順を別の配列で準備する必要がある
 *
 */
void CurrentGames::_UpdateLineFilled(void)
{
/*
	//! スコア・消去数
	u32 uTotalScore = 0;
	u32 uTotalLine = 0;

#ifdef ENABLED_NODE
	//! ノードの操作
	uTetSpace.MoveNode();
#else
	int nY = 0;
	int nWriteY = 23;
	u16 uBit = 0;

	//! 1. 消さない行だけを、下から順に一時バッファに詰める
	for (nY = 23; nY >= 0; nY--) {
		uBit = uTetSpace.GetTetSpaceBitAll(nY);
		uTetSpace.uColor[nY][0].uTet;
		if (uBit == TET_FIELD_MASK) {
			//! 揃っている行はスキップして消去

			//! スコアカウント
			uTotalScore += 10;
			uTotalLine += 1;
			continue;
		}
		//! 残る行を下から順に詰めていく（間に消える行があっても正しく詰まります）
		uNewSpace[nWriteY] = uTetSpace.uSpace[nY];
	}

	//! 2. 上部に残った空行を初期状態（壁のみ）で埋める
	while (nWriteY >= 0) {
		uNewSpace[nWriteY] = TET_FIELD;
		nWriteY--;
	}

	//! 3. 一時バッファから元の uSpace へ書き戻す
	for (nY = 23; nY >= 0; nY--) {
		// 形状ビットマップの書き戻し
		uTetSpace.uSpace[nY] = uNewSpace[nY];
	}

#endif //! ENABLED_NODE

	//! スコア・消去数
	SetScoreInc(uTotalLine,uTotalScore);
*/
}


void CurrentGames::UpdateLineFilled(void)
{
#ifdef ENABLED_NODE
	//! ノードの操作
	uTetSpace.MoveNode();
#else
	//! (Function creation by 'Gemini AI')
	int nX = 0;
	int nY = 0;
	int nWriteY = 23;
	u16 uBit = 0;
	u16 uNewSpace[24] = {0};				//! [24] を追加しました（0-23行分の作業領域）
	u8 nSrcColorY = 0;
	Color uNewColorSpace[24][10] = {0};	//! 色管理用の一時バッファ - 画面内24行 × 盤面10列分

	//! スコア・消去数
	u32 uTotalScore = 0;
	u32 uTotalLine = 0;

	char str[256] = "\0";

	//! 1. 消さない行だけを、下から順に一時バッファに詰める
	for(nY = 23; nY >= 0; nY--) {
		uBit = uTetSpace.GetTetSpaceBitAll(nY);

		if(uBit == TET_FIELD_MASK) {
			//! 揃っている行はスキップして消去
//sprintf(str, "UpdateLineFilled: %d",nY);
//mgbalog(DEBUG, str);

			//! スコアカウント
			uTotalScore += 10;
			uTotalLine += 1;
			continue;
		}
		//! 残る行を下から順に詰めていく（間に消える行があっても正しく詰まります）
		uNewSpace[nWriteY] = uTetSpace.uSpace[nY];

#if _ULFColor
		//! 消さない行の色データ
		nSrcColorY = nY;
		for(nX = 0; nX < 10; nX++) {
//			uNewColorSpace[nWriteY][nX].uTet = uTetSpace.uColor[nSrcColorY][nX].uTet + 1;
			uNewColorSpace[nWriteY][nX].uTet = uTetSpace.uColor[nSrcColorY][nX].uTet;
//sprintf(str,"UpdateLineFilled: %d",nSrcColorY);
//mgbalog(DEBUG,str);
		}
#endif //! uColor
		nWriteY--;
	}

	//! 2. 上部に残った空行を初期状態（壁のみ）で埋める
	while(nWriteY >= 0) {
		uNewSpace[nWriteY] = TET_FIELD;
#if _ULFColor
		//! 新しくできた空行の色を0(透明)にする
		for(nX = 0;nX < 10;nX++) {
			uNewColorSpace[nWriteY][nX].uTet = 0;
		}
#endif //! uColor
		nWriteY--;
	}

	//! 3. 一時バッファから元の uSpace へ書き戻す
	int nDstColorY = 0;
	//	TCHAR buf[256];
	//	_stprintf_s(buf,_T("nY:%d \n"),nY);
	for(nY = 23; nY >= 0; nY--) {
		// 形状ビットマップの書き戻し
		uTetSpace.uSpace[nY] = uNewSpace[nY];
#if _ULFColor
		// 色配列（X:0〜9）への書き戻し
		nDstColorY = nY;
		for(nX = 0; nX < 10; nX++) {
//			uTetSpace.uColor[nDstColorY][nX].uTet = uNewColorSpace[nY][nX].uTet + 1;
			uTetSpace.uColor[nDstColorY][nX].uTet = uNewColorSpace[nY][nX].uTet;
		}
#endif //! uColor
	}
	//	OutputDebugString(buf);
#endif //! ENABLED_NODE
	DrawTetReview();

	//! スコア・消去数
	SetScoreInc(uTotalLine,uTotalScore);

}


/*!
 *  @fn
 *  @brief	次のテトに変更
 *  @note   動かしているテトが既に盤面にあるテトで動かせなくなり
 *			次のテトを準備する時に UpdateNext関数を使う
 *
 */
void CurrentGames::UpdateNext(void /*s16 nAbsX, s16 nCheckY*/)
{
	//! 初期化 - ミノ衝突後の移動猶予時間(FPS単位)
	nMovingPeriod = TET_MOVING_PERIOD;

	//! 次のテトに変更
	SetTetNext();

	uCurTet.pOps = uCurTet.SetOps(uTetNext[uTetNextPlace],0);

	//! Debug: -> TET_PTN*/
	uCurTet.nTet.uBase = uTetNext[uTetNextPlace];

	uCurTet.nPos.x = TET_CUR_X; //CNTPOS_X;
	uCurTet.nPos.y = TET_CUR_Y; //VERTOUTSIDE;

	//! 動かしているミノの色
//	uCurTet.uColor;

	//! ミノ(BG1側)の状態更新
//	UpdateFall();
}


//! --------------------------------------------------------------------------
//! BG1 - ミノの画像がある場所の先頭
u16 CurrentGames::SetBG1TileBase(u16 uTileBase )
{
	//! tetriminosTiles
	//! CHAR_BASE_BLOCK(1)

    // マップ
    //! dmaCopy( tetriminosMap, SCREEN_BASE_BLOCK(MAP01)
//	SetBG1TileBase(1);
    //! タイルは1行に32個までしか配置できないため、
    //! マップの幅を32で割った値を元にコピー先のアドレスを計算する
/*
    TetTbl.dst[(TetTbl.dstY + TetTbl.y) * 32 + (TetTbl.dstX + TetTbl.x)] =
        uTileBase | CHAR_PALETTE(TetTbl.pal);
*/
	return 1;
}


u16 CurrentGames::GetBG1TileBase(void)
{
	return 1;
//    return TetTbl.tileID;
}



/*!
 *  @fn
 *  @brief  外部からの uKeyUps 値引き継ぎ用関数
 *	@return	const int ... 
 *	@note	
 *
 */
void CurrentGames::SetKeyUps(const u16 uKey)
{
	uKeyUps = uKey;
}


/*!
 *  @fn
 *  @brief  外部からの uKeyDowns 値引き継ぎ用関数
 *	@return	const int ... 
 *	@note	
 *
 */
void CurrentGames::SetKeyDowns(const u16 uKey)
{
	uKeyDowns = uKey;
}


/*!
 *  @fn
 *  @brief  外部からの uKeyHelds 値引き継ぎ用関数
 *	@return	const int ... 
 *	@note	
 *
 */
void CurrentGames::SetKeyHelds(const u16 uKey)
{
	uKeyHelds = uKey;

}


//! --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  キーの操作 - メイン
 *	@note	GameProc関数から呼ばれる
 *
 */
void CurrentGames::KeyMainGame(void)
{
	//! ゲーム中・一時停止の切り替え
	if(uKeyDowns & (KEY_SELECT | KEY_START)){
		DrawPause();
	}

	u16 nRes = 0;
	if(nPause == 0) {
#ifdef _SDL
		//! 操作の感度を調整する
		if(nSensitivityCount > (nSensitivity + 1)){
			nSensitivityCount = 0;
#endif	//! _SDL
			//! ミノの回転と移動の処理
			if(uKeyDowns & (KEY_A | KEY_B | KEY_RIGHT | KEY_LEFT)){
				nRes = UpdateFall();
			}

			//! 

			if( uKeyDowns & (KEY_L | KEY_R) ){
				// ホールド機能
				if( nHold == 0 ){
					SetHold();
				}
			}

			if(uKeyDowns & KEY_A){
				//! 時計周り
				KeyRotate(1);
			}
			if(uKeyDowns & KEY_B){
				//! 逆周り
				KeyRotate(-1);
			}

			//! KEY_RIGHT or KEY_LEFT ではない。
			if(uKeyDowns & KEY_LEFT ){
				//! 左に移動
				KeyDirectional(-1,0);
			}
			if(uKeyDowns & (KEY_RIGHT)){
				//! 右に移動
				KeyDirectional(1,0);
			}

			//! TODO: uCurTet.CheckSptTet と CheckFall を使った処理を共通化する
			if(uKeyDowns & KEY_DOWN){
				//! ソフトドロップ(速く落とす)
				KeyDirectional(0, 1);
			}
			if(uKeyDowns & KEY_UP){
				//! ハードドロップ(一瞬で落とす)
				KeyDirectional(0,-1);
			}
#ifdef _SDL
		}
		nSensitivityCount++;
#endif	//! _SDL
	}
}


/*!
 *  @fn
 *  @brief  十字キーの操作(ミノの操作)
 *  @param  uIsLR ... 左:-1, 右:1
 *  @param  uIsUB ... 上:-1, 下:1
 *	@return	0 ... 衝突なし / 1 ... 衝突あり
 *	@note	- KEY_RIGHT(16), KEY_LEFT(32), 
 *			  KEY_UP(64), KEY_DOWN(128) と 
 *			- uIsLR(左:-1, 右:1), 
 *			  uIsUB(上(ハードドロップ):-1,下(ソフトドロップ):1) を
 *			混同しないように気をつける
 *
 */
s16 CurrentGames::KeyDirectional(const s16 uIsLR,const s16 uIsUB)
{
	u16 uKeys = 0; // (uIsLR) ? KEY_RIGHT : KEY_LEFT;
	u16 uShouldMove = 0;
	if(uIsLR == 1) {
		uShouldMove = 1;
		uKeys = KEY_RIGHT;
	}
	else if(uIsLR == -1){
		uShouldMove = -1;
		uKeys = KEY_LEFT;
	}

	if(uIsUB == 1){
		uShouldMove = 1;
		uKeys = KEY_DOWN;
	}
	else if(uIsUB == -1){
		uShouldMove = -1;
		uKeys = KEY_UP;
	}

	if(uKeyDowns & uKeys){
		//! 1. 押した瞬間に移動
		uShouldMove = uKeys;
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

	//! 移動フラグが立っていたら座標を更新
	if(uShouldMove != 0){
		//! 判定は 左右と上下で別に行う
		if(uCurTet.CheckSptTet(uTetSpace,uIsLR,0,0) != 0) {
			//! 衝突あり
			//! TODO: uCurTet.CheckSptTet と CheckFall を使った処理を共通化する
			return 1;
		}
		else {
			uCurTet.nPos.x += uIsLR;
		}
	}

	if(uShouldMove != 0){
		if(uCurTet.CheckSptTet(uTetSpace,0,uIsUB,0) != 0) {
			//! 衝突あり
			//! TODO: uCurTet.CheckSptTet と CheckFall を使った処理を共通化する
			return 1;
		}
		else {
			uCurTet.nPos.y += uIsUB;
		}
	}
	return 0;
}


/*!
 *  @fn
 *  @brief  A・Bキーの操作(ミノの回転)
 *  @param  uIsCW ... uIsCW(Bボタン:-1, Aボタン:1)
 *	@return	0 ... 衝突なし / 1 ... 衝突あり
 *	@note	KEY_A(1) / 時計周り, KEY_B(2) / 逆周り
 *			uIsCW(Bボタン:-1, Aボタン:1)を混同しないように気をつける
 *
 */
s16 CurrentGames::KeyRotate(const s16 uIsCW)
{
	//! (uIsCW) ? KEY_A : KEY_B;
	if(uIsCW == 1) {
		//! 時計周り(KEY_A)
		if(uCurTet.CheckSptTet(uTetSpace,0,0,1) != 0) {
			//! 衝突あり
			//! TODO: uCurTet.CheckSptTet と CheckFall を使った処理を共通化する
			return uIsCW;
		}
	}
	else if(uIsCW == -1) {
		//! 逆周り(KEY_B)
		if(uCurTet.CheckSptTet(uTetSpace,0,0,1) != 0) {
			//! 衝突あり
			//! TODO: uCurTet.CheckSptTet と CheckFall を使った処理を共通化する
			return uIsCW;
		}
	}
	return uIsCW;
}


/*!
 *  @fn
 *  @brief  Lv・スコア・消したライン数 の管理
 *	@param	u32 uAddLine
 *	@param	u32 uAddScore
 *	@note	カンストも、この関数で行う
 *
 */
void CurrentGames::SetScoreInc(u32 uAddLine, u32 uAddScore)
{
	//! 消したライン数(レベルアップの条件に使用する)
	nLines += uAddLine;
	if(nLines >= LINE_NAX) {
		nLines = LINE_NAX;
	}
	nLv = TET_START_LV + (nLines / 10);
		
	//! レベル(ミノが落ちる速さ
	//!  = 1から20まで) -> 0から始まるので表示するときは +1 する
	if(nLv >= LV_MAX) {
		nLv = LV_MAX;
	}

	//! スコア
	//! SCORE_MAX = 99999999(0x05F5E0FF)
	nScore += uAddScore;
	if(nScore >= SCORE_MAX) {
		nScore = SCORE_MAX;
	}

}


//! --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  外部への nLv 値アクセス用関数
 *	@return	const int ... nLv
 *	@note	
 *
 */
int CurrentGames::GetLevel(void)
{
	return nLv;
}


/*!
 *  @fn
 *  @brief  外部への nScore 値アクセス用関数
 *	@return	const int ... nScore
 *	@note	
 *
 */
int CurrentGames::GetScoreInc(void)
{
	return nScore;
}


/*!
 *  @fn
 *  @brief  外部への nLines 値アクセス用関数
 *	@return	const int ... nLines
 *	@note	
 *
 */
int CurrentGames::GetLines(void)
{
	return nLines;
}


/*!
 *  @fn
 *  @brief  外部への uTetNext 値アクセス用関数
 *	@return	const int ... uTetNext
 *	@note
 *
 */
int CurrentGames::GetTetNext(u16 n)
{
	return uTetNext[n];
}


/*!
 *  @fn
 *  @brief  外部への uTetNextPlace 値アクセス用関数
 *	@return	const int ... uTetNextPlace
 *	@note
 *
 */
s16 CurrentGames::GetTetNextPlace(void)
{
	return uTetNextPlace;
}


/*!
 *  @fn
 *  @brief  外部への nHold 値アクセス用関数
 *	@return	const int ... nHold
 *	@note
 *
 */
int CurrentGames::GetHold(void)
{
	return nHold;
}


/*!
 *  @fn
 *  @brief  外部への nHoldTet 値アクセス用関数
 *	@return	const int ... nHoldTet
 *	@note
 *
 */
s16 CurrentGames::GetHoldTet(void)
{
	return nHoldTet;
}


//! --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  ミノのランダム化
 *	@param	u16 nChange ... 
 *	@note	(Function creation by 'Gemini AI')
 *
 */
void CurrentGames::SetFisherYatesShuffle(u16 nChange)
{
	//! テトリミノは7種類なのでサイズは7
	const int nSize = 7;
	int n = 0;
	int nNum[7];
	int nYates = 0;
	int nTemp = 0;

	//! 1. 0-6 の数字を初期化
	for(n = 0; n < nSize; n++) {
		nNum[n] = n; // + 1;
	}

	//! 2. フィッシャー・イェーツのシャッフル
	for(n = nSize - 1; n > 0; n--) {
		nYates = rand() % (n + 1);

		// 要素の入れ替え
		nTemp = nNum[n];
		nNum[n] = nNum[nYates];
		nNum[nYates] = nTemp;
	}

	//! 3. シャッフルが「完全に終わった後」で、結果をまとめてコピーする
	//! ループの中で格納しようとすると、インデックス0番がコピー漏れします。
	int nOffset = (nChange == 0) ? 0 : 7;
	for(n = 0; n < nSize; n++) {
		uTetNext[nOffset + n] = nNum[n];
	}
}


/*!
 *  @fn
 *  @brief  現在のミノ種類を取得(番号:1-7)する関数
 *  @return	s16 ... 現在のミノ種類(番号:1-7)
 *	@note   番号 0 は透明
 *
 */
s16 CurrentGames::GetCurrentTet(void)
{
	uTetNextPrev = (uTetNextPlace - 1) % (TET_NEXT_SHUFFLE - 1);
	if(uTetNextPrev < 0 ) {
		//! uTetNextPlace が 0 の場合は、uTetNextPrev を
		//! uTetNextPlace の最後にする
		uTetNextPrev = (TET_NEXT_SHUFFLE - 1);
	}
	return uTetNext[uTetNextPrev] + 1;	//! 0-6 -> 1-7
}


/*!
 *  @fn
 *  @brief  現在のミノとNextのミノの更新をする関数
 *	@note   更新は Reset関数・DrawTetSpt関数 で行う
 *
 */
void CurrentGames::SetTetNextUpdate(s16* puTetNextPrev,s16* puTetNextPlace)
{
	*puTetNextPrev = ((*puTetNextPlace - 1) % (TET_NEXT_SHUFFLE - 1));
	if(*puTetNextPrev < 0 ) {
		//! uTetNextPlace が 0 の場合は、uTetNextPrev を
		//! uTetNextPlace の最後にする
		*puTetNextPrev = (TET_NEXT_SHUFFLE - 1);
	}
}


/*!
 *  @fn
 *  @brief  次のミノを決定する関数
 *	@note	
 *
 */
void CurrentGames::SetTetNext(void)
{
	//! ミノの移動猶予時間
	//! (FPS単位)
	nMovingPeriod = TET_MOVING_PERIOD;		//! 初期化

	//! ホールド機能(既に使っている場合は解放)
	nHold = 0;

	//! 次のテト
	if( (uTetNextPlace == 0) || (uTetNextPlace >= 13) ) {
		//! 前半の配列(0-6)を変える
		SetFisherYatesShuffle(0);
		//! カウントをゼロに戻す
		uTetNextPlace = 0;
	}
	else if(uTetNextPlace == 7) {
		//! 後半の配列(7-14)を変える
		SetFisherYatesShuffle(1);
	}

	if( uTetNextPlace >= 14 ) {
		//! 配列の範囲を超えた場合は、0に戻す
		uTetNextPlace = 0;
	}
	else {
		//! 次のミノの場所を進める
		uTetNextPlace++;
	}

#ifdef _SDL
	char str[256] = "\0";
//sprintf(str, "SetTetNext: %d", uTetNextPlace);
//mgbalog(DEBUG, str);
#endif	//! _SDL
}


/*!
 *  @fn
 *  @brief  ミノのNextを前半・後半共にシャッフルする関数
 *	@note
 *
 */
void CurrentGames::SetTetNextAll(void)
{
	SetFisherYatesShuffle(0);
	SetFisherYatesShuffle(1);
}


/*!
 *  @fn
 *  @brief  ミノのホールド処理を行う関数
 *  @note	
 *
 */
void CurrentGames::SetHold(void)
{
#ifdef _SDL
#else
	TBL lpTblTet = {
		.dst = (u16*)SCREEN_BASE_BLOCK(MAP01),
		.src = (u16*)tetriminosMap,
		.pal = 2
	};
#endif //! _SDL
	s16 nTemp = -1;
	int nX = 0;
	int nY = 0;

	char str[256] = "\0";

	//! 処理パターン
	//!  - 今の動かしているミノをホールドに回す
	//!  - Nextから移動
	if( nHold == 0 ) {

		//! 
		for(nY = 0;nY < 4;nY++) {
			for(nX = 0;nX < 4;nX++) {
				uTetSpace.SetCurTetPos( uCurTet.nPos.y + nY, uCurTet.nPos.x + nX, 0 );
				uTetSpace.SetTetSpaceColor( uCurTet.nPos.y + nY, uCurTet.nPos.x + nX, 0, NULL );
#ifdef _SDL
#else
				SetOneTile(&lpTblTet, uCurTet.nPos.x + nX, uCurTet.nPos.y + nY, 0 );
#endif	//!_SDL
sprintf(str, "SetHold(SetOneTile): X:%d,Y:%d", uCurTet.nPos.x + nX, uCurTet.nPos.y + nY );
mgbalog(DEBUG, str);
			}
		}
		uCurTet.uColor.uTet = 0;
		uCurTet.nPos.x = TET_CUR_X;
		uCurTet.nPos.y = TET_CUR_Y;
#ifdef _SDL
#else
		SetOneTile(&lpTblTet, uCurTet.nPos.x + nX, uCurTet.nPos.y + nY, 0 );
#endif	//!_SDL

//sprintf(str, "SetHold(SetOneTile): X:%d,Y:%d", uCurTet.nPos.y + nX, uCurTet.nPos.x + nY );
sprintf(str, "---");
mgbalog(DEBUG, str);

		if(nHoldTet == HOLD_NONE) {
			//! ホールドされてるミノが無い
			//! 現在動かしているミノをホールドさせる
			//! ミノ(Next)をひとつ進める)
			nHoldTet = uCurTet.nType;
//			nHoldTet = uTetShp[tetpat[uTetNext[uTetNextPrev]].uBase];

			//! Nextのミノに進む
			UpdateNext();
		}
		else {
			//! ホールドしているミノと選んでいるミノを交換する
			//! uTetNext[uTetNextPrev]
			nTemp = nHoldTet;
			nHoldTet = uCurTet.nType;
			uCurTet.nType = nTemp;

			//! 現在のミノの形を更新する
			uTetNext[uTetNextPrev] = uCurTet.nType;
//			uCurTet.nTet.uBase = uTetNext[uTetNextPrev];
		}
		nHold = 1;	//! ホールド機能を使った
	}
	else {
		//! 既にホールドをしているので、色をグレーにする
	}
}


/*!
 *  @fn
 *  @brief  補助情報(Hold / Next)
 *	@param	LPTBL lpTbl
 *	@param	s16 nBaseX
 *	@param	s16 nBaseY
 *	@param	u16 uBits
 *  @note	※ ミノの形番号 と 形そのもの を混同しないように
 *
 */
void CurrentGames::DrawTetSupport(LPTBL lpTbl, s16 nBaseX, s16 nBaseY, u16 uBits, u16 uColor)
{
	u16 nTetX, nTetY;
	u16 uRes = 0;

	//! tetpat からミノの形(4x4=16)を参照
	for(nTetY = 0; nTetY < TET_SQUARE_SIZE_Y; nTetY++){
		for(nTetX = 0; nTetX < TET_SQUARE_SIZE_X; nTetX++){
			if(	(uBits >> (15 - (nTetY * TET_SQUARE_SIZE_X + nTetX)) & 0x1) ) {
				uRes = uColor;
			}
			else {
				uRes = 0;
			}
#ifdef _SDL
#else
			SetOneTile(lpTbl, nBaseX + nTetX, nBaseY + nTetY, uRes);
#endif	//!_SDL
		}
	}
}


/*!
 *  @fn
 *  @brief  補助情報(Hold)
 *	@param	LPTBL lpTbl
 *	@param	s16 nBaseX
 *	@param	s16 nBaseY
 *  @note	※ MainGameScene::DrawInfo で使われる
 *			   KEY_L, KEY_R の操作関連する処理 ... SetHold関数
 *			※ この関数では nTet はミノの番号として使われる
 *
 */
void CurrentGames::DrawTetHold(LPTBL lpTbl, s16 nBaseX, s16 nBaseY)
{
	u16 uBits = 0;
	u16 uColor = 0;
	if( (nHoldTet >= 0)&&(nHoldTet <= 6) ) {
		//! ホールドがある場合
		//! 色の変更
		uCurTet.nTet.uBase = nHoldTet;	//! ミノ形ごとの色
		uBits = uTetShp[tetpat[nHoldTet].uBase];

		if( nHold == 0 ) {
			//! まだ変更していない
			//! TODO: 表示する色の番号を+1する
			uCurTet.uColor.uTet = nHoldTet;
//			uCurTet.uColor.uTet = 0;
			uCurTet.uColor.uGray = 0;			//! ミノの形に限らずグレーにする

			uColor = nHoldTet;// + 1;

#ifdef _SDL
char str[256] = "\0";
//sprintf(str, "DrawTetHold: %d", uTet);
//mgbalog(DEBUG, str);
#endif	//! _SDL
		}
		else {
			//! 既に変更した
			uCurTet.uColor.uGray = 1;
			uColor = /*uCurTet.*/7 + 1;			//! ミノの形に限らずグレーにする
		}

		//! DrawTetSupportでは、uBitsは ミノの形状 として使われる
		DrawTetSupport(lpTbl,nBaseX,nBaseY,uBits,uColor);
	}
	else {
		//! HOLD_NONE
		//! ホールドが無い場合(表示を消す)
		nHoldTet = HOLD_NONE;

#ifdef _SDL
char str[256] = "\0";
//sprintf(str, "DrawTetHold(*): %d", uTet);
//mgbalog(DEBUG, str);
#endif	//! _SDL
		uBits = 0;
		DrawTetSupport(lpTbl,nBaseX,nBaseY,uBits,0/*uColor*/);
	}
}


/*!
 *  @fn
 *  @brief  補助情報(Next)
 *	@param	LPTBL lpTbl
 *	@param	s16 nBaseX
 *	@param	s16 nBaseY
 *  @note	※ この関数では nTet はミノの番号として使われる
 *
 */
void CurrentGames::DrawTetNext(LPTBL lpTbl, s16 nBaseX, s16 nBaseY)
{
	u16 nNextNum = 0;
	u16 uBits = 0;
	u16 uColor = 0;

	for(nNextNum = 0;nNextNum < 3;nNextNum++) {
		if( (uTetNextPlace + nNextNum) >= TET_NEXT_SHUFFLE ) {
			uTetNextPlace -= (TET_NEXT_SHUFFLE - nNextNum);
		}
		uBits = uTetShp[ tetpat[uTetNext[uTetNextPlace + nNextNum]].uBase ];
		//! TODO: 表示する色の番号を+1する
		uColor = tetpat[uTetNext[uTetNextPlace + nNextNum]].uColor + 1;

		//! DrawTetSupport でミノの形状を描画する
		DrawTetSupport(lpTbl, nBaseX, nBaseY, uBits, uColor);
		nBaseY += 5;
	}
}


/*!
 *  @fn
 *  @brief  画面にゲーム中のミノを描画する・状態の変化処理を行う関数
 *	@param	u16 uColor ... ミノの色値(0:透明, 1以降は色値)
 *
 */
void CurrentGames::DrawTet(u16 uColor)
{
	//! ミノを配置できる範囲と上下左右に壁を追加(X:0-9(+2), Y:0-19(+6))

	//! [変数のルール]
	//!  - 0: 空き, 1: 塗りつぶし(壁も含む)
	//!  - テトリミノの配置可能範囲は、X:1-10, Y:5-24
	//!  - 変数は下位側を使う
	//!  - 上側の画面外からテトリミノが落ちてくるため、Y:0は空きにする
	//!    画面に表示される範囲は、Y:5-24である
	//!  - テトリミノが揃ったラインを消すときは、上の行を下に落とす
	//!    そのため、6行目から25行目までは動的に位置が変わる
	//!  - uTetSpace[ 25 ] は移動しない
	//!  - uTetSpace は、
	//!	   左端がBit15になる(Bit11以下は壁)
	//!    右端がBit0になる
	//!  例)
	//!      ＊■□□□□□□□□□＊  →  0b1111 1000 0000 0001
	//!      ＊■■■□□□□□□□＊  →  0b1111 1110 0000 0001
	//!

	//! ミノの配置可能範囲を、uTetSpace[ 4 ] から uTetSpace[ 23 ] とする

	//! 
#ifdef _SDL
#else
	TBL lpTblTet = {
		.dst = (u16*)SCREEN_BASE_BLOCK(MAP01),
		.src = (u16*)tetriminosMap,
		.pal = 2
	};
#endif	//! _SDL

	//! TODO: ★ミノの色に関係する部分
	u16 nX, nY;
	u8 uGray = 0;	//! 色(グレー値)

	for(nY = nDispRange; nY < (nDispRange + 20); nY++){
		for(nX = 0; nX < 10; nX++){
			if(uTetSpace.GetTetSpaceBit(nY,nX/*,&pColor*/) != 0){
//				uGray = pColor.uGray;
				if(uGray != 0) {
				}
				else {
//					sprintf(str, "== uTet: X:%d Y:%d", nX, nY);
//					mgbalog(DEBUG, str);

					//! ミノがある壁の色
					uTetSpace.uColor[nY][nX].uTet = uColor;
//					uTet = uTetNext[uTetNextPrev];
#ifdef _SDL
#else
					SetOneTile( &lpTblTet, nX, nY, uColor );
#endif	//! _SDL
				}
			}
			else {
				//! 空きのタイルを配置する
#ifdef _SDL
#else
//				mgbalog(DEBUG, "0");
				SetOneTile( &lpTblTet, nX, nY, 0 );
#endif	//! _SDL
			}
		}
	}
}


/*!
 *  @fn
 *  @brief  画面にゲーム中のミノを描画する・状態の変化処理を行う関数
 *	@param	u16 uColor ... ミノの色値(0:透明, 1以降は色値)
 *	@note	
 *
 */
void CurrentGames::DrawTetUpdated(void)
{
	//! 
#ifdef _SDL
#else
	TBL lpTblTet = {
		.dst = (u16*)SCREEN_BASE_BLOCK(MAP01),
		.src = (u16*)tetriminosMap,
		.pal = 2
	};
#endif //! _SDL

	//! TODO: ★ミノの色に関係する部分
	u16 nX, nY;
	u16 uColor = 0;
	POINTS	nOps = {0,0};
	POINTS	size;
	size.x = uCurTet.nPos.x + TET_SQUARE_SIZE_X;
	size.y = uCurTet.nPos.y + TET_SQUARE_SIZE_Y;

	uColor = GetCurrentTet();
	for(nY = uCurTet.nPos.y; nY < size.y; nY++){
		nOps.x = 0;
		for(nX = uCurTet.nPos.x; nX < size.x; nX++){
			if(uCurTet.GetOpsSqure(nOps.y,nOps.x) != 0) {
				uTetSpace.SetTetSpaceColor(nY,nX,uColor,NULL);
#ifdef _SDL
#else
				SetOneTile( &lpTblTet, nX, nY, uColor );
//				SetOneTile( &lpTblTet, nOpsX, nOpsY, uColor + 1 );
#endif	//! _SDL
			}
			nOps.x++;
		}
		nOps.y++;
	}
}


/*
void CurrentGames::DrawTet(void)
{
#ifdef _SDL
#else
	TBL lpTblTet = {
        .dst = (u16*)SCREEN_BASE_BLOCK(MAP01),
        .src = (u16*)tetriminosMap,
        .pal = 2
    };
	s16 nX = 0;
	s16 nY = 0;
	s16 nBaseY = VERTOUTSIDE;
	u16 uRes = 0;
	u16 uColor = 2;

	s16 nCurX = uCurTet.nPos.x;
	s16 nCurY = uCurTet.nPos.y;
	s16 nSizeX = uCurTet.nPos.x + TET_SQUARE_SIZE_X;
	s16 nSizeY = uCurTet.nPos.y + TET_SQUARE_SIZE_Y;

char str[256] = "\0";
sprintf(str, "DrawTet: X%d, Y%d",nCurX, nCurY);
mgbalog(DEBUG, str);


	for(nY = nCurY; nY < nSizeY; nY++){
		for(nX = nCurX; nX < nSizeX; nX++){
			if(uTetSpace.GetTetSpaceBit(nY + VERTOUTSIDE,nX) != 0){
//				uTetSpace.uColor[nY][nX].uTet = uColor + 1;
				uTetSpace.SetTetSpaceColor( nY, nX, uColor + 1, NULL );
//				SetOneTile( &lpTblTet, nX, nY, uColor + 1 );
			}
			else {
//				uTetSpace.uColor[nY][nX].uTet = 0;
				uTetSpace.SetTetSpaceColor( nY, nX, 0, NULL );
//				SetOneTile( &lpTblTet, nX, nY, 0 );
			}
		}
//		nBaseY++;
	}
#endif //! _SDL
}
*/


/*!
 *  @fn
 *  @brief  画面にゲーム中のミノの描画差分を確認の関数
 *	@note	
 *
 */
void CurrentGames::DrawTetReview(void)
{
#ifdef _SDL
#else
	TBL lpTblTet = {
		.dst = (u16*)SCREEN_BASE_BLOCK(MAP01),
		.src = (u16*)tetriminosMap,
		.pal = 2
	};
#endif //! _SDL

	//! TODO: ★ミノの色に関係する部分
	u16 nX, nY;
	s16 nColor = 0;
	POINTS nOps = {0,0};

char str[256] = "\0";
//sprintf(str, "DrawTetReview:" );
//mgbalog(DEBUG, str);

	for(nY = nDispRange; nY < (nDispRange + 20); nY++){
//		nOps.x = 0;
		for(nX = 0; nX < 10; nX++) {
			if( uTetSpace.GetTetSpaceBit(nY,nX) == 0 ) {
				uTetSpace.SetTetSpaceColor(nY,nX,0,NULL);
				nColor = 0;
#ifdef _SDL
#else
//				SetOneTile( &lpTblTet, nX, nY, nColor );
				SetOneTile(&lpTblTet,nX,nY,0);
#endif //! _SDL
			}
			else {
//				nColor = uTetSpace.GetTetSpaceColor(nY,nX,NULL);
			}
#ifdef _SDL
#else
//sprintf(str, "DrawTetReview: X:%d, Y:%d", nX,nY );
//mgbalog(DEBUG, str);
//			SetOneTile( &lpTblTet, nX, nY, nColor );
#endif //! _SDL
		}
	}

}


/*!
 *  @fn
 *  @brief  ミノを描画する関数 - 動いているミノはBG1で書く場合
 *  @note	
 *
 */
void CurrentGames::DrawTetMove(void)
{
#ifdef _SDL
#else
	TBL lpTblTet = {
		.dst = (u16*)SCREEN_BASE_BLOCK(MAP01),
		.src = (u16*)tetriminosMap,
		.pal = 2
	};
#endif //! _SDL
	int	nX = 0;
	int nY = 0;

	//! ミノの形状を取得する
	u16 uColor = 1;
	u16 uBits = 0;
	POINTS	nOps = {0,0};
	POINTS	size;
	size.x = uCurTet.nPos.x + TET_SQUARE_SIZE_X;
	size.y = uCurTet.nPos.y + TET_SQUARE_SIZE_Y;

	POINTS	nBase = {
		uCurTet.GetPosX(),
		uCurTet.GetPosY() - VERTOUTSIDE
	};
	POINTS	nPos = nBase;	//! ミノは上側の画面外から落ちてくるため、Y座標は-32からスタートする


	//! ミノの形と回転状態
	//! ※ ここで使われるのは uTetNextPrev である
	SetTetNextUpdate(&uTetNextPrev,&uTetNextPlace);
	uCurTet.SetOpsType(uTetNext[uTetNextPrev]);
	uCurTet.pOps = uCurTet.SetOps(uCurTet.nType,uCurTet.nRot);
	uBits = *uCurTet.pOps;

	//! ミノの形状をBG1で描画する
	uCurTet.SetColor( 2, NULL );

	uColor = GetCurrentTet();
char str[256] = "\0";
//sprintf(str, "DrawTetMove: X:%d,Y:%d,%d", uCurTet.nPos.x, uCurTet.nPos.y, /*uColor*/uCurTet.uColor.uTet );
//mgbalog(DEBUG, str);

/*
	uCurTet.SetColor( 6, NULL );
	for(nY = uCurTet.nPos.y; nY < size.y; nY++){
		for(nX = uCurTet.nPos.x; nX < size.x; nX++){
#ifdef _SDL
#else
				SetOneTile( &lpTblTet, nX, nY, uColor );
#endif //! _SDL
		}
	}
*/


	//! Ｘ: nX, nY は uCurTet のX,Y位置を指す(0-3)
	//! ◯: ここでは uTetSpace で計算する
/*
	for(nY = 0; nY < TET_SQUARE_SIZE_Y; nY++){
//		nOps.x = nBase.x;
		nPos.x = nBase.x;
		for(nX = 0; nX < TET_SQUARE_SIZE_X; nX++){
			if(uCurTet.GetOpsSqure(nY,nX) != 0) {
			}
		}
	}
*/

	//! 盤面

//	uTetSpace.SetTetSpace(nY, 0b1101111111);
//	uCurTet.nPos.x;

	nPos.y = uCurTet.nPos.y;	
	for(nY = 0;nY < TET_SQUARE_SIZE_Y;nY++) {
		nPos.x = uCurTet.nPos.x;
		for(nX = 0;nX < TET_SQUARE_SIZE_X;nX++) {
//				uTetSpace.SetTetSpace(nY, 0b1101111111);
			uTetSpace.GetTetSpaceBit(nPos.y,nPos.x);
				uTetSpace.uColor[nPos.y][nPos.x].uTet = uColor; 
#ifdef _SDL
#else
			SetOneTile( &lpTblTet, nPos.x, nPos.y, 3 );
#endif //! _SDL
			nPos.x++;
		}
		nPos.y++;
	}



//			if( uTetSpace.GetOps != )
//				uTetSpace.SetTetSpaceColor(nY,nX,uColor,NULL);
//				uCurTet.SetColor( nTet, NULL );

//sprintf(str, "*DrawTetMove: X:%d,Y:%d,%d", uCurTet.nPos.x, uCurTet.nPos.y, uCurTet.uColor.uTet );
//mgbalog(DEBUG, str);

/*
	for( nY = 0; nY < TET_SQUARE_SIZE_Y; nY++) {
		for( nX = 0; nX < TET_SQUARE_SIZE_X; nX++) {
			if( uCurTet.GetOpsSqure(nOps.y,nOps.x) != 0 ) {
//			if(	(uBits >> (15 - (nY * TET_SQUARE_SIZE_X + nX)) & 0x1) ) {


			}
//			nOps.x++;
			nPos.x++;
		}
//		nOps.y++;
		nPos.y++;
	}
*/
//sprintf(str, "---X:%d, nOps.x:%d, %d", nX, nOps.x, uBits);
//sprintf(str, "---");
//mgbalog(DEBUG, str);

}


/*!
 *  @fn
 *  @brief  ミノを描画する関数 - 動いているミノはスプライトで書く
 *  @note	
 *
 */
void CurrentGames::DrawTetSpt(void)
{
	//! TODO: スプライトの初期値関連の記述は InitTetSpt関数 に移動する
#ifdef _SDL
#else
	OAMRNG oamRngTet;
    oamRngTet.start = 12;   //! ミノのスプライトの開始番号
#endif //! _SDL

    //! nBaseX, nBaseY はスプライト値なので、nCurTetPos(座標(X:0から9))は、拡大(8倍)する
    //! ミノの基準X座標(左側X:0 →  9:右側X)
	POINTS	nBase = {
		80 + (uCurTet.GetPosX() * 8),
		((uCurTet.GetPosY() - VERTOUTSIDE) * 8)
	};
	POINTS	nPos = nBase;	//! ミノは上側の画面外から落ちてくるため、Y座標は-32からスタートする

	//! OAMへの配置だけに専念する
    //! ミノの形(X:4/Y:4)で書く
	int	nX, nY;
	int nSptCount = 0;

	POINTS	nSptBase;
	nSptBase = uCurTet.nPos;

	//! ミノの形状を取得する
	u16 uBits = 0;
	u16 nColor = 4;
	//! TODO: Sptは表示する色の番号を+1する
#ifdef _SDL
	nColor = 4 * tetpat[uCurTet.nTet.uColor].uColor;
#else
	nColor = oamRngTet.start + (4 * (uTetNext[uTetNextPrev]));
#endif //! _SDL

	//! ミノの形と回転状態
	//! ※ ここで使われるのは uTetNextPrev である
	SetTetNextUpdate(&uTetNextPrev,&uTetNextPlace);
	uCurTet.SetOpsType(uTetNext[uTetNextPrev]);
	uCurTet.pOps = uCurTet.SetOps(uCurTet.nType,uCurTet.nRot);
	uBits = *uCurTet.pOps;

//char str[256] = "\0";
//sprintf(str, "DrawTetSpt: %d,%d", nColor,uTetNext[uTetNextPrev] );
//mgbalog(DEBUG, str);

	//! ミノの形状をスプライトで描画する
	for( nY = 0; nY < TET_SQUARE_SIZE_Y; nY++) {
		nPos.x = nBase.x;
		for( nX = 0; nX < TET_SQUARE_SIZE_X; nX++) {
//			uBits = *uCurTet.pOps;
			if(	(uBits >> (15 - (nY * TET_SQUARE_SIZE_X + nX)) & 0x1) ) {
#ifdef _SDL
#else
				SetOAM_Disable( nColor + nSptCount, SPT_VISIBLE );
				SetOAM_Move( nColor + nSptCount, nPos.x, nPos.y );
#endif //! _SDL
				if( nSptCount == TET_SRT_MAX ) {
					break;
				}
				nSptCount++;
			}
			nPos.x += 8;
		}
		if( nSptCount == TET_SRT_MAX ){
			break;
		}
		nPos.y += 8;
	}

}


/*!
 *  @fn
 *  @brief  ミノを描画する関数 - ゲームの一時停止
 *
 */
void CurrentGames::DrawPause( void )
{
#ifdef _SDL
#else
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
#endif //! _SDL

}


