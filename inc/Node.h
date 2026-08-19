/*!
 *	@file   Node.h
 *	@brief  Node rendering functions.
 *	@author Your Name
 * 	@date   2026-05-18
 *
 */

#ifndef NODE_H
#define NODE_H

#ifdef __cplusplus
extern "C" {
#endif

#include "common.h"

#define NODE_MAX    TET_SPACE_MAX

// Node型の前方宣言を追加
struct Node;


/*!
 *  @struct 	Node
 *  @brief      ゲーム盤面(フィールド)の定義
 *               - 行ごとのビットで表現する
 *
 */
typedef struct Node
{
    struct Node* prev;
    struct Node* next;
    u16 uTet;
    u16 nIndex;
} Node;


/*!
 *  @struct 	List
 *  @brief      Nodeのリスト構造
 *
 */
typedef struct tagList
{
    Node* head;
    Node* tail;
} List;


#ifdef __cplusplus
};
#endif //! __cplusplus
#endif //! NODE_H
