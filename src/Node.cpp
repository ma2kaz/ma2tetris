<<<<<<< HEAD
/*!
 *	@file   Node.cpp
 *	@brief  Node rendering functions.
 *	@author Your Name
 *  @date   2026-05-18
 *
 */


#include "common.h"
#if ENABLED_NODE
#include "Node.h"
#endif //! ENABLED_NODE

//! --------------------------------------------------------------------------
/*!
 *  @fn         void TetGameRearrange( void )
 *  @brief      フィールドの組み換えテスト
 *  @details    フィールドで行を消すとき、上の行を下に落とす処理のテスト
 *              消された行は画面外の行に移動するイメージ
 *
 */
/*
void TetGameRearrange( void )
{
    //! Nodesの定義
	Node nodes[ NODE_MAX ];

	//! Nodesの初期化
    u16 n;
    for( n = 0; n < NODE_MAX; n++) {
        nodes[n].prev = (n > 0) ? &nodes[n - 1] : NULL;
        nodes[n].next = (n < NODE_MAX - 1) ? &nodes[n + 1] : NULL;
        nodes[n].uTet = 0;
#if 1
        nodes[n].nRowIndex = n;
//        printf("%2d\n", n);

#endif //! Nodeの定義

    }

}



//! 操作の例
//! 10行目を消して9行目と11行目をつなぐ
//! 10行目だった行は、任意の行(先頭行・最終行)に移動する
void TetGameRearrangeExample( void )
{
    //! Nodesの定義
	Node nodes[ NODE_MAX ];

    u16 nRowToClear = 10;

    {
	    //! 10行目の前の行とつなぐ
        if (nodes[nRowToClear].prev != NULL) {
            nodes[nRowToClear].prev->next = nodes[nRowToClear].next;
        }
	    //! 10行目の次の行とつなぐ
        if (nodes[nRowToClear].next != NULL) {
            nodes[nRowToClear].next->prev = nodes[nRowToClear].prev;
	    }
    }

    //! 10行目を先頭行に移動する例
    {
        nodes[nRowToClear].prev = NULL;
        nodes[nRowToClear].next = &nodes[0];
        nodes[0].prev = &nodes[nRowToClear];
	}

}
*/

=======
/*!
 *	@file   Node.cpp
 *	@brief  Node rendering functions.
 *	@author Your Name
 *  @date   2026-05-18
 *
 */


#include "common.h"
#include "Node.h"


//! --------------------------------------------------------------------------
/*!
 *  @fn         void TetGameRearrange( void )
 *  @brief      フィールドの組み換えテスト
 *  @details    フィールドで行を消すとき、上の行を下に落とす処理のテスト
 *              消された行は画面外の行に移動するイメージ
 *
 */
/*
void TetGameRearrange( void )
{
    //! Nodesの定義
	Node nodes[ NODE_MAX ];

	//! Nodesの初期化
    u16 n;
    for( n = 0; n < NODE_MAX; n++) {
        nodes[n].prev = (n > 0) ? &nodes[n - 1] : NULL;
        nodes[n].next = (n < NODE_MAX - 1) ? &nodes[n + 1] : NULL;
        nodes[n].uTet = 0;
#if 1
        nodes[n].nRowIndex = n;
//        printf("%2d\n", n);

#endif //! Nodeの定義

    }

}



//! 操作の例
//! 10行目を消して9行目と11行目をつなぐ
//! 10行目だった行は、任意の行(先頭行・最終行)に移動する
void TetGameRearrangeExample( void )
{
    //! Nodesの定義
	Node nodes[ NODE_MAX ];

    u16 nRowToClear = 10;

    {
	    //! 10行目の前の行とつなぐ
        if (nodes[nRowToClear].prev != NULL) {
            nodes[nRowToClear].prev->next = nodes[nRowToClear].next;
        }
	    //! 10行目の次の行とつなぐ
        if (nodes[nRowToClear].next != NULL) {
            nodes[nRowToClear].next->prev = nodes[nRowToClear].prev;
	    }
    }

    //! 10行目を先頭行に移動する例
    {
        nodes[nRowToClear].prev = NULL;
        nodes[nRowToClear].next = &nodes[0];
        nodes[0].prev = &nodes[nRowToClear];
	}

}
*/

>>>>>>> 7a597f67b01faba60b5b546452ab24bfdb597044
