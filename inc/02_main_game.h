/*!
 *  @file       02_main_game.h
 *
 */


#ifndef _MAINGAME_MARK_H_
#define _MAINGAME_MARK_H_

#include "Scene.h"
#include "ma2tetris.h"
#include "02_main_current.h"
#include "tetriminos_date.h"
#include "fixed.h"

#include "debug.h"

#if ENABLED_NODE
#include "Node.h"
#endif //! ENABLED_NODE

#include <stdlib.h>
#include <stdint.h>

#define STATE_COUNT         4   //! class MainGameScene 内のop_tableの要素数
                                //!  - PreGameCountdown、
                                //!  - GameProcessing、
                                //!  - GameOver
                                //!  の各状態に対応します。

#define LOWEST              25  //! 盤面の一番下の更に下側(底辺)のラインを表す値

#define DAS                 10  //! DAS(Delay Auto Shift) ... 押しっぱなしの溜め
#define ARR                 1   //! ARR(Auto Repeat Rate) ... DAS後の移動速度
#define CNTPOS_X            3   //! テトの基準X座標(左側X:0 →  9:右側X)

#if 0
extern const Fixed fixTable[ TET_LEVEL_MAX + 1 ];
#endif //! Fixed

class MainGameScene : public Scene
{
public:
    void onEnter( void ) override;
    void onUpdate( void ) override;
    void onExit( void ) override;

    void Init_BGx( void ) override;
    void Init_Sprite( void ) override;          //! スプライトの初期化

    void SetPalette( void ) override;

    //! --------------------------------------------------------------------------
    //! ゲームの進行・スコア
	CurrentGames currentGames;

    //! 状態テーブルの定義 --------------------------------------------------------
    typedef int (MainGameScene::*OPFUNC)( void );
    OPFUNC op_table[ STATE_COUNT ];

    //! 状態テーブルの初期化
    void Table_Init( void );

    int nOp_current = 0;    //! 最初はゲーム前のカウントダウンからスタートする
    u32 nOp_Prog_fps = 0;   //! ゲーム前のカウントダウンの状態を初期化
    int nOp_Prog_Count = 0; //! ゲーム前のカウントダウンの状態進行

    //! 状態テーブルの状態 --------------------------------------------------------
    int GamePreCountdown( void );   //! ゲーム前のカウントダウン
    int GameProcessing( void );     //! ゲーム中の処理
    int GameOver( void );           //! ゲームオーバー

    //! 画面にゲーム中の情報(左右に配置された「レベル」「スコア」等)を描画する関数類
    void DrawInfo( void );

    //! 操作関係の処理(GamePreCountdown, GameOver で使用)
	//! GameProcessing(CurrentGames.GameProcでは使わない)
    u16 uKeyUps;
    u16 uKeyDowns;
	u16 uKeyHelds;

    //! スプライト個別の設定
    int ArrgtSptCount( int nOAMBase );      //! カウントダウンのスプライト割当(表示はしない)
    int ArrgtSptTet( int nOAMBase );        //! テトリミノのスプライト割当(表示はしない)
    void SetSptCount( int nVisible, int nX, int nY );

    OAMRNG oamRngCount;             //! カウントダウンのスプライトのOAMインデックス範囲
    OAMRNG oamRngTet;               //! ミノのスプライトのOAMインデックス範囲

};



#endif //_MAINGAME_MARK_H_
