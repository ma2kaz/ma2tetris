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


 /*!
  *  @fn
  *  @brief  ミノの盤面・底辺の初期化
  *
  */
void TETSPACE::Initialization(void)
{
	u16 n = 0;
	for(n = 0; n < 28; n++){
		if(n < 24){
			uSpace[n] = TET_FIELD;
		}
		else{
			uSpace[n] = TET_BTM;
		}
	}
}


/*!
 *  @fn
 *  @brief  ミノの盤面・底辺の特定の値を取得する
 *  @param  nCol ... 盤面の列番号(0-27)
 *  @param  uPosX ... 取得したい位置のX座標(0-9)
 *	@return u16 ... 取得した値
 *	@note	2進数での盤面に対応した処理
 *
 */
u16 TETSPACE::GetTetSpaceBit(u16 nCol,u16 uPosX) const
{
	//! 盤面(10)
	return (uSpace[nCol] >> (10 - uPosX)) & 0x1;
}


/*!
 *  @fn
 *  @brief  
 *  @param  nCol ... 盤面の列番号(0-27)
 *	@return u16 ... 取得した値
 *	@note	
 *
 */
u16 TETSPACE::GetTetSpaceBitAll(u16 nCol) const
{
	//! 左側壁を考慮する
	return (uSpace[nCol] & 0x7FE);
}


/*!
 *  @fn
 *  @brief  ミノの盤面・底辺の特定の値を取得する
 *  @param  nCol ... 盤面の列番号(0-27)
 *  @param  uPosX ... 取得したい位置のX座標(0-9)
 *	@return u16 ... 取得した値
 *	@note	WindowsなどBMPでの盤面に対応した処理
 *
 */
u16 TETSPACE::GetTetSpaceGUI(u16 nCol,u16 uPosX) const
{
	return (uSpace[nCol] >> (10 - uPosX)) & 0x1;
}


/*!
 *  @fn
 *  @brief  ミノの盤面・底辺の特定の値を設定する
 *  @param  nCol ... 盤面の列番号(0-27)
 *  @param  uValue ... 設定したい値
 *
 */
void TETSPACE::SetTetSpace(u16 nCol, u16 uValue)
{
	uSpace[nCol] = (uSpace[nCol] & ~TET_FIELD_MASK) | ((uValue << 1) & TET_FIELD_MASK);
}


/*!
 *  @fn
 *  @brief  ミノの盤面・底辺の特定の行をすべて変更する
 *  @param  nCol ... 盤面の列番号(0-27)
 *  @param  uValue ... 設定したい値(0 or 1)
 *
 */
void TETSPACE::SetTetSpaceAll(u16 nCol,u16 uValue)
{
	//! ★１行すべて変更
	if( uValue == 0 ) {
		uValue = 0;
	}
	else {
		uValue = 0x7FE;	//! 10列すべて
	}
	uSpace[nCol] = (uSpace[nCol] & ~TET_FIELD_MASK) | ((uValue << 1) & TET_FIELD_MASK);
}


/*!
 *  @fn
 *  @brief  ミノの盤面・底辺の特定の位置の値を設定する
 *  @param  nCol ... 盤面の列番号(0-27)
 *  @param  uPosX ... 設定したい位置のX座標(1-10)
 *  @param  uValue ... 設定したい値(0 or 1)
 *	@note   座標は左から右に1-10までの範囲(左右に1ビットの壁があるため)
 *
 */
void TETSPACE::SetCurTetPos(u16 nCol,u16 uPosX, u16 uValue)
{
	u16 uBitPos = 10 - uPosX;
    u16 uTargetBit = (1 << uBitPos);

    if( (uTargetBit & TET_FIELD_MASK) != 0 ){
        if(uValue == 0) {
            // 対象ビットを強制的に0にする
            uSpace[nCol] &= ~uTargetBit;
        }
        else {
            // 対象ビットを強制的に1にする
            uSpace[nCol] |= uTargetBit;
        }
    }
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
	s16 nRotIdx = nNewRot;
	//! nRotIdx が -1 の時に正の値に変換する必要がある
	nRot = (nRotIdx + tetpat[nType].uRot) % tetpat[nType].uRot;

	if( CheckSptTet(p,0,0) != 0 ) {
		//! 
		return 0;
	}

	return &uTetShp[uBaseIdx + nRotIdx];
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
s16 TETCUR::CheckSptTet(const TETSPACE& p,s16 uIsLR,s16 uBottom)
{
	const TETSPACE* pTetSpace = &p;

	//! nY=0 で 15,14,13,12 を参照
	//! nY=1 で 11,10, 9, 8 を参照
	//! nY=2 で  7, 6, 5, 4 を参照
	//! nY=3 で  3, 2, 1, 0 を参照
	u16 uBit[4] = {
		15, 11, 7, 3
	};

	s16 lRes = 0;
	int nX = 0;
	int nY = 0;
	int uHit = 0;
	int uSpc = 0;
	s16 nBaseX = nPos.x;
	s16 nFirstX = 0;
	if(uIsLR != 0) {
		if(uIsLR >= 1) {
			nBaseX += 1;
		}
		else {
			nBaseX -= 1;
		}
	}

	s16 nBaseY = nPos.y;
	if(uBottom != 0) {
		nBaseY += 1;
	}
	nFirstX = nBaseX;

#ifdef _WIN32
//	CheckSptTetDebeg_01(p,uHit);
//	CheckSptTetDebeg_02(p,uSpc);
#endif //! _WIN32


	for( nY = 0; nY < TET_SQUARE_SIZE_Y;nY++) {
		for( nX = 0; nX < TET_SQUARE_SIZE_X;nX++) {
			uHit = (*pOps >> (uBit[nY] - nX)) & 1;
			uSpc = pTetSpace->GetTetSpaceBit(nBaseY,nBaseX);

			if( (uSpc != 0) && (uHit != 0) ) {
				//! 衝突あり
				//! (ひとつでも検出した時点でループを抜ける)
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


s16 TETCUR::CheckSptTetDebeg_01(const TETSPACE& p,int& uOut)
{
	const TETSPACE* pTetSpace = &p;

	u16 uBit[4] = {
		15,11,7,3
	};

	s16 lRes = 0;
	int nX = 0;
	int nY = 0;

	int uHit = 0;
	int uSpc = 0;


	s16 nBaseX = nPos.x;
	s16 nBaseY = nPos.y;
	s16 nFirstX = 0;

	TCHAR buffer[256];
	//! uHit の確認
	_stprintf_s(buffer,_T("Spc: nBaseX(%d) nBaseY(%d)---\n"),nBaseX,nBaseY);
	OutputDebugString(buffer);
	for(nY = 0; nY < TET_SQUARE_SIZE_Y;nY++) {
		for(nX = 0; nX < TET_SQUARE_SIZE_X;nX++) {
			uHit = (*pOps >> (uBit[nY] - nX)) & 1;
			uSpc = pTetSpace->GetTetSpaceBit(nBaseY,nBaseX);
			if(uSpc != 0){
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


s16 TETCUR::CheckSptTetDebeg_02(const TETSPACE& p,int& uOut)
{
	const TETSPACE* pTetSpace = &p;

	u16 uBit[4] = {
		15,11,7,3
	};

	s16 lRes = 0;
	int nX = 0;
	int nY = 0;

	int uHit = 0;
	int uSpc = 0;


	s16 nBaseX = nPos.x;
	s16 nBaseY = nPos.y;
	s16 nFirstX = 0;

	TCHAR buffer[256];
	//! uHit の確認
	_stprintf_s(buffer,_T("Hit: nBaseX(%d) nBaseY(%d)---\n"),nBaseX,nBaseY);
	OutputDebugString(buffer);
	for(nY = 0; nY < TET_SQUARE_SIZE_Y;nY++) {
		for(nX = 0; nX < TET_SQUARE_SIZE_X;nX++) {
			uHit = (*pOps >> (uBit[nY] - nX)) & 1;
			uSpc = pTetSpace->GetTetSpaceBit(nBaseY,nBaseX);
			if(uHit != 0){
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

/*
s16 TETCUR::CheckSptTetRot(const TETSPACE& p,s16 uIsLR,s16 uBottom)
{
	s16 nCurrent;
	s16 nNext;
}
*/

