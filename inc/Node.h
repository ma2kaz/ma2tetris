<<<<<<< HEAD
/*!
 *	@file   Node.h
 *	@brief  Node rendering functions.
 *	@author Your Name
 *  @date   2026-05-18
 *
 */


// #pragma once
#ifndef NODE_H
#define NODE_H

#ifdef __cplusplus
extern "C" {
#endif


#include "common.h"

#define NODE_MAX    26


/*!
 *  @struct 	Node
 *  @brief      ゲーム盤面(フィールド)の定義
 *               - 行ごとのビットで表現する
 *
 */
typedef struct Node
{
    Node* prev;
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
=======
/*!
 *	@file   Node.h
 *	@brief  Node rendering functions.
 *	@author Your Name
 *  @date   2026-05-18
 *
 */


// #pragma once
#ifndef NODE_H
#define NODE_H

#ifdef __cplusplus
extern "C" {
#endif


#include "common.h"

#define NODE_MAX    26


/*!
 *  @struct 	Node
 *  @brief      ゲーム盤面(フィールド)の定義
 *               - 行ごとのビットで表現する
 *
 */
typedef struct Node
{
    Node* prev;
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
>>>>>>> 7a597f67b01faba60b5b546452ab24bfdb597044
