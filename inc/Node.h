/*!
 *	@file   Node.h
 *	@brief  Node rendering functions.
 *	@author Your Name
 * 	@date   2026-05-18
 *
 */


// #pragma once
#ifndef NODE_H
#define NODE_H

#ifdef __cplusplus
extern "C" {
#endif


#include "common.h"

#define NODE_MAX    TET_SPACE_MAX
#define NODE_PREV   0


/*!
 *  @struct 	Node
 *  @brief      ゲーム盤面(フィールド)の定義
 *               - 行ごとのビットで表現する
 *
 */

typedef struct Node
{
#if NODE_PREV
    Node* prev;
#endif //! NODE_PREV
    Node* next;
    u16 uTet;
#if 1
	u16 nRowIndex;
#endif //! Nodeの定義
} Node;



/*!
 *  @struct 	List
 *  @brief      Nodeのリスト構造
 *
 */
typedef struct
{
    Node* head;
    Node* tail;
} List;



#ifdef __cplusplus
};
#endif //! __cplusplus
#endif //! NODE_H
