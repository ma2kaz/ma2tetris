<<<<<<< HEAD
/*!
 *	@file   irq.cpp
 *	@brief  IRQ source file. / IRQ(Interrupt Request：割り込み要求)
 *	@author ma2
 *  @date   2026-04-04
 *
 */


#include <gba_video.h>
#include <gba_interrupt.h>
#include <gba_systemcalls.h>
#include <stdio.h>

#include <maxmod.h>				// Maxmod definitions for GBA

#include "ma2tetris.h"


//! フレームカウンタ
volatile u32 vblank_call_count = 0;
volatile u32 frame_processed = 0;
volatile u32 current_fps = 0;


/*!
 *  @fn
 *  @brief  VBlank割り込みを使ったFPS計測の例
 *  @note   VBlank割り込みは、画面の垂直ブランク期間中に発生する割り込みで、フレームの更新タイミングを捉えるのに適しています。
 *  @note   irqSet( IRQ_VBLANK, RepVBlankHandler ); で、
 *          RepVBlankHandler をVBlank割り込みのハンドラとして設定することで、
 *          毎フレームこの関数が呼び出されます。
 * 
 */
void VBlankIntr( void )
{
    //! VBlankの発生回数をカウント
    vblank_call_count++;

    //! 約60回（=約1秒）ごとにメインループの回転数を確認
    if( vblank_call_count >= 60 ){
        current_fps = frame_processed; // 1秒間のループ回数をFPSとする
        frame_processed = 0;
        vblank_call_count = 0;
    }

}


/*!
 *  @fn
 *  @brief  VBlank割り込み中継ハンドラ
 *  @note   この関数から、
 *          1. MaxmodのVBlank処理を呼ぶ
 *          2. FPS計測の処理を呼ぶ
 *
 */
void RepVBlankHandler( void )
{
    // 1. MaxmodのVBlank処理を呼ぶ（必須）
    mmVBlank();

    // 2. フレーム数をカウント
    VBlankIntr();
}


=======
/*!
 *	@file   irq.cpp
 *	@brief  IRQ source file. / IRQ(Interrupt Request：割り込み要求)
 *	@author ma2
 *  @date   2026-04-04
 *
 */


#include <gba_video.h>
#include <gba_interrupt.h>
#include <gba_systemcalls.h>
#include <stdio.h>

#include <maxmod.h>				// Maxmod definitions for GBA

#include "ma2tetris.h"


//! フレームカウンタ
volatile u32 vblank_call_count = 0;
volatile u32 frame_processed = 0;
volatile u32 current_fps = 0;


/*!
 *  @fn
 *  @brief  VBlank割り込みを使ったFPS計測の例
 *  @note   VBlank割り込みは、画面の垂直ブランク期間中に発生する割り込みで、フレームの更新タイミングを捉えるのに適しています。
 *  @note   irqSet( IRQ_VBLANK, RepVBlankHandler ); で、
 *          RepVBlankHandler をVBlank割り込みのハンドラとして設定することで、
 *          毎フレームこの関数が呼び出されます。
 * 
 */
void VBlankIntr( void )
{
    //! VBlankの発生回数をカウント
    vblank_call_count++;

    //! 約60回（=約1秒）ごとにメインループの回転数を確認
    if( vblank_call_count >= 60 ){
        current_fps = frame_processed; // 1秒間のループ回数をFPSとする
        frame_processed = 0;
        vblank_call_count = 0;
    }

}


/*!
 *  @fn
 *  @brief  VBlank割り込み中継ハンドラ
 *  @note   この関数から、
 *          1. MaxmodのVBlank処理を呼ぶ
 *          2. FPS計測の処理を呼ぶ
 *
 */
void RepVBlankHandler( void )
{
    // 1. MaxmodのVBlank処理を呼ぶ（必須）
    mmVBlank();

    // 2. フレーム数をカウント
    VBlankIntr();
}


>>>>>>> 7a597f67b01faba60b5b546452ab24bfdb597044
