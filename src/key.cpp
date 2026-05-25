<<<<<<< HEAD
/*!
 *	@file   key.cpp
 *	@brief  scankey source file.
 *	@author ma2 (Source of repost: https://dumbo001.hatenablog.com/entry/2017/12/11/000000)
 *  @date   2026-05-03
 *
 */


//! ヘッダを記述
#include "key.h"
#include <string.h>

//! 構造体変数宣言を記述
ST_KEY Key;


//---------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief      初期化処理
 *
 */
void KeyInit( void )
{
	//! 初期化処理を記述
	memset( &Key, 0x00, sizeof(ST_KEY) );
	setRepeat( KEY_REPEAT_DLY, KEY_REPEAT_CNT );
}


//---------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief      主になる処理
 *  @details    vblank中に1回だけ呼び出します(チャタリング防止)
 *
 */
void KeyExec( void )
{
	//! 主処理を記述
	scanKeys();
	Key.cnt = keysHeld();
	Key.trg = keysDown();
	Key.off = keysUp();
	Key.rep = keysDownRepeat();
}


//---------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief      現在押されているボタンの取得
 *
 */
u32 KeyGetCnt( void )
{
	return Key.cnt;
}


//---------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief      押された時のボタンの取得
 *
 */
u32 KeyGetTrg( void )
{
	return Key.trg;
}


//---------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief      離された時のボタンの取得
 *
 */
u32 KeyGetOff( void )
{
	return Key.off;
}


//---------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief      キーリピートのボタン
 *
 */
u32 KeyGetRep( void )
{
	return Key.rep;
}


=======
/*!
 *	@file   key.cpp
 *	@brief  scankey source file.
 *	@author ma2 (Source of repost: https://dumbo001.hatenablog.com/entry/2017/12/11/000000)
 *  @date   2026-05-03
 *
 */


//! ヘッダを記述
#include "key.h"
#include <string.h>

//! 構造体変数宣言を記述
ST_KEY Key;


//---------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief      初期化処理
 *
 */
void KeyInit( void )
{
	//! 初期化処理を記述
	memset( &Key, 0x00, sizeof(ST_KEY) );
	setRepeat( KEY_REPEAT_DLY, KEY_REPEAT_CNT );
}


//---------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief      主になる処理
 *  @details    vblank中に1回だけ呼び出します(チャタリング防止)
 *
 */
void KeyExec( void )
{
	//! 主処理を記述
	scanKeys();
	Key.cnt = keysHeld();
	Key.trg = keysDown();
	Key.off = keysUp();
	Key.rep = keysDownRepeat();
}


//---------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief      現在押されているボタンの取得
 *
 */
u32 KeyGetCnt( void )
{
	return Key.cnt;
}


//---------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief      押された時のボタンの取得
 *
 */
u32 KeyGetTrg( void )
{
	return Key.trg;
}


//---------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief      離された時のボタンの取得
 *
 */
u32 KeyGetOff( void )
{
	return Key.off;
}


//---------------------------------------------------------------------------
/*!
 *  @fn
 *  @brief      キーリピートのボタン
 *
 */
u32 KeyGetRep( void )
{
	return Key.rep;
}


>>>>>>> 7a597f67b01faba60b5b546452ab24bfdb597044
