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
#include "common.h"
#ifdef ENABLED_NODE
#include "Node.h"
#endif //! ENABLED_NODE


//! -----------------------------------------------------------------
/*!
 *  @struct tagColor
 *  @brief  ミノの色表示(灰色(ホールド済み) or 色付き)
 *  @note   
 *
 */
typedef struct tagColor
{
	//! ミノの色表示(灰色(ホールド済み) or 色付き)
#if 1
	u8 uTet  : 7;	//! 0:I / 1:O / 2:S / 3:Z / 4:J / 5:L / 6:T
	u8 uGray : 1;	//! 灰色
#else
	u8 uTet;	//! 0:I / 1:O / 2:S / 3:Z / 4:J / 5:L / 6:T
	u8 uGray;	//! 灰色
#endif	//!
} /*ALIGN(4)*/ Color; // 4バイトアライメントを強制



//! -----------------------------------------------------------------
/*!
 *  @struct tagTETSPACE
 *  @brief  ミノの盤面・底辺の構造体
 *  @note   盤面は、u16の配列で表現される。
 *          各u16は、16ビットの2進数で表され、1がブロック、0が空白を表す。
 *          配列のインデックスは、0から23までが盤面、24から27までが底辺を表す。
 *
 */
typedef struct tagTETSPACE
{
	//! メンバ変数
	//!  0 - 23: 盤面として使う(0b1111100000000001)
	//!  24 - 27: 底辺(0xffff)
#ifdef ENABLED_NODE
	List	uList;
	Node	uSpace[TET_SPACE_MAX];
#else
	u16 uSpace[TET_SPACE_MAX];			//!　0:空白 / 1:ブロック
	Color	uColor[TET_SPACE_MAX][10];	//! 各行の色情報


#endif //! ENABLED_NODE

	//! メンバ関数
	void Initialization(void);
#ifdef ENABLED_NODE
	void MoveNode(void);
	void ExtractNode(List *uList,Node *target);
	void InsertFront(List *uList,Node *target);
#endif //! ENABLED_NODE
	s16  GetTetSpaceBit( s16 nY, s16 nX/*,Color* pColor*/) const;
	s16  GetTetSpaceBitAll( s16 nY) const;
	u16  GetTetSpaceGUI(u16 nY,u16 uPosX) const;
	u16  GetTetSpaceGUIAll(u16 nY) const;
	u8   GetTetSpaceColor(u16 nY, u16 nX, u8 *uGray) const;
	void SetTetSpace(u16 nY,u16 uValue);
	void SetTetSpaceBit(u16 nY,u16 uX,u16 uValue);
	void SetTetSpaceAll(u16 nY,u16 uValue);			//! １行すべて
	int SetTetSpaceColor(s16 nY, s16 nX, u8 uTet, u8* uGray);
	void SetCurTetPos(const u16 nY,const u16 uX,const u16 uValue);

} TETSPACE, *LPTETSPACE;


//! -----------------------------------------------------------------
/*!
 *  @struct tagTETCUR
 *  @brief  動かすことができるミノの位置・形
 *  @note   (位置) X:0 - 9
 *				   (TETSPACE構造体のuTetSpace変数。左側:0 - 右側:9)
 *				   Y:0 - 24
 *			(形) tetriminos_date.h - tetpat を参照する
 *
 */
typedef struct tegTETCUR
{
	//! メンバ変数
	POINTS			nPos;		//! (位置) X:0 - 9 / Y:0 - 24
	const u16*		pOps;		//! (形)   tetriminos_date.h - tetpat を参照する
	TETPTN			nTet;		//! ミノの(形・回転・色)
	s16				nType;		//! 今の(形)
	s16				nRot;		//! 今の(回転)
	Color			uColor;		//! ミノの色表示(灰色(ホールド済み) or 色付き)

	//! メンバ関数
	s16 GetPosY(void);
	s16 GetPosX(void);
	u16 GetOps(void);
	u16 GetOpsLine( int nY );
	u16 GetOpsSqure( int nX, int nY );
	Color GetColor(void);

	const u16* SetOps(u16 uIdx,u16 uRot);
	const u16* SetOpsType(u16 uType);
	const u16* SetOpsRot(const TETSPACE& p,s16 uRot);
	void SetColor(u8 uTat, u8 uGray);

	void ToTetSpace(TETSPACE& p) const;
	void ToTetSpaceAll(TETSPACE& p) const;

	s16 CheckSptTet(const TETSPACE& p,s16 uIsLR,s16 uBottom,s16 uIsNewRot);
	s16 CheckSptTetDebug(const TETSPACE& p,int uOut);

} TETCUR;




#ifdef __cplusplus
};
#endif //! __cplusplus
#endif //! TETSPACE_H
