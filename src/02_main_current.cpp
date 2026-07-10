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


//const PSPTTET*nTet = (const PSPTTET*)&uTetShp[0];
extern const TETPTN tetpat[ 8 ];


//! --------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  状態テーブル - ゲーム中の処理
 *  @param
 *
 */
int CurrentGames::GameProc(void)
{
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
			UpdateFall();
			//!  - 落下タイプ(NES or Guidelines)
			//!		UpdateFall_*関数
			//!
			//!  - 現在動かしているミノの状態更新
			//!		UpdateTetSpt関数
			//!
			//!  - 現在落としているテトと既に配置されているテトの衝突判定
			//!		CheckFall関数
		}

		//! 画面にゲーム中のテトリミノを描画する・状態の変化処理を行う関数
		DrawTet();
//		DrawTetSpt();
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

	int n = 0;
#if 0
	n = rand() % 6;
#else
	//! デバッグモード
	n = 2;
#endif //!
	TetShape(n,0,0);

	for ( n = 0; n < 3; n++) {
		nNext[ n ] = 0;
	}

	nCurTetPos.x = TET_CUR_X;
	nCurTetPos.y = TET_CUR_Y;

	//! 表示範囲
	nDispRange = VERTOUTSIDE;  //! 表示範囲の開始位置(Y:5からスタートするため)

	//! ガイドラインスタイルの初期化
#ifdef _WIN32
#else
	gravity = fixTable[0];    //! 重力テーブル(fixGravityTable)のLv.1が初期値
	fallAccum = Fixed(0,0);  //! 落下量の蓄積を初期化
#endif //! _WIN32

	//! 最初のミノ作成
	InitTetSpt();
	InitTetField();

//	UpdateTetSpt();

	//! 初期化完了
	nReset = 0;
	return nReset;
}


/*!
 *  @fn
 *  @brief  スプライトの初期化
 *  @param
 *	@note	Reset関数から呼ばれる
 *
 */
void CurrentGames::InitTetSpt( void )
{
	//! 配列のリセット
	int n = 0;

#if 1
	sptTet.uX0_0;
#else
	for( n = 0; n < 4; n++ ) {
		sptTet.nBtm[ n ]   = -1;
		sptTet.nLeft[ n ]  = -1;
		sptTet.nRight[ n ] = -1;
	}
	sptTet.nLeftX    = -1;
	sptTet.nRightX   = -1;
	sptTet.nBest     = -1;
	sptTet.nBaseX    = -1;
	sptTet.nBaseY    = -1;
	sptTet.nEnabledX = -1;
	sptTet.nEnabledY = -1;
#endif
}


/*!
 *  @fn
 *  @brief  フィールドの初期化
 *  @param
 *	@note	Reset関数から呼ばれる
 *
 */
void CurrentGames::InitTetField( void )
{
	u16 n = 0;
	for( n = 0; n < 25; n++) {
		uTetSpace[n] = TET_FIELD;
	}
	for( n = 25; n < 28; n++) {
		uTetSpace[n] = TET_BTM;
	}

	//! Test
	{
		uTetSpace[0] = TET_FIELD;

		uTetSpace[9] = 0b1111111001100001;


		uTetSpace[23] = 0b1111111111111111;
		uTetSpace[24] = 0b1111111100000001;
		uTetSpace[25] = TET_BTM;	//! 底辺
	}
}


/*!
 *  @fn
 *  @brief  状態テーブル - テトリミノの自然落下
 *  @param  
 *
 */
void CurrentGames::UpdateFall(void)
{
	//! 落下可能 -  落下タイプ(NES or Guidelines)
	UpdateFall_NES();
//	UpdateFall_Guidelines();

	//! 現在動かしているミノの状態更新
	UpdateTetSpt();

	//! 現在落としているテトと既に配置されているテトの衝突判定
	CheckFall();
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
 *  @brief	(BG2)１行すべて揃った場所の削除
 *  @note   
 *
 */
void CurrentGames::UpdateLineFilled(void)
{
	u16 uMask = TET_FIELD_MASK;	//! 0x07FE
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
 *  @note   動かしているテトが既に盤面にあるテトで動かせなくなり
 *			次のテトを準備する時に UpdateNext関数を使う
 *
 */
void CurrentGames::UpdateNext(void /*s16 nAbsX, s16 nCheckY*/)
{
	//! 次のテトに変更
	u16 n = 0;
#if 0
	n = rand() % 6;
#else
	//! デバッグモード
	n = 2;
#endif //!
	pCurTetOps = TetShape(n,0,0);

	nCurTetPos.x = TET_CUR_X; //CNTPOS_X;
	nCurTetPos.y = TET_CUR_Y; //VERTOUTSIDE;

	//! ミノ(BG1側)の状態更新
	UpdateTetSpt();
}


/*!
 *	@fn
 *  @brief  TetShp関数 - ミノの形状パターンを返す関数
 *  @param	uIdx ... 形状パターン(uIdx)
 *	@param	uRot ... 回転index(0～3)
 *	@return	const u16 uTetShp ...
 *	@note	uIdx ... 0から6(0=I型、1=O型、2=S型、3=Z型、4=J型、5=L型、6=T型)
 *			uRot ... I型の場合、0から3
 *					 O型の場合、0のみ(複数のパターンが無い)
 *					 S型の場合、0から1(縦・横のみ)
 *					 Z型の場合、0から1(縦・横のみ)
 *					 J型の場合、0から3
 *					 L型の場合、0から3
 *					 T型の場合、0から3
 *
 */
const u16* CurrentGames::TetShape(u8 uIdx,u8 uRot,u8 uColor)
{
	u16 uRetIdx = 0;

	//! ミノの形状パターン
	u16 uBaseIdx = tetpat[uIdx].uBase;

	//! 回転(指定値がオーバーしていた時の処理も行う)
	u16 uRotIdx = (uRot % tetpat[uIdx].uRot);

#ifdef _WIN32
	uTetShp[uBaseIdx + uRotIdx];

	u16 uX;
	u16 uY;
	u16 uBit[4] = {1,2,4,8};

	for(uY = 0; uY < TET_SQUARE_SIZE_Y; uY++) {
		uSptTet[uY] = 0;
		for(uX = 0; uX < TET_SQUARE_SIZE_X; uX++) {
			//! nY=0 で 15,14,13,12 を参照
			//! nY=1 で 11,10, 9, 8 を参照
			//! nY=2 で  7, 6, 5, 4 を参照
			//! nY=3 で  3, 2, 1, 0 を参照
			if((uTetShp[uBaseIdx + uRotIdx] >> ((15 - uY * TET_SQUARE_SIZE_X) - uX)) & 0x1){
				//! 
//				OutputDebugString(_T("■"));
				uSptTet[uY] += uBit[uX];
			}
			else {
//				OutputDebugString(_T("□"));
			}
		}
//		OutputDebugString(_T("\n"));
	}
//	OutputDebugString(_T("---\n"));

/*
	sptTet.uX0_0 = 0;
	sptTet.uX0_1 = 0;
	sptTet.uX0_2 = 0;
	sptTet.uX0_3 = 0;
	sptTet.uX1_0 = 0;
	sptTet.uX1_1 = 0;
	sptTet.uX1_2 = 0;
	sptTet.uX1_3 = 0;
	sptTet.uX2_0 = 0;
	sptTet.uX2_1 = 0;
	sptTet.uX2_2 = 0;
	sptTet.uX2_3 = 0;
	sptTet.uX3_0 = 0;
	sptTet.uX3_1 = 0;
	sptTet.uX3_2 = 0;
	sptTet.uX3_3 = 0;
*/
#endif
	return &uTetShp[uBaseIdx + uRotIdx];
}


/*!
 *  @fn
 *  @brief  TetLine関数(結果は、uSptTet[] に格納される)
 *	@return	const u16* ... 現在動いているミノ(左上が原点)
 *	@note	現在の形状。
 *			u16の16ビットから、4x4の配列に
 *
 */
void CurrentGames::TetLine(void)
{
	int nX = 0;
	int nY = 0;

	nCurTetPos.y;
	//! 動くミノの基準位置(左上)
	if((-4 > nCurTetPos.x) || (nCurTetPos.x < 14)) {
		nX = nX;
	}

}


/*!
 *  @fn
 *  @brief  (Spt)現在動いているミノの設定・場所
 *	@return	int ... 0
 *	@note	現在の形状はここの関数で作成して
 *			形状は、uTetShp[] から直接選ぶ
 *			SPTTET構造体(nBtm、nLeftX、nRightX、nBest)にコピーする
 *
 */
int CurrentGames::UpdateTetSpt(void)
{
//	int nRes = -1;

	//! (Spt)スプライトの位置(4x4の左上)
	u16 nBaseX = 80 + (nCurTetPos.x * 8);
	u16 nBaseY = ((nCurTetPos.y - VERTOUTSIDE) * 8);

	int nX = 0;
	int nY = 0;
	u16 uPosX = nBaseX;
	u16 uPosY = nBaseY;		//! ミノは上側の画面外から落ちてくるため、Y座標は-32からスタートする
	int nBit = 0;
	int nSpt = 0;
	int nValue = -1;		//! -1 ... 位置列全てで空白になる可能がある

#if 1
//const PSPTTET*nTet = (const PSPTTET*)&uTetShp[0];
//	const u16* pCurTetOps = TetShape(1, 1, 0);
//	pCurTetOps = TetShape(1,1,0);

	s16 nMove = nCurTetPos.y + 1;
	int nHit = 0;
	for(nY = 0; nY < TET_SQUARE_SIZE_Y; nY++) {
		nHit = MoveChecking(nCurTetPos.x,nCurTetPos.y + 1);
		if(nHit != 0){
			break;
		}
		nMove++;
	}

//	uTetSpace[]
#else
	//! ミノの形を uTetShp[nCurTetOps.uBase] から形成する
	//! nBtm  ... X:0 から X:3 までの深い位置
	//! nBest ... 最も深い位置を見つける

	sptTet.nBaseY = -1;
	for(nY = 0; nY < TET_SQUARE_SIZE_Y; nY++) {
		for(nX = 0; nX < TET_SQUARE_SIZE_X; nX++) {
			//! nBit は lpTetPtn->uBase を参照している
			//!  nY=0 で 15,14,13,12 を参照
			//!  nY=1 で 11,10, 9, 8 を参照
			//!  nY=2 で  7, 6, 5, 4 を参照
			//!  nY=3 で  3, 2, 1, 0 を参照
			nValue = -1;
			nBit = (uTetShp[nCurTetOps.uBase] >> ((15 - nY * TET_SQUARE_SIZE_X) - nX)) & 0x1;
			//! 1. 壁(ミノ)を見つけた
			if(nBit != 0){
				nValue = 1;
				if( sptTet.nBaseY == -1 ) {
					sptTet.nBaseY = nY;
				}

				//! 左側
				if(sptTet.nLeftX == -1 || nX < sptTet.nLeftX){
					sptTet.nLeftX = nX;
				}
				//! 右側
				if(sptTet.nRightX == -1 || nX > sptTet.nRightX){
					sptTet.nRightX = nX;
				}

				if(nSpt == TET_SRT_MAX) {
					break;
				}
				nSpt++;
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
					sptTet.nEnabledY = (sptTet.nBtm[nX] + 1) - sptTet.nBaseY;
				}
//				uPosX += 8;
			}
			
		}
		if(nSpt == TET_SRT_MAX) {
			break;
		}
		uPosY += 8;
	}

	//! 左値・右値
	for(nX = 0; nX < TET_SQUARE_SIZE_X; nX++){
		if(sptTet.nBtm[nX] != -1){
			//! 列の任意の場所が "nBit=1" になっている
			sptTet.nLeftX = nX;
			break;
		}
	}
	for(nY = 0; nY < TET_SQUARE_SIZE_Y; nY++){
		//! 行
		sptTet.nLeft[nY] = -1;
		for(nX = 0;nX < TET_SQUARE_SIZE_X;nX++){
			nBit = (uTetShp[nCurTetOps.uBase] >> ((15 - nY * TET_SQUARE_SIZE_X) - nX)) & 0x1;
			if(nBit != 0 ){
				sptTet.nLeft[nY] = nX;
				break;
			}
		}
	}

	for(nX = (TET_SQUARE_SIZE_X - 1); nX >= 0; nX--){
		if(sptTet.nBtm[nX] != -1){
			//! 列の任意の場所が "nBit=1" になっている
			sptTet.nRightX = nX;
			break;
		}
	}
	for(nY = 0; nY < TET_SQUARE_SIZE_Y; nY++){
		//! 行
		sptTet.nRight[nY] = -1;
		for(nX = (TET_SQUARE_SIZE_X - 1); nX >= 0; nX--){
			nBit = (uTetShp[nCurTetOps.uBase] >> ((15 - nY * TET_SQUARE_SIZE_X) - nX)) & 0x1;
			if(nBit != 0){
				sptTet.nRight[nY] = nX;
				break;
			}
		}
	}
#endif

/*
	int nL = 0;
	for( nX = 0; nX < TET_SQUARE_SIZE_X; nX++) {
		if( nX == -1 ){
			continue;
		}
		else {
			if(sptTet.nLeft[nX] > sptTet.nLeftX){
				sptTet.nLeftX = sptTet.nBtm[nX];
			}
		}
	}
//	nCurTetDiff.x = sptTet.nLeftX;
//	nCurTetPos.x = - sptTet.nLeftX;
*/
#if 0
	sptTet.nBaseX = sptTet.nLeftX;
//	sptTet.nBaseY;
	sptTet.nEnabledX = sptTet.nRightX - (sptTet.nLeftX - 1);
//	sptTet.nEnabledY;

	//! 全くノミが無い行・列の分を排除した位置
	nCurTetPos.x = -(sptTet.nBaseX);
//	nCurTetPos.y = sptTet.nBaseY;
#endif //! 
	return 0; // nRes;
}


/*!
 *  @fn
 *  @brief  ミノの衝突判定
 *  @param
 *	@return	
 *	@note	操作しているミノとその下に既に盤面側ミノがあるかの判定。
 *			ミノの左右判定はここではやらない。
 *
 */
int CurrentGames::CheckFall(void)
{
	//! nCurTetPos.x は、相対値(今操作しているミノの左上)
	//! これに対して currentGames.uTetSpace が絶対値なる
	//! SptTet.nBtm は 各列の最低位置
	//! 例)
	//!               □□□□
	//!               □■■□
	//!               ■■□□
	//!               □□□□
	//! SptTet.nBtm : 2,2,1,-1

	s16 nAbsX = -1;
	s16 nBitX = 0;
	s16 nBitY = 0;
	s16 nCheckY = 0;

	s16 nX = nCurTetPos.x;
	s16 nY = nCurTetPos.y;
	u16 nBitValue = 0;

#if 1
	sptTet.uX0_0;
#else
	//! X(横)判定
	for( nBitX = 0; nBitX < TET_SQUARE_SIZE_X; nBitX++){
		//! その列にブロックがない場合はチェック不要
		if(sptTet.nBtm[nBitX] == -1) {
			continue;
		}

		//! 1. 操作中ミノの各列の「底」にあたる絶対座標を計算
		nAbsX = nX + nBitX;

		//! 2. 1マス下を調べる
		nCheckY = nY + sptTet.nBtm[nBitX] + 0;

/*
		//! 盤面の範囲外（画面外の上など）ならチェックをスキップ
		if(nCheckY < 0 || nCheckY >= 25) {
			continue;
		}
*/
		//! 4. 1マス下の盤面(uTetSpace)のビットを取り出す
		// Bit10がX=0なので、(10 - nAbsX) 分だけ右シフトする
		nBitValue = (uTetSpace[nCheckY] >> (10 - nAbsX)) & 0x1;
//		SetTileASCII( &lpTblDebug, "0" );

		//! 5. もし1マス下に既にブロック(または底辺 = Y:25)があれば衝突
		if(nBitValue == 1){
			//! 一つでも衝突があれば、全体として衝突とみなす
//			SetTileASCII( &lpTblDebug, "1" );
			break;
		}
	}
#endif

	if(nBitValue == 0 ){
		//! Y(縦)判定
		//! 各行の左側・右側の外側のチェック
		for(nBitY = 0; nBitY < TET_SQUARE_SIZE_Y; nBitY++){
			//! ★ TODO: Sptの各行の外側(左・右両方)をチェック
			//! uTetSpace[] と nCurTetPos と sptTet を使う
		}
		//! ★ TODO: Sptの各行の外側(左・右両方)をチェック
		//! uTetSpace[] と nCurTetPos と sptTet を使う
/*
		//! (メモ)有効範囲を設定するという考え方で進める
		s16 n;
		s16 nSideL, nSideR;
/*
		nSideL = 0;
		for( n = 0; n < TET_SQUARE_SIZE_Y; n++){
			if( (sptTet.nLeft[n] != -1) ){
				nSideL = sptTet.nLeft[n];
			}
		}
		nSideR = TET_SQUARE_SIZE_Y - 1;
*/



/*
		for(nBitY = 0; nBitY < TET_SQUARE_SIZE_Y; nBitY++){
			nCurTetPos.x - sptTet.nLeft[nBitY];
			nCurTetPos.y + nBitY;
		}
*/
	}

	//! 4. 衝突しているかどうかの判定
	if( nBitValue == 1 ){

		//! ミノの移動猶予判定
		if(CanMoveDown() == 0) {
			//! 移動猶予がない場合は、テトを盤面に固定する処理を行う

			//! 盤面側(BG1)にテトを書き込む
			UpdateLineFilled();

			//! KeyCheckingNextの開発に邪魔
#if 0
			//! 次のテトに変更
			UpdateNext();
#endif //! 一時的の無効
		}
		else {
			//! 移動猶予がある場合は、テトを動かす事ができる
		}
	}
	return 0;
}


/*!
 *  @fn
 *  @brief  ミノの移動猶予判定
 *
 */
int CurrentGames::CanMoveDown( void )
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

        // 1. 画面外チェック
        if (newY >= FIELD_HEIGHT) {
            return 0;
        }

        // 2. フィールド衝突チェック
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
void CurrentGames::KeyHorizon(s16 uIsLR)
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
				KeyCheckingNext(KEY_LEFT);
			}

			if(nDir == KEY_RIGHT) {
				KeyCheckingNext(KEY_RIGHT);
			}
		}
	}
}


/*!
 *  @fn
 *  @brief  左右キーを操作した時の処理
 *	@note	KeyHorizon関数から呼ばれる
 *
 */
void CurrentGames::KeyCheckingNext(s16 uIsLR)
{
	s16 nShf = 0;
	int nX = 0;
	int nY = 0;
	int nHit = 0;
	u16 uMask = 0;
	u16 uSpc = 0;
	s16 nBaseY = 0;

	//! uTetSpace[] と nCurTetPos を使って
	//! 左右の移動が可能かどうかを判定する
//	TetLine();

	nCurTetPos.y;
	//! 動くミノの基準位置(左上)
	//! 処理の流れ
	//! 1. pCurTetOps(u16) から 4列ごと形に変換する
	//! 2, BG1側の盤面の状態を取得する
	//! 3. 壁との判定を行う
	//! 4. 左右の移動が可能かどうかを判定する

	if(uIsLR == KEY_LEFT) {
		//! 左側
		//! BG1側とSPT側の衝突判定
		nShf = nCurTetPos.x - 1;
//		nShf -= 1;
		MoveChecking(nShf,nCurTetPos.y);
		if(-4 < nCurTetPos.x) {
			nCurTetPos.x--;
		}
	}
	else if(uIsLR == KEY_RIGHT) {
		//! 右側
		//! BG1側とSPT側の衝突判定
		nShf = nCurTetPos.x + 1;
//		nShf += 1;
		MoveChecking(nShf,nCurTetPos.y);
		if(nCurTetPos.x < 9) {
			nCurTetPos.x++;
		}
	}
}


/*!
 *  @fn
 *  @brief  左右キーを操作した時の処理(共通処理)
 *	@param  uIsLR ... 左右の方向(左=-1、右=1)
 *	@param  uBottom ... 下方向のチェック(0=下方向のチェックなし、1=下方向のチェックあり)
 *	@return	int ... 衝突しているかどうか(0=衝突なし、1=衝突あり)
 *	@note	KeyCheckingNext関数・xxx関数から呼ばれる(共通処理)
 *
 */
int CurrentGames::MoveChecking(s16 uIsLR,s16 uBottom)
{
	int nX = 0;
	int nY = 0;
	int nRet = 0;
	int nHitX = 0;
	int nHitY = 0;
	u16 uMask = 0;
	u16 uSpc = 0;
	TCHAR buffer[256];

	uMask = 0b0000011111111110;
	for(nY = 0; nY < TET_SQUARE_SIZE_Y; nY++) {
		_stprintf(buffer,_T("Y %d("),nHitY);
		OutputDebugString(buffer);
		//! 
		uSptTet[nY];
		for(nX = 0; nX < TET_SQUARE_SIZE_X; nX++) {
			//! マスク値(0b0000011111111110 / 0x0x07FE)
			uSpc = uTetSpace[nCurTetPos.y + nY + uBottom] & uMask;
			nHitX = uSpc & (nCurTetPos.x << (10 + 1 - nX + uIsLR));
			nHitY = nCurTetPos.y + nY + uBottom;
			if( (nHitX != 0)&&(nHitY != 0)) {
				//! 衝突している
				nRet = 1;
				_stprintf(buffer,_T("nHit!!:X %d,Y %d\n"),nHitX,nHitY);
				OutputDebugString(buffer);
				break;
			}
			else {
				_stprintf(buffer,_T("X %d,"),nHitX);
				OutputDebugString(buffer);
			}
		}
		OutputDebugString(_T(")\n---\n"));
	}
	return nRet;
}


/*!
 *  @fn
 *  @brief  キーの操作 - メイン
 *	@note	GameProc関数から呼ばれる
 *
 */
void CurrentGames::KeyMainGame(void)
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

	//! 現在持っているミノ
//	u16 uCurTet = nCurTetOps;

	//! ゲーム中・一時停止の切り替え
#ifdef _WIN32
	u16 key = 0xFFFF; // 初期化

//	OutputDebugString(_T("* "));
	if(GetAsyncKeyState(',') < 0) {
		//! Aボタン
		key &= ~(1 << 0);
//			OutputDebugString(_T("A"));
	}
	if(GetAsyncKeyState('.') < 0) {
		//! Bボタン
		key &= ~(1 << 1);
//			OutputDebugString(_T("B"));
	}

	if(GetAsyncKeyState(VK_SPACE) < 0) {
		//! SELECT
		key &= ~(1 << 2);
//			OutputDebugString(_T("<Sel>"));
	}
	if(GetAsyncKeyState(VK_RETURN) < 0) {
		//! START
		key &= ~(1 << 3);
//		OutputDebugString(_T("<Start>"));
	}

	if(GetAsyncKeyState(VK_RIGHT) < 0) {
		//! 右方向キー
		key &= ~(1 << 4);
//		OutputDebugString(_T("→"));
	}
	if(GetAsyncKeyState(VK_LEFT) < 0) {
		//! 左方向キー
		key &= ~(1 << 5);
//		OutputDebugString(_T("←"));
	}
	if(GetAsyncKeyState(VK_UP) < 0) {
		//! 上方向キー
		key &= ~(1 << 6);
//		OutputDebugString(_T("↑"));
	}
	if(GetAsyncKeyState(VK_DOWN) < 0) {
		//! 下方向キー
		key &= ~(1 << 7);
//		OutputDebugString(_T("↓"));
	}

	if(GetAsyncKeyState('O') < 0) {
		//! Rボタン
		key &= ~(1 << 8);
//		OutputDebugString(_T("R"));
	}
	if(GetAsyncKeyState('P') < 0) {
		//! Lボタン	
		key &= ~(1 << 9);
//		OutputDebugString(_T("L"));
	}
//	OutputDebugString(_T("\n"));

	uKeyDowns = key;
	uKeyDowns = ~uKeyDowns;

#endif //! _WIN32
	if(uKeyDowns & (KEY_SELECT | KEY_START)){
		DrawPause();
	}

	if(nPause == 0){
		//! ミノの回転と移動の処理
		if(uKeyDowns & (KEY_A | KEY_B | KEY_RIGHT | KEY_LEFT)){
			UpdateTetSpt();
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
			KeyHorizon( KEY_LEFT);	//! 左に移動
		}
		if(uKeyDowns & (KEY_RIGHT/*16*/)){
			KeyHorizon( KEY_RIGHT);	//! 右に移動
//			KeyHoraizon( uKeyDowns );	//! 左・右に移動
		}

		if(uKeyDowns & KEY_DOWN){
			//! ソフトドロップ(速く落とす)
		}
		if(uKeyDowns & KEY_UP){
			//! ハードドロップ(一瞬で落とす)
		}
	}
}


/*!
 *  @fn
 *  @brief  画面にゲーム中のミノを描画する・状態の変化処理を行う関数
 *
 */
void CurrentGames::DrawTet(void)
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

	//! ミノの配置可能範囲を、uTetSpace[ 6 ] から uTetSpace[ 25 ] とする
	u16 nX, nY;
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
 *  @brief  ミノを描画する関数 - 動いているミノはスプライトで書く
 *
 */
void CurrentGames::DrawTetSpt(void)
{
#ifdef _WIN32
#else
    OAMRNG oamRngTet;
    oamRngTet.start = 12;   //! テトリミノのスプライトの開始番号
#endif //! _WIN32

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

    //! nBaseX, nBaseY はスプライト値なので、nCurTetPos(座標(X:0から9))は、拡大(8倍)する
    //! ミノの基準X座標(左側X:0 →  9:右側X)
    u16 nBaseX = 80 + (nCurTetPos.x * 8);
    //! ミノの基準Y座標(上側Y:0 ↓ 19:下側) / 画面外あり(上側に5行分、下側に1行分)
    u16 nBaseY = ((nCurTetPos.y - VERTOUTSIDE) * 8);
//	u16 nBaseY = ((nCurTetPos.y - 2) * 8);

	u16 nPosX = nBaseX;
    u16 nPosY = nBaseY;		//! ミノは上側の画面外から落ちてくるため、Y座標は-32からスタートする

	//! nCurTetOps = tetpat[8] を参照
//	u16 uBaseTet = nCurTetOps.uBase;
#ifdef _WIN32
#else
	u16 nColor = oamRngTet.start + (4 * tetpat[ nCurTetOps.uColor ].uColor);
#endif //! _WIN32
/*
	//! OAMへの配置だけに専念する
    //! ミノの形(X:4/Y:4)で書く
	int nX = 0;
	int nY = 0;
	int nBit = 0;
	int nSpt = 0;

	for( nY = 0; nY < TET_SQUARE_SIZE_Y; nY++) {
		nPosX = nBaseX;
		for( nX = 0; nX < TET_SQUARE_SIZE_X; nX++) {
			nBit = (uTetShp[nCurTetOps.uBase] >> ((15 - nY * TET_SQUARE_SIZE_X) - nX)) & 0x1;
			if( nBit != 0 ){
#ifdef _WIN32
#else
				SetOAM_Disable( nColor + nSpt, SPT_VISIBLE );
				SetOAM_Move( nColor + nSpt, nPosX, nPosY );
#endif //! _WIN@!
				if( nSpt == TET_SRT_MAX ) {
					break;
				}
				nSpt++;
			}
			nPosX += 8;
		}
		if( nSpt == TET_SRT_MAX ) break;
		nPosY += 8;
	}
*/
}


/*!
 *  @fn
 *  @brief  テトリミノを描画する関数 - ゲームの一時停止
 *
 */
void CurrentGames::DrawPause( void )
{
#ifdef _WIN32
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
#endif //! _WIN32

}


