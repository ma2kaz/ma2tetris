<<<<<<< HEAD
/*!
 *	@file   key.h
 *	@brief  scankey source file.
 *	@author ma2 (Source of repost: https://dumbo001.hatenablog.com/entry/2017/12/11/000000)
 *  @date   2026-05-03
 *
 */


#ifndef _SCANKEY_H_
#define _SCANKEY_H_

#ifdef __cplusplus
extern "C" {
#endif //! __cplusplus


//! Write a common header.
#include <gba_types.h>
#include <gba_input.h>


//! Describe constants.
#define KEY_REPEAT_CNT		30
#define KEY_REPEAT_DLY		60


//! Describe the structure.
typedef struct {
	u32 cnt;				//! Current Key.
	u32 trg;				//! Pressed Key.
	u32 off;				//! Released Key.
	u32 rep;				//! Repeat Key.
} ST_KEY;


//! Write a prototype declaration.
void KeyInit( void );
void KeyExec( void );

u32 KeyGetCnt( void );
u32 KeyGetTrg( void );
u32 KeyGetOff( void ) ;
u32 KeyGetRep( void );


#ifdef __cplusplus
};
#endif //! __cplusplus
#endif //! _SCANKEY_H_

=======
/*!
 *	@file   key.h
 *	@brief  scankey source file.
 *	@author ma2 (Source of repost: https://dumbo001.hatenablog.com/entry/2017/12/11/000000)
 *  @date   2026-05-03
 *
 */


#ifndef _SCANKEY_H_
#define _SCANKEY_H_

#ifdef __cplusplus
extern "C" {
#endif //! __cplusplus


//! Write a common header.
#include <gba_types.h>
#include <gba_input.h>


//! Describe constants.
#define KEY_REPEAT_CNT		30
#define KEY_REPEAT_DLY		60


//! Describe the structure.
typedef struct {
	u32 cnt;				//! Current Key.
	u32 trg;				//! Pressed Key.
	u32 off;				//! Released Key.
	u32 rep;				//! Repeat Key.
} ST_KEY;


//! Write a prototype declaration.
void KeyInit( void );
void KeyExec( void );

u32 KeyGetCnt( void );
u32 KeyGetTrg( void );
u32 KeyGetOff( void ) ;
u32 KeyGetRep( void );


#ifdef __cplusplus
};
#endif //! __cplusplus
#endif //! _SCANKEY_H_

>>>>>>> 7a597f67b01faba60b5b546452ab24bfdb597044
