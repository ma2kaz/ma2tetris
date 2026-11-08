/*!
 *  @file   tetspace.h
 *	@brief  tetspace source file.
 *	@author ma2
 *  @date   2026-07-18
 *
 */


#ifdef _WIN32
//#define _CRT_SECURE_NO_WARNINGS
//#include <windows.h>
#include <stdio.h>
#include <tchar.h>
#include "debug.h"
#include "tetriminos_date.h"
#else
#include "ma2tetris.h"
#include "fixed.h"
#endif //! _WIN32
#include "common.h"
#include "tetspace.h"


//! nY=0 で 15,14,13,12 を参照
//! nY=1 で 11,10, 9, 8 を参照
//! nY=2 で  7, 6, 5, 4 を参照
//! nY=3 で  3, 2, 1, 0 を参照
u16 uBit[4] = {
	15,11,7,3
};




 /*!
  *  @fn
  *  @brief  ミノの盤面・底辺の初期化
  *
  */
void TETSPACE::Initialization(void)
{
#ifdef ENABLED_NODE
	TCHAR buffer[256];

	//! Nodeの初期化
	u16 n = 0;
	//! Test : 一方方向の連結リストでテスト
	for(n = 0; n < 24; n++) {
		uSpace[n].prev = (0 < n)  ? &uSpace[n - 1] : NULL;

		//! ノード有効なのは 0 - 23(23番目のnextはNULLにする)
		uSpace[n].next = (n < 23) ? &uSpace[n + 1] : NULL;
		if(n < 24){
			uSpace[n].uTet = TET_FIELD;
		}
		else{
			uSpace[n].uTet = TET_BTM;
		}
		uSpace[n].nIndex = n;
	}
	//! 未使用分
	for(n = 24;n < TET_SPACE_MAX;n++) {
		//! 事実上使われない
		uSpace[n].prev = NULL;
		uSpace[n].next = NULL;
		uSpace[n].uTet = TET_BTM;
		uSpace[n].nIndex = n;
	}
	uSpace[0].next = &uSpace[0 + 1];

	_stprintf_s(buffer,_T("23番目のprev:     %p\n"),(void*)uSpace[23].prev);
	OutputDebugString(buffer);
	_stprintf_s(buffer,_T("23番目のnext:     %p\n"),(void*)uSpace[23].next);
	OutputDebugString(buffer);

	//! 連結リストの先頭と末尾を設定
	uList.head = &uSpace[0];
	uList.tail = &uSpace[23];

#else
	u16 n = 0;
	for(n = 0; n < TET_SPACE_MAX; n++){
		if(n < 24){
			uSpace[n] = TET_FIELD;
		}
		else{
			uSpace[n] = TET_BTM;
		}
	}
#endif //! ENABLED_NODE

}


#ifdef ENABLED_NODE
/*!
 *  @fn
 *	@brief	ノードの移動(Function creation by 'Gemini AI')
 *	@note	
 *
 */
void TETSPACE::MoveNode(void)
{
	if( uList.tail == NULL ) {
		return;
	}

	//! 末尾からスタート
	Node *current = uList.tail;
	Node *prevNode = NULL;
	TCHAR buffer[256];

	while(current != NULL) {
		//! 重要：current を移動させると current->prev が書き換わるため、
		//! ループが次に進むためのポインタをあらかじめ「退避」させておく
		prevNode = current->prev;

		//! 条件の判定
		if((current->uTet & TET_FIELD_MASK) == TET_FIELD_MASK) {
			current->uTet = TET_FIELD;
			//! すでに先頭にある場合は移動不要
			if(current != uList.head) {
				ExtractNode(&uList,current); // リストから切り離す
				InsertFront(&uList,current); // 先頭に挿入する
			}
		}
		else {
			if(current == uList.tail) {
				//! 末尾の場合は移動不要
			}
		}

#ifdef _WIN32
		if(current != NULL) {
			_stprintf_s(buffer,_T("[%2d] uTet=0x%04x prev=%3d next=%3d\n"),
				current->nIndex,
				current->uTet,
				current->prev ? current->prev->nIndex : -1,
				current->next ? current->next->nIndex : -1
			);
			OutputDebugString(buffer);
		}
		else {
			OutputDebugString(_T("null.\n"));
		}
#endif	//! _WIN32

		//! 退避させておいた「前のノード」に移動してループを続ける
		current = prevNode;
	}
}


/*!
 *  @fn
 *	@brief	ノードの連結から外す(Function creation by 'Gemini AI')
 *	@note	MoveNodeから使われる
 *
 */
void TETSPACE::ExtractNode(List *uList,Node *target)
{
	if(uList == NULL || target == NULL) {
		return;
	}

	if(target == uList->head) {
		uList->head = target->next;
	}
	else {
		target->prev->next = target->next;
	}

	if(target == uList->tail) {
		uList->tail = target->prev;
	}
	else {
		target->next->prev = target->prev;
	}
	target->next = NULL;
	target->prev = NULL;
}


/*!
 *  @fn
 *	@brief	ノードを先頭に移動する(Function creation by 'Gemini AI')
 *	@note	MoveNodeから使われる
 *
 */
void TETSPACE::InsertFront(List *uList,Node *target)
{
	if(uList->head == NULL) {
		uList->head = target;
		uList->tail = target;
	}
	else {
		target->next = uList->head;
		uList->head->prev = target;
		uList->head = target;
	}
}
#endif //! ENABLED_NODE


/*!
 *  @fn
 *  @brief  ミノの盤面・底辺の特定の値を取得する
 *  @param  nY ... 盤面の列番号(0-27)
 *  @param  uX ... 取得したい位置のX座標(0-9)
 *	@return u16 ... 取得した値
 *	@note	2進数での盤面に対応した処理
 *
 */
s16 TETSPACE::GetTetSpaceBit( s16 nY, s16 nX) const
{
	s16 nRes = 0;
//	Color c = *pColor;
	//! 事前に範囲外の判定
	if( (nX < 0) || (nX >= 10) || (nY < 0) || (nY >= TET_SPACE_MAX) ) {
		return -1; // 範囲外
	}

	//! 盤面(X:0-9,Y:0-24)
#ifdef ENABLED_NODE
	nRes = (uSpace[nY].uTet >> (10 - uX)) & 0x1;
#else
	nRes = (uSpace[nY] >> (10 - nX)) & 0x1;
#endif //! ENABLED_NODE
/*
	if( nRes == 0 ) {
		uColor[nY][nX].uTet = 0;
	}
	else {
	}
*/
	//! 色
//	return uColor[nY][nX].uTet;
	return nRes;
}


/*!
 *  @fn
 *  @brief  
 *  @param  nY ... 盤面の列番号(0-27)
 *	@return u16 ... 取得した値
 *	@note	
 *
 */
s16 TETSPACE::GetTetSpaceBitAll(/*const*/ s16 nY) const
{
	s16 nRes = 0;
	//! 事前に範囲外の判定
	if( (nY < 0) || (nY >= TET_SPACE_MAX) ) {
		return -1; // 範囲外
	}

	//! 色
//	uColor[nY][nX]

	//! 左側壁を考慮する
#ifdef ENABLED_NODE
	nRes = (uSpace[nY].uTet & TET_FIELD_MASK);
#else
	nRes = (uSpace[nY] & TET_FIELD_MASK);
#endif //! ENABLED_NODE
	return nRes;
}


/*!
 *  @fn
 *  @brief  ミノの盤面・底辺の特定の値を取得する
 *  @param  nY ... 盤面の列番号(0-27)
 *  @param  uX ... 取得したい位置のX座標(0-9)
 *	@return u16 ... 取得した値
 *	@note	WindowsなどBMPでの盤面に対応した処理
 *
 */
u16 TETSPACE::GetTetSpaceGUI(u16 nY,u16 uX) const
{
#ifdef ENABLED_NODE
/*
	s16 nNum = 0;
	Node *current = uList.head;
	while(current != NULL) {
		if(nY == nNum) {
			break;
		}
		nNum++;
		current = current->next;
	}
	
	u16 uRes;
	if(current == NULL) {
		return 0;
	}
	else {
		uRes = (current->uTet >> (10 - uX)) & 0x1;
		return uRes;
	}
*/
	return (uSpace[nY].uTet >> (10 - uX)) & 0x1;
#else
	return (uSpace[nY] >> (10 - uX)) & 0x1;
#endif //! ENABLED_NODE
}


/*!
 *  @fn
 *  @brief  ミノの盤面・底辺の特定の値を取得する
 *  @param  nY ... 盤面の列番号(0-27)
 *	@return u16 ... 取得した値
 *	@note	WindowsなどBMPでの盤面に対応した処理
 *
 */
u16 TETSPACE::GetTetSpaceGUIAll(u16 nY) const
{
#ifdef ENABLED_NODE
	return (uSpace[nY].uTet >> 10) & TET_FIELD_MASK;
#else
	return (uSpace[nY] << 1) & TET_FIELD_MASK;
#endif //! ENABLED_NODE
}


/*!
 *  @fn
 *  @brief  固定されたミノの色を取得する
 *  @param  nY ... 盤面の列番号(0-27)
 *  @param  nX ... 行の値
 *
 */
u8 TETSPACE::GetTetSpaceColor(u16 nY, u16 nX, u8 *uGray) const
{
	if(uGray != NULL) {
		*uGray = uColor[nY][nX].uGray;
	}
	return uColor[nY][nX].uTet;
}


/*!
 *  @fn
 *  @brief  固定されたミノの色を設定する
 *  @param  nY ... 盤面の列番号(0-27)
 *  @param  nX ... 行の値(0-9)
 *  @param  uTet ... ミノの色の値(0:透明, 1-15:各テトの色)
 *  @param  uGray ... グレー表示(0:通常, 1:グレー)
 *
 */
int TETSPACE::SetTetSpaceColor(s16 nY, s16 nX, u8 uTet, u8* uGray)
{
	if( (nX < 0) || (nX >= 10) || (nY < 0) || (nY >= TET_SPACE_MAX) ) {
		return -1; // 範囲外
	}

	uColor[nY][nX].uTet = uTet;
	if( uGray != NULL ) {
		if( *uGray == 0 ) {
			uColor[nY][nX].uGray = 0;
		}
		else {
			uColor[nY][nX].uGray = 1;
		}
	}
	return 0; // 成功
}


/*!
 *  @fn
 *  @brief  ミノの盤面・底辺の特定の値を設定する
 *  @param  nY ... 盤面の列番号(0-27)
 *  @param  uValue ... 設定したい値(行全体の値)
 *
 */
void TETSPACE::SetTetSpace(u16 nY, u16 uValue)
{
	//! uValue は、右側の壁(1Bit)分を移動させる
#ifdef ENABLED_NODE
	uSpace[nY].uTet = (uSpace[nY].uTet & ~TET_FIELD_MASK) | ((uValue << 1) & TET_FIELD_MASK);
#else
	uSpace[nY] = (uSpace[nY] & ~TET_FIELD_MASK) | ((uValue << 1) & TET_FIELD_MASK);
#endif //! ENABLED_NODE
}


/*!
 *  @fn
 *  @brief  ミノの盤面・底辺の特定の位置の値を設定する
 *  @param  nY ... 盤面の列番号(0-27)
 *  @param  uPosX ... 設定したい位置のX座標(1-10)
 *  @param  uValue ... 設定したい値(0 or 1)
 *	@note   座標は左から右に1-10までの範囲(左右に1ビットの壁があるため)
 *
 */
void TETSPACE::SetCurTetPos(const u16 nY,const u16 uX,const u16 uValue)
{
	u16 uBitPos = 10 - uX;
    u16 uTargetBit = (1 << uBitPos);

    if( (uTargetBit & TET_FIELD_MASK) != 0 ){
#ifdef ENABLED_NODE
		if(uValue == 0) {
			// 対象ビットを強制的に0にする
			uSpace[nY].uTet &= ~uTargetBit;
		}
		else {
			// 対象ビットを強制的に1にする
			uSpace[nY].uTet |= uTargetBit;
		}
#else
		if(uValue == 0) {
            // 対象ビットを強制的に0にする
            uSpace[nY] &= ~uTargetBit;
        }
        else {
            // 対象ビットを強制的に1にする
            uSpace[nY] |= uTargetBit;
        }
#endif //! ENABLED_NODE
    }
}


void TETSPACE::SetTetSpaceBit(u16 nY,u16 uX,u16 uValue)
{

}


/*!
 *  @fn
 *  @brief  ミノの盤面・底辺の特定の行をすべて変更する
 *  @param  nY ... 盤面の列番号(0-27)
 *  @param  uValue ... 設定したい値(0 or 1)
 *
 */
void TETSPACE::SetTetSpaceAll(u16 nY,u16 uValue)
{
	//! ★１行すべて変更
	if(uValue == 0) {
		uValue = 0;
	}
	else {
		uValue = TET_FIELD_MASK;	//! 10列すべて
	}
#ifdef ENABLED_NODE
	uSpace[nY].uTet = (uSpace[nY].uTet & ~TET_FIELD_MASK) | (uValue & TET_FIELD_MASK);
#else
	//	uSpace[nY] = (uSpace[nY] & ~TET_FIELD_MASK) | ((uValue << 1) & TET_FIELD_MASK);
	uSpace[nY] = (uSpace[nY] & ~TET_FIELD_MASK) | (uValue & TET_FIELD_MASK);
#endif //! ENABLED_NODE
}


//! -----------------------------------------------------------------
/*!
 *	@fn
 *  @brief  GetPosX関数
 *	@return	u16 nPos.x
 *	@note	
 *
 */
s16 TETCUR::GetPosX(void)
{
	return nPos.x;
}


/*!
 *	@fn
 *  @brief  GetPosY関数
 *	@return	u16 nPos.y
 *	@note
 *
 */
s16 TETCUR::GetPosY(void)
{
	return nPos.y;
}


/*!
 *	@fn
 *  @brief  GetOps関数
 *	@return	u16 *pOps
 *	@note
 *
 */
u16 TETCUR::GetOps(void)
{
	return *pOps;
}


/*!
 *	@fn
 *  @brief  GetOpsLine関数
 *	@return	nY で指定した場所(X,Y の 位置:0-3)のビット
 *	@note	現在保持している pOps
 *
 */
u16 TETCUR::GetOpsLine( int nY )
{
	return (*pOps >> (15 - (nY * TET_SQUARE_SIZE)) & 0b1111);
}


/*!
 *	@fn
 *  @brief  GetOpsSqure関数
 *	@return	nX, nY で指定した場所(X,Y の 位置:0-3)のビット
 *	@note	現在保持している pOps
 *
 */
u16 TETCUR::GetOpsSqure( int nY, int nX )
{
	return (*pOps >> (15 - (nY * TET_SQUARE_SIZE + nX)) & 0x1);
}


/*!
 *	@fn
 *	@note	
 *
 */
Color TETCUR::GetColor(void)
{
	return uColor;
}


/*!
 *	@fn
 *	@note
 *
 */
void TETCUR::SetColor(u8 uTet,u8 uGray)
{
	uColor.uTet = uTet;
	uColor.uGray = uGray;
}


/*!
 *	@fn
 *  @brief  (旧TetShp関数) - ミノの形状パターンを返す関数
 *  @param	uIdx   ... 形状パターン(uIdx)
 *	@param	uRot   ... 回転index(0～3)
 *	@param	uColor ... 色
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
const u16* TETCUR::SetOps(u16 uIdx, u16 uRot)
{
	//! ミノの形状パターン
	u16 uBaseIdx = tetpat[uIdx].uBase;

	//! 回転(指定値がオーバーしていた時の処理も行う)
	u16 uRotIdx = (uRot % tetpat[uIdx].uRot);

	return &uTetShp[uBaseIdx + uRotIdx];
}


/*!
 *	@fn
 *  @brief	ミノの形状を返す関数
 *	@param	uNewType ... ミノの形状パターン
 *	@return	ミノのパターン番号
 *	@note
 *
 */
const u16* TETCUR::SetOpsType(u16 uNewType)
{
	//! ミノの形状パターン
	nType = uNewType;
	u16 uBaseIdx = tetpat[nType].uBase;
	return &uTetShp[uBaseIdx];
}


/*!
 *	@fn
 *  @brief	ミノの回転パターンを返す関数
 *	@param	nRot ... 回転パターン
 *	@return	回転後のパターン番号
 *	@note
 *
 */
const u16* TETCUR::SetOpsRot(const TETSPACE& p,s16 nNewRot)
{
	//! ミノの形状パターン
	u16 uBaseIdx = tetpat[nType].uBase;

	//! 回転(指定値がオーバーしていた時の処理も行う)
	s16 nRotIdx = (nRot + nNewRot) % tetpat[nType].uRot;
	//! nRotIdx が -1 の時に正の値に変換する必要がある
	nRot = (nRotIdx + tetpat[nType].uRot) % tetpat[nType].uRot;
	return &uTetShp[uBaseIdx + nRot];
}


/*!
 *	@fn
 *  @brief  ミノの情報を盤面に反映させる関数
 *  @param  p ... 反映先の盤面
 *
 */
void TETCUR::ToTetSpace(TETSPACE& p) const
{
#ifdef _SDL
	char str[256] = "\0";
#endif	//! _SDL

	u16 uTet = 0;

	int nX = 0;
	int nY = 0;
	s16 nBaseX = nPos.x;
	s16 nBaseY = nPos.y;
	s16 nFirstX = nBaseX;
	for(nY = 0;nY < TET_SQUARE_SIZE_Y;nY++){
		for(nX = 0;nX < TET_SQUARE_SIZE_X;nX++){
			uTet = (*pOps >> (uBit[nY] - nX)) & 0b1;
			if(uTet != 0) {
				p.SetCurTetPos(nBaseY,nBaseX,1);

				//! 3引数目は、1 からに補正すること
				p.SetTetSpaceColor(nBaseY, nBaseX, uTet + 1, NULL);
#ifdef _SDL

//sprintf(str, "ToTetSpace:(%d,%d)%d", nX, nY, uTet + 1);
//mgbalog(DEBUG, str);
#endif	//! _SDL	
			}
			nBaseX++;
		}
		nBaseX = nFirstX;	//! 補正値を含んだ nX の最初の値
		nBaseY++;
	}
}


/*!
 *	@fn
 *  @brief  指定の行の盤面に反映させる関数
 *  @param  p ... 反映先の盤面
 *
 */
void TETCUR::ToTetSpaceAll(TETSPACE& p) const
{
	p.GetTetSpaceBitAll(nPos.y);
}


/*!
 *	@fn
 *  @brief  盤面とミノを判定チェック関数
 *	@param	const TETSPACE& p
 *	@param	s16 uIsLR
 *	@param	s16 uIsUB
 *	@return	s16 ... 0(衝突なし) / 1(衝突あり)
 *	@note	
 *
 */
s16 TETCUR::CheckSptTet(const TETSPACE& p,s16 uIsLR,s16 uIsUB,s16 uIsNewRot)
{
	const TETSPACE* pTetSpace = &p;

	s16 lRes = 0;
	int nX = 0;
	int nY = 0;
	int uHit = 0;
	int uSpc = 0;
	s16 nBaseX = nPos.x;
	s16 nBaseY = nPos.y;
	s16 nFirstX = 0;

	//! 左右
	if(uIsLR != 0) {
		if(uIsLR >= 1) {
			nBaseX += 1;
		}
		else {
			nBaseX -= 1;
		}
	}

	//! 上下
	if(uIsUB != 0) {
		if(uIsUB >= 1) {
			//! TODO: KEY_DOWN -> ソフトドロップ(速く落とす)
			nBaseY += 1;
		}
		else {
			//! TODO: KEY_UP -> ハードドロップ(一瞬で落とす)
		}
	}
	nFirstX = nBaseX;

	//! 回転後のミノの形状を取得する
	int nBeforeRot = 0;
	if(uIsNewRot != 0 ) {
		if( uIsNewRot >= 1 ) {
			pOps = SetOpsRot(p,uIsNewRot);
			//! 回転前のミノの形状に戻すための値を保持する
			nBeforeRot = -1;
		}
		else if(uIsNewRot <= -1) {
			pOps = SetOpsRot(p,uIsNewRot);
			//! 回転前のミノの形状に戻すための値を保持する
			nBeforeRot = 1;
		}
	}

#if 0
#ifdef _SDL
	uSpc = pTetSpace->GetTetSpaceBit(nBaseY,nBaseX);
	CheckSptTetDebug(p, 0/*uSpc*/);
	uHit = *pOps;
	CheckSptTetDebug(p, 1/*uHit*/);
#endif	//! _SDL
#endif	//! 

	for( nY = 0; nY < TET_SQUARE_SIZE_Y;nY++) {
		for( nX = 0; nX < TET_SQUARE_SIZE_X;nX++) {
			uHit = (*pOps >> (uBit[nY] - nX)) & 1;
			uSpc = pTetSpace->GetTetSpaceBit(nBaseY,nBaseX);

			if( (uSpc != 0) && (uHit != 0) ) {
				//! 衝突あり
				//! (ひとつでも検出した時点でループを抜ける)
				pOps = SetOpsRot(p,nBeforeRot);
				lRes = 1;
				return 1;
			}
			nBaseX++;
		}
		nBaseX = nFirstX;	//! 補正値を含んだ nX の最初の値
		nBaseY++;
	}
	return lRes;
}


/*!
 *	@fn
 *  @brief  盤面とミノを判定チェック関数(デバッグ用)
 *	@param	const TETSPACE& p
 *	@param	int uOut ... 0:Spcモード / 1:Hitモード
 *	@return	s16 ... 0
 *	@note
 *
 */
#ifdef _SDL
s16 TETCUR::CheckSptTetDebug(const TETSPACE& p,int uOut)
{
	const TETSPACE* pTetSpace = &p;

	s16 lRes = 0;
	int nX = 0;
	int nY = 0;

	int uHit = 0;
	int uSpc = 0;

	s16 nBaseX = nPos.x;
	s16 nBaseY = nPos.y;
	s16 nFirstX = 0;

	TCHAR buffer[256];

	// 1. uOutの値（モード）に応じてヘッダーと判定用のポインタを決定
	const TCHAR* pPrefix = _T("Unknown");
	const int* pCheckTarget = nullptr;

	switch(uOut) {
		case 0: // 旧 _01: Spcモード
			pPrefix = _T("Spc");
			pCheckTarget = &uSpc;
			break;

		case 1: // 旧 _02: Hitモード
			pPrefix = _T("Hit");
			pCheckTarget = &uHit;
			break;

		//! 今後拡張したい時は、ここに case 2, case 3 ... と追加していけます
		// case 2:
		//     pPrefix = _T("NewValue");
		//     pCheckTarget = &uNewValue;
		//     break;

		default:
			// 想定外の値が来た場合の安全対策
			pCheckTarget = &uSpc;
			break;
	}

	_stprintf_s(buffer,_T("%s: nBaseX(%d) nBaseY(%d)---\n"),pPrefix,nBaseX,nBaseY);
	OutputDebugString(buffer);

	for(nY = 0; nY < TET_SQUARE_SIZE_Y; nY++) {
		for(nX = 0; nX < TET_SQUARE_SIZE_X; nX++) {
			uHit = (*pOps >> (uBit[nY] - nX)) & 1;
			uSpc = pTetSpace->GetTetSpaceBit(nBaseY,nBaseX);

			// 2. 選択された変数の値をチェック（ポインタ経由で安全に参照）
			if(pCheckTarget && *pCheckTarget != 0){
				OutputDebugString(_T("■"));
			}
			else{
				OutputDebugString(_T("□"));
			}
		}
		OutputDebugString(_T("\n"));
	}
	OutputDebugString(_T("---\n"));
	return 0;
}
#endif //! _SDL
