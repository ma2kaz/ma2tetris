/*!
 *	@file   02_main_current.h
 *	@brief  Main rendering functions.
 *	@author Your Name
 *  @date   2026-06-16
 *
 */


#ifndef _MAINCURRENT_MARK_H_
#define _MAINCURRENT_MARK_H_

#include "ma2tetris.h"
#include "tetriminos_date.h"
#include "02_main_game.h"
#include "fixed.h"

#include "debug.h"

#if ENABLED_NODE
#include "Node.h"
#endif //! ENABLED_NODE

#include <stdlib.h>
#include <stdint.h>

#define VERTOUTSIDE         5   //! 画面外の行数


class MainGameScene;



class CurrentGames /*: public MainGameScene*/
{
	public:
		CurrentGames() = default;
		void Reset( void ) {
			nLv = TET_START_LV;
			nLines = 0;
			nScore = 0;
			nHold = 0;

			nCurTetOps = tetpat[ rand() % 6 ];

			for (u16 i = 0; i < 3; i++) {
				nNext[ i ] = 0;
			}

			nCurTetPos.x = 0;
			nCurTetPos.y = 0;

			//! 表示範囲
			nDispRange = VERTOUTSIDE;  //! 表示範囲の開始位置(Y:5からスタートするため)

			//! 
			for (u16 i = 0; i < 25; i++) {
				uTetSpace[ i ] = 0b1111100000000001;
			}
			for (u16 i = 25; i < 28; i++) {
				uTetSpace[ i ] = 0xffff;
			}

			//! ガイドラインスタイルの初期化
			gravity = fixTable[ 0 ];    //! 重力テーブル(fixGravityTable)のLv.1が初期値
			fallAccum = Fixed( 0, 0 );  //! 落下量の蓄積を初期化

			//! 最初のミノ作成
			InitTet();

		}

		//!
		int     nLv = TET_START_LV;                //! レベル(ミノが落ちる速さ = 1から20まで) -> 0から始まるので表示するときは +1 する
		int     nLines = 0;             //! 消したライン数(レベルアップの条件に使用する)
		u32     nScore = 0;             //! スコア
		int     nHold = 0;              //! ホールドしているミノの種類(0はホールドしていない状態を表す)
		int     nPause = 0;             //! ゲーム中の一時停止(GameProcessing時に有効 / True(ゼロ以外)で停止中)

		//! 現在持っているミノ
		Point   nCurTetPos = { 0, 0 };  //! (位置)
		TETPTN	nCurTetOps = { 0 };		//! (形) tetriminos_date.h - tetpat を参照する

		//! ネクスト(次に落ちてくるミノの種類を3つまで表示する機能)
		int nNext[ 3 ] = {
			0
		};

		u16 uTetSpace[ 28 ] = {
			// 0～23: 0b1111100000000001
			0b1111100000000001,0b1111100000000001,0b1111100000000001,0b1111100000000001,
			0b1111100000000001,0b1111100000000001,0b1111100000000001,0b1111100000000001,
			0b1111100000000001,0b1111100000000001,0b1111100000000001,0b1111100000000001,
			0b1111100000000001,0b1111100000000001,0b1111100000000001,0b1111100000000001,
			0b1111100000000001,0b1111100000000001,0b1111100000000001,0b1111100000000001,
			0b1111100000000001,0b1111100000000001,0b1111100000000001,0b1111100000000001,
			// 24～27: 0xffff
			0xffff,0xffff,0xffff,0xffff
		};

			//! 表示範囲
		u8 nDispRange = VERTOUTSIDE;  //! 表示範囲の開始位置(Y:5からスタートするため)


		//! 
		u16     nDASTimer;
		u16     nARRTimer;

		//! NESスタイルで使用する変数 --------------------------------------
		//! 現在の重力(１フレームあたりの落下量)
		s16     uFallCount = 60;         //! 落下のカウンタ - GB版テーブル(uGravitrTable)のLv.1が初期値

		//! ガイドラインスタイルで使用する変数 ------------------------------
		//! 現在(Lv毎に設定された値)の重力
		Fixed gravity = fixTable[ 0 ];      //! 重力テーブル(fixGravityTable)のLv.1が初期値

		//! 落下量の蓄積
		Fixed fallAccum = 0;                //! 小数点以下も含めた落下量

		//! 状態テーブル
		//!  - GameProc関数
		int GameProc(void);

		//! 画面にゲーム中の情報を描画する関数類
		void DrawTet(void);                 //! 既に盤面に書き込まれたミノ(BG2)を描画する関数
		void DrawTetSpt(void);              //! 操作しているミノ(スプライト描画)を描画する関数
		void DrawPause(void);               //! ゲーム中の一時停止を描画する関数

		//! 最初のミノ
		void InitTet( void );

		//! ミノの自然落下
		void UpdateFall(void);
		void UpdateFall_NES(void);
		void UpdateFall_Guidelines( void );
		void UpdateTetSpt(void);
		void UpdateLineFilled(void);        //! 盤面側(BG2)にテトを書き込む
		void UpdateNext(void /*s16 nAbsX, s16 nCheckY*/);   //! 次のテトに変更
		int UpdateTet(void);               //! 現在動かしているミノの形状を更新する(回転も含む)

		//! ミノの衝突判定
		int CheckFall(void);

		//! 衝突判定・移動猶予判定
		int CanMoveDown(void);

		//! 操作関係の処理
		void KeyHoraizon(s16 uIs);
		void KeyMainGame(void);

		//! 操作関係の処理
		u16 uKeyUps;
		u16 uKeyDowns;
		u16 uKeyHelds;

		//! 現在操作しているミノの左上(盤面にからの相対値)
		SPTTET sptTet = {
			{ -1, -1, -1, -1 },
			-1,
			-1,
			-1                      //! nBest ... 最も底面の値
		};

};



#endif //_MAINCURRENT_MARK_H_
