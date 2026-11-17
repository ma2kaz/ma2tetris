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

#include <stdlib.h>
#include <stdint.h>

#define LV_MAX				19			//! 表示では +1 される
#define SCORE_MAX			99999999	//! 0x05F5E0FF
#define LINE_NAX			SCORE_MAX

#define HOLD_NONE			-1			//! HOLDしているミノが無い状態

#define VERTOUTSIDE         4   //! 画面外の行数
#define LOWEST              23  //! 盤面の一番下の更に下側(底辺)のラインを表す値

#define DAS                 10  //! DAS(Delay Auto Shift) ... 押しっぱなしの溜め
#define ARR                 1   //! ARR(Auto Repeat Rate) ... DAS後の移動速度
#define CNTPOS_X            3   //! テトの基準X座標(左側X:0 →  9:右側X)


class MainGameScene;



class CurrentGames /*: public MainGameScene*/
{
	public:
		CurrentGames() = default;

		//! 状態テーブル
		//!  - GameProc関数
		int  GameProc(void);
		int  Reset( void );
		void InitTetSpt(void);				//! スプライト描画の設定(初期値)・最初のミノ
		void InitTetField(void);			//! フィールドの初期化
		void InitTetFieldColor(void);		//! フィールドの初期化(ミノの色)

		//! 画面にゲーム中の情報を描画する関数類
		void DrawTet(u16 uColor);
		void DrawTetUpdated(void/*u16 uColor*/);
		void DrawTetReview(void);
		void DrawTetMove(void);				//! ミノを描画する関数 - 動いているミノはBG1で書く場合
		void DrawTetSpt(void);              //! 操作しているミノ(スプライト描画)を描画する関数
		void DrawTetSupport(LPTBL lpTbl, s16 nBaseX, s16 nBaseY, u16 uBits, u16 uColor);	//! 補助情報(共通部分)
		void DrawTetHold(LPTBL lpTbl, s16 nBaseX, s16 nBaseY);		//! Hold
		void DrawTetNext(LPTBL lpTbl, s16 nBaseX, s16 nBaseY);		//! Next
		void DrawPause(void);               //! ゲーム中の一時停止を描画する関数

		//! ミノの自然落下
		u16  UpdateFall(void);
		void UpdateFall_NES(void);
		void UpdateFall_Guidelines( void );
		void UpdateConfirm(void);
		void _UpdateLineFilled(void);
		void UpdateLineFilled(void);				        //! 盤面側(BG1)にテトを書き込む
		void UpdateNext(void /*s16 nAbsX, s16 nCheckY*/);   //! 次のテトに変更

		//! ミノの衝突判定
		int  CheckFall(void);

		//! 衝突判定・移動猶予判定
		int  CanMoveDown(void);

		//! 操作関係の処理
		void KeyMainGame(void);
		s16  KeyDirectional(const s16 uIsLR,const s16 uIsUB);
		s16  KeyRotate(const s16 uIsCW);

		//! Lv・スコア・消したライン数 の管理
		void SetScoreInc(u32 uAddLine, u32 uAddScore);
		void SetFisherYatesShuffle(u16 nChange);
		void SetTetNextUpdate(s16* puTetNextPrev,s16* puTetNextPlace);
		void SetTetNext(void);
		void SetTetNextAll(void);
		void SetHold(void);
		const int GetDispRange(void);
		int GetLevel(void);
		int GetScoreInc(void);
		int GetLines(void);
		int GetTetNext(u16 n);
		s16 GetTetNextPlace(void);
		int GetHold(void);
		s16 GetHoldTet(void);
		s16 GetCurrentTet(void);

#ifdef _SDL
#else
		TBL TetTbl = {
			.dst = (u16*)SCREEN_BASE_BLOCK(MAP01),
			.src = (u16*)tetriminosMap,
			.pal = 2
		};
#endif	//! _SDL
		u16 SetBG1TileBase(u16 uBase);
		u16 GetBG1TileBase(void);

		void SetKeyUps(const u16 uKey);
		void SetKeyDowns(const u16 uKey);
		void SetKeyHelds(const u16 uKey);

#ifdef _WIN32
		//! TETCUR
		TETCUR TetCur(void);

		//! TETSPACE
		TETSPACE TetSpace(void);
#endif //! _WIN32

	private:
		//! ゲーム本編の初期化(1 = 初期化実行 / 0 = 初期化はされて、本編を動かせる状態)
		int		nReset = 1;						//! ゲーム本編の初期化(初期値は"0"以外)

		//! ゲームのプレイヤーに関係する状態
		int     nLv = TET_START_LV;					//! レベル(ミノが落ちる速さ = 1から20まで) -> 0から始まるので表示するときは +1 する
		u32     nLines = 0;             			//! 消したライン数(レベルアップの条件に使用する)
		u32     nScore = 0;				     		//! スコア
		int     nHold = 0;			         		//! ホールド機能の状態(0はホールドをまだ使用していないしていない状態を表す)
		s16     nHoldTet = HOLD_NONE;				//! ホールドしているミノの種類(-1: はホールドしていない状態を表す / 0-6:ミノの種類)
		int     nPause = 0;			 				//! ゲーム中の一時停止(GameProcessing時に有効 / True(ゼロ以外)で停止中)
		s16		nMovingPeriod = TET_MOVING_PERIOD;	//! ミノ衝突後の移動猶予時間(FPS単位)
		int		nSensitivity = 4;					//! 操作の感度(KeyMainGame関数で値は、1～ に変更される)
		int		nSensitivityCount = 0;				//! 操作の感度カウント
		s16		uTetNextPrev = uTetNextPlace - 1;	//! 現在のミノのNext状の位置
		s16		uTetNextPlace = 1;					//! 次のテトの順番セットの参照位置
		u16		uTetNext[TET_NEXT_SHUFFLE];			//! 次のテト(順番セット: 2xセット)
													//! データ内容は、0:I / 1:O / 2:S / 3:Z / 4:J / 5:L / 6:T

		//! 現在持っているミノ
		TETCUR	uCurTet = {
			{0,0},			//! (位置) X:0 - 9 / Y:0 - 24
			&uTetShp[0],	//! (形) tetriminos_date.h - tetpat を参照する
			{0,0,0},		//! ミノの(形・回転・色)
			0,
			0
		};

		// uTetSpaceのuSpace配列を初期化
#ifdef ENABLED_NODE
		TETSPACE uTetSpace;
#else
		TETSPACE uTetSpace = {
			{
				TET_FIELD,TET_FIELD,TET_FIELD,TET_FIELD,				//! 画面外: 0 - 3 
				TET_FIELD,TET_FIELD,TET_FIELD,TET_FIELD,TET_FIELD,	//! 画面内: 4 - 8
				TET_FIELD,TET_FIELD,TET_FIELD,TET_FIELD,TET_FIELD,	//! 画面内: 9 - 13
				TET_FIELD,TET_FIELD,TET_FIELD,TET_FIELD,TET_FIELD,	//! 画面内: 14 - 18
				TET_FIELD,TET_FIELD,TET_FIELD,TET_FIELD,TET_FIELD,	//! 画面内: 19 - 23
				TET_BTM,TET_BTM,TET_BTM,TET_BTM						//! 底辺: 24 - 27
			}
			// uColorの初期化が必要ならここに追加
		};
#endif //! ENABLED_NODE

		//! 表示範囲
		u8 nDispRange = VERTOUTSIDE;  //! 表示範囲の開始位置(Y:4からスタートするため)

		//! DAS(Delay Auto Shift) ... 押しっぱなしの溜め
		//! ARR(Auto Repeat Rate) ... DAS後の移動速度
		u16     nDASTimer;
		u16     nARRTimer;

		//! NESスタイルで使用する変数 --------------------------------------
		//! 現在の重力(１フレームあたりの落下量)
		s16     uFallCount = 60;   			//! 落下のカウンタ - GB版テーブル(uGravitrTable)のLv.1が初期値

		//! ガイドラインスタイルで使用する変数 ------------------------------
		//! 現在(Lv毎に設定された値)の重力
#ifdef _SDL
#else
		Fixed gravity = fixTable[ 0 ];      //! 重力テーブル(fixGravityTable)のLv.1が初期値

		//! 落下量の蓄積
		Fixed fallAccum = 0;                //! 小数点以下も含めた落下量
#endif //! _SDL

		//! 操作関係の処理
		u16 uKeyUps;
		u16 uKeyDowns;
		u16 uKeyHelds;

};



#endif //_MAINCURRENT_MARK_H_
