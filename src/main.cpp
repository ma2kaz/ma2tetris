/*!
 *	@file   main.cpp
 *	@brief  Main source file.
 *	@author ma2
 *  @date   2026-01-30
 *
 */



#include "ma2tetris.h"


SceneManager 	mgr;

LogoScene		logo;
TitleScene		title;
MainGameScene	mainGame;


//! ---------------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief  メイン関数
 *	@return	0
 *
 */
int main( void )
{
	//! 割り込みの初期化
	irqInit();
	//! MaxmodのVBlank処理を呼びつつ、FPS計測も行うハンドラ
	irqSet( IRQ_VBLANK, RepVBlankHandler );
	irqEnable( IRQ_VBLANK );

	//! 乱数の初期化待ち
    init_rand();

	SetMode( MODE_0 | /*OBJ_ENABLE |*/ OBJ_1D_MAP | BG0_ENABLE | BG1_ENABLE );
//	initFont();

	//! Maxmodの初期化
	initAudio();

	//! キー設定(10フレーム待ってから、5フレーム間隔)
//	setRepeat( 10, 5 );

    //! シーンの初期化
//	mgr.init( &logo );		// 最初(ロゴ表示)のシーン
//	mgr.init( &title );		// タイトル表示のシーン
	mgr.init( &mainGame );	// ゲームメインのシーン

	while (1) {
		//! 乱数の元(seek)
		rand() % 2026;

		VBlankIntrWait();
		mmFrame();

		//! キーの状態
		//!   setRepeat 関数は、キーが押し続けられたときにリピート入力(KeyDownRepeat)を
		//!   発生させるまでの遅延と、その後のリピート間隔を設定するために使用されます。
		scanKeys();

		//! シーンチェンジの呼び出し
        mgr.update();

#if 1
		//! VBlank割り込みでFPS計測するためのカウンタをインクリメント
		frame_processed++;
#endif //! FPS計測
	}
	//! mmEnd();
	return 0;
}


