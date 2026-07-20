/*!
 *  @file   tetspace.h
 *	@brief  tetspace Header file.
 *	@author ma2
 *  @date   2026-07-18
 *
 */


#ifndef TETSPACE_H
#define TETSPACE_H

#ifdef __cplusplus
extern "C" {
#endif

#ifdef _WIN32
#include "debug.h"
#else
#include "ma2tetris.h"
#include "fixed.h"
#endif //! _WIN32


/*!
 *  @struct tagSTETPACE
 *  @brief  ミノの盤面・底辺の構造体
 *  @note   盤面は、u16の配列で表現される。
 *          各u16は、16ビットの2進数で表され、1がブロック、0が空白を表す。
 *          配列のインデックスは、0から23までが盤面、24から27までが底辺を表す。
 */
typedef struct tagTETSPACE
{
	//! メンバ変数
	//!  0 - 23: 盤面として使う(0b1111100000000001)
	//!  24 - 27: 底辺(0xffff)
	u16 uTetSpace[28];

	//! メンバ関数
	void Initialization(void);
	u16  GetTetSpace(u16 nCol,u16 uPosX) const;
	void SetTetSpace(u16 nCol,u16 uValue);
	void SetCurTetPos(u16 nCol,u16 uPosX,u16 uValue);


} TETSPACE;

#ifdef __cplusplus
};
#endif //! __cplusplus
#endif //! TETSPACE_H
