/*!
 *	@file   02_main_current.h
 *	@brief  Main rendering functions.
 *	@author Your Name
 *  @date   2026-06-16
 *
 */


#ifndef _MAINCURRENT_MARK_H_
#define _MAINCURRENT_MARK_H_

#ifdef _WIN32
#else
#include "ma2tetris.h"
#include "02_main_game.h"
#include "fixed.h"
#endif //! _WIN32

#include "common.h"
#include "tetriminos_date.h"
#include "tetspace.h"
#include "debug.h"

#if ENABLED_NODE
#include "Node.h"
#endif //! ENABLED_NODE

#include <stdlib.h>
#include <stdint.h>

#define VERTOUTSIDE         5   //! 画面外の行数
#define LOWEST              25  //! 盤面の一番下の更に下側(底辺)のラインを表す値

#define DAS                 10  //! DAS(Delay Auto Shift) ... 押しっぱなしの溜め
#define ARR                 1   //! ARR(Auto Repeat Rate) ... DAS後の移動速度
#define CNTPOS_X            3   //! テトの基準X座標(左側X:0 →  9:右側X)


class MainGameScene;



class CurrentGames /*: public MainGameScene*/
{
	public:
		CurrentGames() = default;

		//! ゲーム本編の初期化(1 = 初期化実行 / 0 = 初期化はされて、本編を動かせる状態)
		int		nReset = 1;				//! ゲーム本編の初期化(初期値は"0"以外)

		//! ゲームのプレイヤーに関係する状態
		int     nLv = TET_START_LV;     //! レベル(ミノが落ちる速さ = 1から20まで) -> 0から始まるので表示するときは +1 する
		int     nLines = 0;             //! 消したライン数(レベルアップの条件に使用する)
		u32     nScore = 0;             //! スコア
		int     nHold = 0;              //! ホールドしているミノの種類(0はホールドしていない状態を表す)
		int     nPause = 0;             //! ゲーム中の一時停止(GameProcessing時に有効 / True(ゼロ以外)で停止中)

		//! 現在持っているミノ
		POINT   nCurTetPos = { 0, 0 };  //! (位置)
//		TETPTN	nCurTetOps = { 0 };		//! (形) tetriminos_date.h - tetpat を参照する
		const u16* pCurTetOps = NULL;

		//! ネクスト(次に落ちてくるミノの種類を3つまで表示する機能)
		int nNext[ 3 ] = {
			0
		};

#if 0
		u16 uTetSpace[ 28 ] = {
			// 0～23: 0b1111100000000001
			TET_FIELD,TET_FIELD,TET_FIELD,TET_FIELD,
			TET_FIELD,TET_FIELD,TET_FIELD,TET_FIELD,
			TET_FIELD,TET_FIELD,TET_FIELD,TET_FIELD,
			TET_FIELD,TET_FIELD,TET_FIELD,TET_FIELD,
			TET_FIELD,TET_FIELD,TET_FIELD,TET_FIELD,
			TET_FIELD,TET_FIELD,TET_FIELD,TET_FIELD,
			// 24～27: 0xffff
			TET_BTM,TET_BTM,TET_BTM,TET_BTM
		};
#else
		TETSPACE uTetSpace = {
			TET_FIELD, TET_FIELD, TET_FIELD, TET_FIELD,
			TET_FIELD, TET_FIELD, TET_FIELD, TET_FIELD,
			TET_FIELD, TET_FIELD, TET_FIELD, TET_FIELD,
			TET_FIELD, TET_FIELD, TET_FIELD, TET_FIELD,
			TET_FIELD, TET_FIELD, TET_FIELD, TET_FIELD,
			TET_FIELD, TET_FIELD, TET_FIELD, TET_FIELD,
			TET_BTM, TET_BTM, TET_BTM, TET_BTM
		};
		// uTetSpace.uTetSpace[0] = TET_FIELD;
#endif

		//! 表示範囲
		u8 nDispRange = VERTOUTSIDE;  //! 表示範囲の開始位置(Y:5からスタートするため)

		//! DAS(Delay Auto Shift) ... 押しっぱなしの溜め
		//! ARR(Auto Repeat Rate) ... DAS後の移動速度
		u16     nDASTimer;
		u16     nARRTimer;

		//! NESスタイルで使用する変数 --------------------------------------
		//! 現在の重力(１フレームあたりの落下量)
		s16     uFallCount = 60;         //! 落下のカウンタ - GB版テーブル(uGravitrTable)のLv.1が初期値

		//! ガイドラインスタイルで使用する変数 ------------------------------
		//! 現在(Lv毎に設定された値)の重力
#ifdef _WIN32
#else
		Fixed gravity = fixTable[ 0 ];      //! 重力テーブル(fixGravityTable)のLv.1が初期値

		//! 落下量の蓄積
		Fixed fallAccum = 0;                //! 小数点以下も含めた落下量
#endif //! _WIN32

		//! 状態テーブル
		//!  - GameProc関数
		int  GameProc(void);
		int  Reset( void );
		void InitTetSpt( void );				//! 最初のミノ
		void InitTetField(void);			//! フィールドの初期化

		//! 画面にゲーム中の情報を描画する関数類
		void DrawTet(void);                 //! 既に盤面に書き込まれたミノ(BG2)を描画する関数
		void DrawTetSpt(void);              //! 操作しているミノ(スプライト描画)を描画する関数
		void DrawPause(void);               //! ゲーム中の一時停止を描画する関数

		//! ミノの自然落下
		void UpdateFall(void);
		void UpdateFall_NES(void);
		void UpdateFall_Guidelines( void );
		int  UpdateTetSpt(void);
		void UpdateLineFilled(void);        //! 盤面側(BG2)にテトを書き込む
		void UpdateNext(void /*s16 nAbsX, s16 nCheckY*/);   //! 次のテトに変更

		const u16* TetShape(u8 uIdx,u8 uRot,u8 uColor);
		void TetLine(void);

		//! ミノの衝突判定
		int  CheckFall(void);

		//! 衝突判定・移動猶予判定
		int  CanMoveDown(void);

		//! 操作関係の処理
		void KeyHorizon(s16 uIs);
		void KeyCheckingNext(s16 uIs);
		int  MoveChecking(s16 uIsLR,s16 uBottom);
		void KeyMainGame(void);

		//! 操作関係の処理
		u16 uKeyUps;
		u16 uKeyDowns;
		u16 uKeyHelds;

		//! 現在操作しているミノの左上(盤面にからの相対値)
		u16 uSptTet[4];
		SPTTET sptTet = {
			//! X0_0, X0_1, X0_2, X0_3, 
			//! X1_0, X1_1, X1_2, X1_3, 
			//! X2_0, X2_1, X2_2, X2_3, 
			//! X3_0, X3_1, X3_2, X3_3
			0b0000000000000000

		};
};



#endif //_MAINCURRENT_MARK_H_
