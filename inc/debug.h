/*!
 *	@file   debug.h
 *	@brief  debug source file.
 *	@author Your Name
 *  @date   2026/04/03
 *
 */


// #pragma once
#ifndef DEGUR_H
#define DEGUR_H

#ifdef __cplusplus
extern "C" {
#endif

//! Each Debug value(各デバッグ値)
#define TET_START_LV	4	//! ゲーム開始時のレベル(0から19)
#define TET_CUR_X   	3	//! (位置):X(0-9)
#define TET_CUR_Y   	5	//! (位置):Y(0-24)
#define TET_PTN	    	0	//! (形) tetriminos_date.h - tetpat を参照する



#ifdef __cplusplus
};
#endif //! __cplusplus
#endif //! DEGUR_H
