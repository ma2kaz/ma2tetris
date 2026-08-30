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
/*
	_stprintf_s(buffer,_T("Node Size: %d bytes\n"),(int)sizeof(Node));
	OutputDebugString(buffer);
	_stprintf_s(buffer,_T("0番目自体の実体: %p\n"),(void*)&uSpace[0]);
	OutputDebugString(buffer);
	_stprintf_s(buffer,_T("0番目のnext:     %p\n"),(void*)uSpace[0].next);
	OutputDebugString(buffer);
	_stprintf_s(buffer,_T("1番目のprev:     %p\n"),(void*)uSpace[1].prev);
	OutputDebugString(buffer);
	_stprintf_s(buffer,_T("1番目自体の実体: %p\n"),(void*)&uSpace[1]);
	OutputDebugString(buffer);
*/
	_stprintf_s(buffer,_T("23番目のprev:     %p\n"),(void*)uSpace[23].prev);
	OutputDebugString(buffer);
	_stprintf_s(buffer,_T("23番目のnext:     %p\n"),(void*)uSpace[23].next);
	OutputDebugString(buffer);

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
	//! 連結リストの先頭と末尾を設定
	uList.head = &uSpace[0];
	uList.tail = &uSpace[23];

}


#ifdef ENABLED_NODE
/*!
 *  @fn
 *	@brief	ノードの移動
 *	@note	
 *
 */
void TETSPACE::MoveNode(void)
{
//	if(uList == NULL || uList->tail == NULL) {
	if( uList.tail == NULL ) {
		return;
	}

	// 末尾からスタート
//	Node *current = uList->tail;
	Node *current = uList.tail;
	Node *previous_node = NULL;
	TCHAR buffer[256];

	while(current != NULL) {
		// 重要：current を移動させると current->prev が書き換わるため、
		// ループが次に進むためのポインタをあらかじめ「退避」させておく
		previous_node = current->prev;

		// 条件の判定（例として「データが偶数」の場合）
//		if(current->data % 2 == 0) {
		if((current->uTet & TET_FIELD_MASK) == TET_FIELD_MASK) {
			current->uTet = TET_FIELD;
			// すでに先頭にある場合は移動不要
			if(current != uList.head) {
				ExtractNode(&uList,current); // リストから切り離す
				InsertFront(&uList,current); // 先頭に挿入する
			}
		}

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

		// 退避させておいた「前のノード」に移動してループを続ける
		current = previous_node;
	}
	OutputDebugString(_T("-----\n"));

}


/*
void TETSPACE::MoveNode(void)
{
	//! Debug
//	UpdateDebugNode();

	u16 n = 0;
	TCHAR buffer[256];

	//! 1. 先端・終端を見つける
	while(uList.head->prev != NULL) {
		uList.head = uList.head->prev;
	}
	while(uList.tail->next != NULL) {
		uList.tail = uList.tail->next;
	}

	//! 2. ミノが揃っている行を見つける
	OutputDebugString(_T("-----\n"));

	int nCount = 20;
	s16 uTet[6] = {
		-1, -1, -1, -1, -1, -1
	};
	Node* pHead = uList.head;		//! リストの先頭
	Node* pTail = uList.tail;
	Node* node = uList.tail;

	while(node->prev != NULL) {
		//! 消す行
		if((node->uTet & TET_FIELD_MASK) == TET_FIELD_MASK) {
			node->uTet = TET_FIELD;

			//! head側のノードと繋ぐ
			if(node->prev != NULL) {
				node->prev->next = node->next;
			}

			//! tail側のノードと繋ぐ
			if(node->next != NULL) {
				node->next->prev = node->prev;
			}

//			node->uTet[nCount] = node->nIndex;
			nCount++;

			//! 
//			uList.head->next = uList.head->prev;
			uList.head = node;
//			uList.head->prev = NULL;
		}
		//! 
		_stprintf_s(buffer,_T("[%2d] uTet=0x%04x  prev=%3d next=%3d\n"),
			node->nIndex,
			node->uTet,
			node->prev ? node->prev->nIndex : -1,
			node->next ? node->next->nIndex : -1
		);
		OutputDebugString(buffer);

		//! 次の行へ
		if(node->prev != NULL) {
			node = node->prev;
		}

	}

	node = node;
	while(nCount > -1) {
		uList.head = &uSpace[node->nIndex];
		nCount--;
	}


//	while(node->prev != NULL) {
	while(nCount > 0) {
		if((node->uTet & TET_FIELD_MASK) == TET_FIELD_MASK) {
			node->uTet = TET_FIELD;

			//! head側のノードと繋ぐ
			if(node->prev != NULL) {
				node->prev->next = node->next;
			}

			//! tail側のノードと繋ぐ
			if(node->next != NULL) {
				node->next->prev = node->prev;
			}
		}
		_stprintf_s(buffer,_T("[%2d] uTet=0x%04x  prev=%3d next=%3d\n"),
			node->nIndex,
			node->uTet,
			node->prev ? node->prev->nIndex : -1,
			node->next ? node->next->nIndex : -1
		);
		OutputDebugString(buffer);

		//! 
		if(node->prev != NULL) {
			node = node->prev;
		}

		//! 
		nCount--;
	}

	//! 先頭・終端のNULL化
	if(uList.head->prev != NULL) {
		uList.head->prev = NULL;
	}
*/
/*
	OutputDebugString(_T(">> -----\n"));
	nCount = 23;
	node = uList.tail;
	while(nCount >= 0) {
		_stprintf_s(buffer,_T("[%2d]  uTet=0x%04x  prev=%d next=%d\n"),
			node->nIndex,
			node->uTet,
			node->prev ? node->prev->nIndex : -1,
			node->next ? node->next->nIndex : -1
		);
		OutputDebugString(buffer);
		if(node->prev != NULL) {
			node = node->prev;
		}
		nCount--;
	}
	OutputDebugString(_T("-----\n"));

}
*/


/*!
 *  @fn
 *	@brief	ノードの連結から外す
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
 *	@brief	ノードを先頭に移動する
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


Node* DebugNode[TET_SPACE_MAX];

void TETSPACE::UpdateDebugNode(void)
{
	int n = 0;
	Node* node = uList.head;

	for(n = 0; n < TET_SPACE_MAX; n++) {
		DebugNode[n] = node;

		if(node != NULL) {
			node = node->next;
		}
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
u16 TETSPACE::GetTetSpaceBit(u16 nY,u16 uX) const
{
	//! 盤面(10)
	if( nY < TET_SPACE_MAX) {
#ifdef ENABLED_NODE
		return (uSpace[nY].uTet >> (10 - uX)) & 0x1;
#else
		return (uSpace[nY] >> (10 - uX)) & 0x1;
#endif //! ENABLED_NODE
	}
	return 0;	//! 盤面外の値は0を返す
}


/*!
 *  @fn
 *  @brief  
 *  @param  nY ... 盤面の列番号(0-27)
 *	@return u16 ... 取得した値
 *	@note	
 *
 */
u16 TETSPACE::GetTetSpaceBitAll(u16 nY) const
{
	//! 左側壁を考慮する
#ifdef ENABLED_NODE
	return (uSpace[nY].uTet & TET_FIELD_MASK);
#else
	return (uSpace[nY] & TET_FIELD_MASK);
#endif //! ENABLED_NODE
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
	return (uSpace[nY] >> (10 - uX)) & 0x1;
#endif //! ENABLED_NODE
}




/*!
 *  @fn
 *  @brief  ミノの盤面・底辺の特定の値を設定する
 *  @param  nY ... 盤面の列番号(0-27)
 *  @param  uValue ... 設定したい値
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
void TETSPACE::SetCurTetPos(u16 nY,u16 uPosX, u16 uValue)
{
	u16 uBitPos = 10 - uPosX;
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


u16 TETCUR::GetOps(void)
{
	return *pOps;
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
const u16* TETCUR::SetOps(u16 uIdx,u16 uRot)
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
	u16 nTet = 0;
	nTet = 0;

	int nX = 0;
	int nY = 0;
	s16 nBaseX = nPos.x;
	s16 nBaseY = nPos.y;
	s16 nFirstX = nBaseX;
	for(nY = 0;nY < TET_SQUARE_SIZE_Y;nY++){
		for(nX = 0;nX < TET_SQUARE_SIZE_X;nX++){
			nTet = (*pOps >> (uBit[nY] - nX)) & 1;
			if(nTet != 0) {
				p.SetCurTetPos(nBaseY,nBaseX,1/*壁*/);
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
 *	@param	s16 uBottom
 *	@return	s16 ... 0(衝突なし) / 1(衝突あり)
 *	@note	
 *
 */
s16 TETCUR::CheckSptTet(const TETSPACE& p,s16 uIsLR,s16 uBottom,s16 uIsNewRot)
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

	//! 下
	if(uBottom != 0) {
		nBaseY += 1;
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

#ifdef _WIN32
	uSpc = pTetSpace->GetTetSpaceBit(nBaseY,nBaseX);
	CheckSptTetDebug(p, 0/*uSpc*/);
	uHit = *pOps;
	CheckSptTetDebug(p, 1/*uHit*/);
#endif //! _WIN32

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

