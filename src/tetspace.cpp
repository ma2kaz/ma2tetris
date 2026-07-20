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
#include "common.h"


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
			uTetSpace[n] = TET_FIELD;
		}
		else{
			uTetSpace[n] = TET_BTM;
		}
	}
}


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
	uTetSpace[nCol] = (uTetSpace[nCol] & ~TET_FIELD_MASK) | ((uValue << 1) & TET_FIELD_MASK);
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
            uTetSpace[nCol] &= ~uTargetBit;
        }
        else {
            // 対象ビットを強制的に1にする
            uTetSpace[nCol] |= uTargetBit;
        }
    }
}


//! -----------------------------------------------------------------












