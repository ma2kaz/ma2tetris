<<<<<<< HEAD
/*!
 *  @file       02_main_game.h
 *
 */


#ifndef _MAINGAME_MARK_H_
#define _MAINGAME_MARK_H_

#include "Scene.h"
#include "ma2tetris.h"
#include "tetriminos_date.h"
#include "fixed.h"

#if ENABLED_NODE
#include "Node.h"
#endif //! ENABLED_NODE

#define STATE_COUNT         4   //! class MainGameScene 内のop_tableの要素数
                                //!  - PreGameCountdown、
                                //!  - GameProcessing、
                                //!  - GameOver
                                //!  の各状態に対応します。

#define LOWEST              25  //! 盤面の一番下の更に下側(底辺)のラインを表す値
#define VERTOUTSIDE         5   //! 画面外の行数

#define DAS                 10  //! DAS(Delay Auto Shift) ... 押しっぱなしの溜め
#define ARR                 1   //! ARR(Auto Repeat Rate) ... DAS後の移動速度


extern const Fixed fixTable[ TET_LEVEL_MAX + 1 ];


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
    class CurrentGames
    {
        public:
            CurrentGames() = default;
            void Reset( void ) {
                nLv = 0;
                nLines = 0;
                nScore = 0;
                nHold = 0;

                for (u16 i = 0; i < 3; i++) {
                    nNext[ i ] = 0;
                }

                nCurTetPos.x = 0;
                nCurTetPos.y = 0;

                //! 表示範囲
                nDispRange = VERTOUTSIDE;  //! 表示範囲の開始位置(Y:5からスタートするため)
                for (u16 i = 0; i < 28; i++) {
                    nTetIndex[ i ] = i;
                }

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
				
#if ENABLED_NODE
                //! Node の初期化
                NodeRearrange();
#endif //! ENABLED_NODE


            }

#if ENABLED_NODE
            //! Node の初期化
            void NodeRearrange( void )
            {
                //! Nodesの初期化
                u16 n;
                for( n = 0; n < NODE_MAX; n++) {
                    nodes[n].prev = (n > 0) ? &nodes[n - 1] : NULL;
                    nodes[n].next = (n < NODE_MAX - 1) ? &nodes[n + 1] : NULL;
                    nodes[n].uTet = 0;
#if 1
                    nodes[n].nRowIndex = n;
#endif //! Nodeの定義
                }

				//! Node の先頭・終端を定義
				list.head = &nodes[ 0 ];
				list.tail = &nodes[ NODE_MAX - 1 ];

                for ( n = 0; n < 25; n++) {
//                    uTetSpace[ n ] = 0b1111100000000001;
					nodes[n].uTet = 0b1111100000000001;
                }
                for ( n = 25; n < 28; n++) {
//                    uTetSpace[ n ] = 0xffff;
					nodes[n].uTet = 0xffff;
                }

            }

			//! Node を底辺側から見る
			Node* GetTail( Node* n )
			{
				while( n->next != NULL ) {
					n = n->next;
				}
				return n;
			}
#endif //! ENABLED_NODE


			//!
            int     nLv = 0;                //! レベル(テトリミノが落ちる速さ = 1から20まで) -> 0から始まるので表示するときは +1 する
            int     nLines = 0;             //! 消したライン数(レベルアップの条件に使用する)
            u32     nScore = 0;             //! スコア
            u16     nCurrentTet = 0;        //! 現在持っているテトリミノ(形)
            Point   nCurTetPos = { 0, 0 };  //! 現在持っているテトリミノ(位置)
            int     nHold = 0;              //! ホールドしているミノの種類(0はホールドしていない状態を表す)
            int     nPause = 0;             //! ゲーム中の一時停止(GameProcessing時に有効 / True(ゼロ以外)で停止中)

            //! ネクスト(次に落ちてくるミノの種類を3つまで表示する機能)
            int nNext[ 3 ] = {
                0
            };

#if ENABLED_NODE
			List list;
            Node nodes[ NODE_MAX ];
            u8 nTetIndex[ 28 ] = {
                //! 上部画面外(テトリミノが落ちてくる場所)
                0,  1,  2,  3,  4, 
                //! 画面内(テトリミノの配置可能範囲) / Y: 5-24
                5,  6,  7,  8,  9, 10, 11, 12, 13, 14, 
                15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 
                //! 底辺(テトリミノが落ちてきたときに衝突判定をするための壁)
                25 
            };

#else
            u16 uTetSpace[ 28 ] = {
                0b1111100000000001
            };

#endif //! ENABLED_NODE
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

            //! 
            s8 nBtm[ 4 ] = { -1, -1, -1, -1 };    //! テトリミノの4ブロックのY座標(ブロックが無い場合は-1)
            s16 nLeftX = -1;
        	s16 nRightX = -1;


    } currentGames;

    //! 状態テーブルの定義 --------------------------------------------------------
    typedef int (MainGameScene::*OPFUNC)( void );
    OPFUNC op_table[ STATE_COUNT ];

    //! 状態テーブルの初期化
    void Table_Init( void );

    int nOp_current = 0;    //! 最初はゲーム前のカウントダウンからスタートする
    u32 nOp_Prog_fps = 0;   //! ゲーム前のカウントダウンの状態を初期化
    int nOp_Prog_Count = 0; //! ゲーム前のカウントダウンの状態進行

    //! 状態テーブルの状態 --------------------------------------------------------
    int PreGameCountdown( void );   //! ゲーム前のカウントダウン
    int GameProcessing( void );     //! ゲーム中の処理
    int GameOver( void );           //! ゲームオーバー

    //! 画面にゲーム中の情報を描画する関数類
    void DrawInfo( void );
    void DrawTetriminos( void );
    void DrawTetriminosShaping( void );
    void DrawPause( void );

    //! テトリミノの自然落下
    void UpdateFall( void );
    void UpdateFall_NES( void );
    void UpdateFall_Guidelines( void );

    int CollisionCheck( int x, int y );

    int CanMoveDown( void );

    //! 操作関係の処理
    u16 uKeyUps;
    u16 uKeyDowns;
	u16 uKeyHelds;

    void KeyHoraizon( u16 uIsRight );
    void KeyMainGame();  //! ゲーム中の操作関係の処理

    //! スプライト個別の設定
    int ArrgtSptCount( int nOAMBase );      //! カウントダウンのスプライト割当(表示はしない)
    int ArrgtSptTet( int nOAMBase );        //! テトリミノのスプライト割当(表示はしない)
    void SetSptCount( int nVisible, int nX, int nY );

    OAMRNG oamRngCount;             //! カウントダウンのスプライトのOAMインデックス範囲
    OAMRNG oamRngTet;               //! テトリミノのスプライトのOAMインデックス範囲

};



#endif //_MAINGAME_MARK_H_
=======
/*!
 *  @file       02_main_game.h
 *
 */


#ifndef _MAINGAME_MARK_H_
#define _MAINGAME_MARK_H_

#include "Scene.h"
#include "ma2tetris.h"
#include "tetriminos_date.h"
#include "fixed.h"
#include "Node.h"

#define STATE_COUNT         4   //! class MainGameScene 内のop_tableの要素数
                                //!  - PreGameCountdown、
                                //!  - GameProcessing、
                                //!  - GameOver
                                //!  の各状態に対応します。

#define LOWEST              25  //! 盤面の一番下の更に下側(底辺)のラインを表す値
#define VERTOUTSIDE         5   //! 画面外の行数

#define DAS                 10  //! DAS(Delay Auto Shift) ... 押しっぱなしの溜め
#define ARR                 1   //! ARR(Auto Repeat Rate) ... DAS後の移動速度


extern const Fixed fixTable[ TET_LEVEL_MAX + 1 ];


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
    class CurrentGames
    {
        public:
            CurrentGames() = default;
            void Reset( void ) {
                nLv = 0;
                nLines = 0;
                nScore = 0;
                nHold = 0;

                for (u16 i = 0; i < 3; i++) {
                    nNext[ i ] = 0;
                }

                nCurTetPos.x = 0;
                nCurTetPos.y = 0;

                //! 表示範囲
                nDispRange = VERTOUTSIDE;  //! 表示範囲の開始位置(Y:5からスタートするため)
                for (u16 i = 0; i < 28; i++) {
                    nTetIndex[ i ] = i;
                }

                //! ガイドラインスタイルの初期化
                gravity = fixTable[ 0 ];    //! 重力テーブル(fixGravityTable)のLv.1が初期値
                fallAccum = Fixed( 0, 0 );  //! 落下量の蓄積を初期化

				

                //! Node の初期化
                NodeRearrange();

            }

            //! Node の初期化
            void NodeRearrange( void )
            {
                //! Nodesの初期化
                u16 n;
                for( n = 0; n < NODE_MAX; n++) {
                    nodes[n].prev = (n > 0) ? &nodes[n - 1] : NULL;
                    nodes[n].next = (n < NODE_MAX - 1) ? &nodes[n + 1] : NULL;
                    nodes[n].uTet = 0;
#if 1
                    nodes[n].nRowIndex = n;
#endif //! Nodeの定義
                }

				//! Node の先頭・終端を定義
				list.head = &nodes[ 0 ];
				list.tail = &nodes[ NODE_MAX - 1 ];

                for ( n = 0; n < 25; n++) {
//                    uTetSpace[ n ] = 0b1111100000000001;
					nodes[n].uTet = 0b1111100000000001;
                }
                for ( n = 25; n < 28; n++) {
//                    uTetSpace[ n ] = 0xffff;
					nodes[n].uTet = 0xffff;
                }

            }

			//! Node を底辺側から見る
			Node* GetTail( Node* n )
			{
				while( n->next != NULL ) {
					n = n->next;
				}
				return n;
			}


			//!
            int     nLv = 0;                //! レベル(テトリミノが落ちる速さ = 1から20まで) -> 0から始まるので表示するときは +1 する
            int     nLines = 0;             //! 消したライン数(レベルアップの条件に使用する)
            u32     nScore = 0;             //! スコア
            u16     nCurrentTet = 0;        //! 現在持っているテトリミノ(形)
            Point   nCurTetPos = { 0, 0 };  //! 現在持っているテトリミノ(位置)
            int     nHold = 0;              //! ホールドしているミノの種類(0はホールドしていない状態を表す)
            int     nPause = 0;             //! ゲーム中の一時停止(GameProcessing時に有効 / True(ゼロ以外)で停止中)

            //! ネクスト(次に落ちてくるミノの種類を3つまで表示する機能)
            int nNext[ 3 ] = {
                0
            };

			List list;
            Node nodes[ NODE_MAX ];
/*
            u16 uTetSpace[ 28 ] = {
                0b1111100000000001
            };
*/
            //! 表示範囲
            u8 nDispRange = VERTOUTSIDE;  //! 表示範囲の開始位置(Y:5からスタートするため)
            u8 nTetIndex[ 28 ] = {
                //! 上部画面外(テトリミノが落ちてくる場所)
                0,  1,  2,  3,  4, 
                //! 画面内(テトリミノの配置可能範囲) / Y: 5-24
                5,  6,  7,  8,  9, 10, 11, 12, 13, 14, 
                15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 
                //! 底辺(テトリミノが落ちてきたときに衝突判定をするための壁)
                25 
            };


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

            //! 
            s8 nBtm[ 4 ] = { -1, -1, -1, -1 };    //! テトリミノの4ブロックのY座標(ブロックが無い場合は-1)
            s16 nLeftX = -1;
        	s16 nRightX = -1;


    } currentGames;

    //! 状態テーブルの定義 --------------------------------------------------------
    typedef int (MainGameScene::*OPFUNC)( void );
    OPFUNC op_table[ STATE_COUNT ];

    //! 状態テーブルの初期化
    void Table_Init( void );

    int nOp_current = 0;    //! 最初はゲーム前のカウントダウンからスタートする
    u32 nOp_Prog_fps = 0;   //! ゲーム前のカウントダウンの状態を初期化
    int nOp_Prog_Count = 0; //! ゲーム前のカウントダウンの状態進行

    //! 状態テーブルの状態 --------------------------------------------------------
    int PreGameCountdown( void );   //! ゲーム前のカウントダウン
    int GameProcessing( void );     //! ゲーム中の処理
    int GameOver( void );           //! ゲームオーバー

    //! 画面にゲーム中の情報を描画する関数類
    void DrawInfo( void );
    void DrawTetriminos( void );
    void DrawTetriminosShaping( void );
    void DrawPause( void );

    //! テトリミノの自然落下
    void UpdateFall( void );
    void UpdateFall_NES( void );
    void UpdateFall_Guidelines( void );

    int CollisionCheck( int x, int y );

    int CanMoveDown( void );

    //! 操作関係の処理
    u16 uKeyUps;
    u16 uKeyDowns;
	u16 uKeyHelds;

    void KeyHoraizon( u16 uIsRight );
    void KeyMainGame();  //! ゲーム中の操作関係の処理

    //! スプライト個別の設定
    int ArrgtSptCount( int nOAMBase );      //! カウントダウンのスプライト割当(表示はしない)
    int ArrgtSptTet( int nOAMBase );        //! テトリミノのスプライト割当(表示はしない)
    void SetSptCount( int nVisible, int nX, int nY );

    OAMRNG oamRngCount;             //! カウントダウンのスプライトのOAMインデックス範囲
    OAMRNG oamRngTet;               //! テトリミノのスプライトのOAMインデックス範囲

};



#endif //_MAINGAME_MARK_H_
>>>>>>> 7a597f67b01faba60b5b546452ab24bfdb597044
