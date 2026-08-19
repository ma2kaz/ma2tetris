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

			if( UpdateFall() != 0 ) {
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
			
			//! 消去する行
			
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
	uCurTet.SetOps(n,1);

	for ( n = 0; n < 3; n++) {
		nNext[ n ] = 0;
	}

	uCurTet.nPos.x = TET_CUR_X;
	uCurTet.nPos.y = TET_CUR_Y;

	//! 表示範囲
	nDispRange = VERTOUTSIDE;  //! 表示範囲の開始位置(Y:4からスタートするため)

	//! ガイドラインスタイルの初期化
#ifdef _WIN32
#else
	gravity = fixTable[0];    //! 重力テーブル(fixGravityTable)のLv.1が初期値
	fallAccum = Fixed(0,0);  //! 落下量の蓄積を初期化
#endif //! _WIN32

	//! 最初のミノ作成
	InitTetSpt();
	InitTetField();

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

	uTetSpace.Initialization();
	for(n = 0; n < 24; n++) {
		uTetSpace.SetTetSpace( n, 0 );
	}
	for(n = 24; n < TET_SPACE_MAX; n++) {
		uTetSpace.SetTetSpace( n, 0xffff );
	}
	//! Test
	{
		uTetSpace.SetTetSpace(0, 0);
		uTetSpace.SetTetSpace(1, 0);
		uTetSpace.SetTetSpace(2, 0);
		uTetSpace.SetTetSpace(3, 0);

		uTetSpace.SetTetSpace(4, 0b0000000000);
		uTetSpace.SetTetSpace(5, 0b0000000000);
		uTetSpace.SetTetSpace(6, 0b0000111111);
		uTetSpace.SetTetSpace(7, 0b1000011111);
		uTetSpace.SetTetSpace(8, 0b0000111111);

		uTetSpace.SetTetSpace(9, 0b0000000000);

		uTetSpace.SetTetSpace(20,0b1101111111);
		uTetSpace.SetTetSpace(21,0b1101111111);
		uTetSpace.SetTetSpace(22,0b0000111111);
		uTetSpace.SetTetSpace(23,0b1101111111);

		uTetSpace.SetTetSpace(24,0xffff);	//! 底辺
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
	// TODO: uCurTet.CheckSptTet と CheckFall を使った処理を共通化する
	//! 現在動かしているミノの状態更新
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


/*!
 *  @fn
 *  @brief	(BG2)１行すべて揃った場所の削除
 *  @note   
 *
 */
#if 0
void CurrentGames::UpdateLineFilled(void)
{
	u16 uMask = TET_FIELD_MASK;
	u16 uNewData = 0;

	s16 nReadLine = 0;
	s16 nWriteLine = 23;

	//! 下から上へ調べる
	for(nReadLine = 23; nReadLine >= 0; nReadLine--) {

		u16 uData = uTetSpace.GetTetSpaceBitAll(nReadLine);

		//! 行が埋まっていたら読み飛ばす
		if(uData == uMask) {
			continue;
		}

		//! 消去されない行を下へ詰める
		uTetSpace.SetTetSpaceAll(nWriteLine,uData);

		nWriteLine--;
	}

	//! 残った上側を空にする
	while(nWriteLine >= 0) {
		uTetSpace.SetTetSpaceAll(nWriteLine,uNewData);
		nWriteLine--;
	}
}
#else
/*!
 *	@note	行が埋まった場合の処理を、リンクリストを使って実装する
 *			uSpace は、最初に連結順を別の配列で準備する必要がある
 *
 */
void CurrentGames::UpdateLineFilled(void)
#if 1	//! ENABLED_NODE	0
{
	TCHAR buffer[256];


	_stprintf_s(buffer,_T(">> %d\n"),uTetSpace.uSpace[23].uTet);
	OutputDebugString(buffer);

#if NODE_PREV
	uTetSpace.uSpace[23].prev;
	//! 前の行とつなぐ
	if(uTetSpace.uSpace[23].prev != NULL) {
		uTetSpace.uSpace[23].prev->next = uTetSpace.uSpace[23].next;
	}
	//! 次の行とつなぐ
	if(uTetSpace.uSpace[23].next != NULL) {
		uTetSpace.uSpace[23].next->prev = uTetSpace.uSpace[23].prev;
	}

	//! 先頭行に移動する例
	{
		// 変更前の先頭行の前(0)に挿入する(結果: 新しい先頭行 -> 0)
		uTetSpace.uSpace[23].prev = NULL;
		// 変更前の先頭行(0)の次と連結する(結果: 新しい先頭行 -> 0)
		uTetSpace.uSpace[23].next = &uTetSpace.uSpace[0];

		// 変更前の先頭行(0)の前を新しい先頭行にする(結果: 新しい先頭行 -> 0)
		uTetSpace.uSpace[0].prev = &uTetSpace.uSpace[23];	// 先頭行の前に挿入する

		// 変更後の先頭行に新しい値を設定する
		uTetSpace.uSpace[23].uTet = 0xffff; //TET_FIELD;
	}
#else
	//! Test : 一方方向の連結リストでテスト
#endif	//! NODE_PREV

//	while() {
//	}
}
#else
{
	u16 uMask = TET_FIELD_MASK;
	u16 uNewData = 0;
	s16 nReadLine = 0;
	s16 nWriteLine = 23;
	//! 下から上へ調べる
	for(nReadLine = 23; nReadLine >= 0; nReadLine--) {
		u16 uData = uTetSpace.GetTetSpaceBitAll(nReadLine);
		//! 行が埋まっていたら読み飛ばす
		if(uData == uMask) {
			continue;
		}
		//! 消去されない行を下へ詰める
		uTetSpace.SetTetSpaceAll(nWriteLine,uData);
		nWriteLine--;
	}
	//! 残った上側を空にする
	while(nWriteLine >= 0) {
		uTetSpace.SetTetSpaceAll(nWriteLine,uNewData);
		nWriteLine--;
	}
}
#endif //! ENABLED_NODE

/*
void CurrentGames::UpdateLineFilled(void)
{
	u16 uMask = TET_FIELD_MASK;	//! 0x07FE
	u16 uNewData = 0x0;			//! 書き込むデータ(消去時はすべて0)
	u16 uTargetBits = 0;		//! 盤面の10ビットだけを抽出した値
	s16 nLine = 23;
	s16 nTetLine = -1;			//! 盤面で消去する行の番号(-1の場合は無効)
	int n = 0;

	TCHAR buffer[256];
	while(nLine > 4) {
		_stprintf_s(buffer,_T("nLine:%d\n"),nLine);
		OutputDebugString(buffer);
		if(uTetSpace.GetTetSpaceBitAll(nLine) == TET_FIELD_MASK){
			//! 一行全て埋まっている
			uTetSpace.uSpace[nLine] = uTetSpace.uSpace[nLine - 1];
			n++;
		}

		if(n > 0) {
			uTetSpace.uSpace[nLine] = uTetSpace.uSpace[nLine - 1];
		}
		nLine--;
	}


}
*/

/*
{
	u16 uMask = TET_FIELD_MASK;	//! 0x07FE
	u16 uNewData = 0x0;			//! 書き込むデータ(消去時はすべて0)
	u16 uTargetBits = 0;		//! 盤面の10ビットだけを抽出した値
	s16 nLine = 0;

	//! 盤面で消去する行の番号(-1の場合は無効)
	int n = 0;
	s16 nTetLine[4] = {
		-1,-1,-1,-1
	};

	//! 消去する行を特定する
	for(nLine = 24; nLine >= 0; nLine--){
		//! 10ビットすべてにブロックがある（＝マスク値と同じ）か判定
		if(n > 3) {
			break;
		}
		if(uTetSpace.GetTetSpaceBitAll(nLine) == TET_FIELD_MASK){
			//! 一行全て埋まっている
			//! その行の10ビットだけを uNewData (0x0) に書き換える
			uTetSpace.SetTetSpaceAll(nLine,uNewData);

			nTetLine[n] = nLine;
			n++;
		}
	}


	//! 消去する行を処理する
	int nDel = 0;
	u16 uData = 0;
	while( != -1 ) {
		// 繰り返したい処理
	}


	for(n = 0; n < 4; n++) {
		if(nTetLine[n] == -1) {
			break;
		}
		nDel = nTetLine[n];

		// nDelより上を1行ずつ下へ
		for(nLine = nDel; nLine > 0; nLine--) {
			// Y=nLine-1 のデータを取得
			uData = uTetSpace.GetTetSpaceBitAll(nLine - 1);

			// Y=nLine にコピー
			uTetSpace.SetTetSpaceAll(nLine,uData);
		}
		// 一番上を空にする
		uTetSpace.SetTetSpaceAll(0,0);
	}

}
*/
#endif

/*!
 *  @fn
 *  @brief	盤面側(BG1)にテトを書き込む
 *  @note   UpdateNext関数の前に呼び出す
 *
 */
void CurrentGames::UpdateConfirm(void)
{

	uCurTet.ToTetSpace(uTetSpace);

/*
	//! 盤面側(BG1)にテトを書き込む
	UpdateLineFilled();
	//! 次のテトに変更
	UpdateNext();
*/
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
//	uCurTet.pOps = uCurTet.SetOps(n,0);
	uCurTet.pOps = uCurTet.SetOps(n,1);
//	uCurTet.nTet.uBase = 0;

	uCurTet.nPos.x = TET_CUR_X; //CNTPOS_X;
	uCurTet.nPos.y = TET_CUR_Y; //VERTOUTSIDE;

	//! ミノ(BG1側)の状態更新
//	UpdateFall();
}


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
	//! ミノの移動猶予判定
	if(CanMoveDown() == 0) {
		//! 移動猶予がない場合は、テトを盤面に固定する処理を行う
		UpdateConfirm();

		//! 盤面側(BG1)にテトを書き込む
		UpdateLineFilled();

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
	if(nPause == 0){
		//! 操作の感度を調整する
		if(nSensitivityCount > (nSensitivity + 1)){
			nSensitivityCount = 0;

			//! ミノの回転と移動の処理
			if(uKeyDowns & (KEY_A | KEY_B | KEY_RIGHT | KEY_LEFT)){
				nRes = UpdateFall();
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

			// TODO: uCurTet.CheckSptTet と CheckFall を使った処理を共通化する
			if(uKeyDowns & KEY_DOWN){
				//! ソフトドロップ(速く落とす)
				KeyDirectional(0, 1);
			}
			if(uKeyDowns & KEY_UP){
				//! ハードドロップ(一瞬で落とす)
				KeyDirectional(0,-1);
			}
		}
		nSensitivityCount++;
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

#ifdef _WIN32
#else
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
#endif //! _WIN32

	//! 移動フラグが立っていたら座標を更新
	if(uShouldMove != 0){
		//! 判定は 左右と上下で別に行う
		if(uCurTet.CheckSptTet(uTetSpace,uIsLR,0,0) != 0) {
			//! 衝突あり
			// TODO: uCurTet.CheckSptTet と CheckFall を使った処理を共通化する
			return 1;
		}
		else {
			uCurTet.nPos.x += uIsLR;
		}
	}

	if(uShouldMove != 0){
		if(uCurTet.CheckSptTet(uTetSpace,0,uIsUB,0) != 0) {
			//! 衝突あり
			// TODO: uCurTet.CheckSptTet と CheckFall を使った処理を共通化する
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
			// TODO: uCurTet.CheckSptTet と CheckFall を使った処理を共通化する
			return uIsCW;
		}
	}
	else if(uIsCW == -1) {
		//! 逆周り(KEY_B)
		if(uCurTet.CheckSptTet(uTetSpace,0,0,1) != 0) {
			//! 衝突あり
			// TODO: uCurTet.CheckSptTet と CheckFall を使った処理を共通化する
			return uIsCW;
		}

	}
	return uIsCW;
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

	//! ミノの配置可能範囲を、uTetSpace[ 4 ] から uTetSpace[ 23 ] とする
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

	//! ミノの配置可能範囲を、uTetSpace[ 4 ] から uTetSpace[ 23 ] とする
	u16 nX, nY;
	for(nY = 0; nY < 20; nY++){
		for(nX = 0; nX < 10; nX++){
#ifdef _WIN32
			if(	uTetSpace.GetTetSpaceBit(nY + VERTOUTSIDE,nX) != 0 ){
				//! 塗りつぶしのタイルを配置する

			}
			else {
				//! 空きのタイルを配置する

			}
#else
			if(uTetSpace.GetTetSpaceBit(nY + VERTOUTSIDE,nX) != 0){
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
    u16 nBaseX = 80 + (uCurTet.GetPosX() * 8);
    //! ミノの基準Y座標(上側Y:0 ↓ 19:下側) / 画面外あり(上側に5行分、下側に1行分)
    u16 nBaseY = ((uCurTet.GetPosY() - VERTOUTSIDE) * 8);
//	u16 nBaseY = ((uCurTet.GetPosY() - 2) * 8);

	u16 nPosX = nBaseX;
    u16 nPosY = nBaseY;		//! ミノは上側の画面外から落ちてくるため、Y座標は-32からスタートする

	//! nCurTetOps = tetpat[8] を参照
//	u16 uBaseTet = nCurTetOps.uBase;
#ifdef _WIN32
#else
//	u16 nColor = oamRngTet.start + (4 * tetpat[ nCurTetOps.uColor ].uColor);
//	pCurTetOps;
#endif //! _WIN/32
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


