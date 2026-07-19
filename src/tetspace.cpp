/*!
 *  @file   tetspace.h
 *	@brief  tetspace source file.
 *	@author ma2
 *  @date   2026-07-18
 *
 */


#ifdef _WIN32
#include "debug.h"
#include "tetriminos_date.h"
#else
#include "ma2tetris.h"
#include "fixed.h"
#endif //! _WIN32
#include "tetspace.h"


/*!
 *  @fn
 *  @brief  ミノの盤面・底辺の特定の値を取得する
 *  @param  nCol ... 盤面の列番号(0-27)
 *  @param  uPosX ... 取得したい位置のX座標(0-9)
 *	@return u16 ... 取得した値
 *
 */
u16 TETSPACE::GetTetSpace(u16 nCol,u16 uPosX) const
{
	return uTetSpace[nCol] >> (uPosX - (10 + 1));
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
	uTetSpace[nCol] = TET_FIELD_MASK & (uValue << 1);
}




