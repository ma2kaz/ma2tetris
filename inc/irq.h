<<<<<<< HEAD
/*!
 *  @file   irq.h
 *	@brief  IRQ source file.
 *	@author ma2
 *  @date   2026/04/03
 *
 */


// #pragma once
#ifndef IRQ_H
#define IRQ_H

#ifdef __cplusplus
extern "C" {
#endif


extern volatile u32 current_fps;        //! 現在のFPSを保持する変数
extern volatile u32 frame_processed;    //! フレーム処理の回数をカウントする変数
extern void RepVBlankHandler( void );
extern void VBlankIntr( void );



#ifdef __cplusplus
};
#endif //! __cplusplus
#endif //! IRQ_H

=======
/*!
 *  @file   irq.h
 *	@brief  IRQ source file.
 *	@author ma2
 *  @date   2026/04/03
 *
 */


// #pragma once
#ifndef IRQ_H
#define IRQ_H

#ifdef __cplusplus
extern "C" {
#endif


extern volatile u32 current_fps;        //! 現在のFPSを保持する変数
extern volatile u32 frame_processed;    //! フレーム処理の回数をカウントする変数
extern void RepVBlankHandler( void );
extern void VBlankIntr( void );



#ifdef __cplusplus
};
#endif //! __cplusplus
#endif //! IRQ_H

>>>>>>> 7a597f67b01faba60b5b546452ab24bfdb597044
