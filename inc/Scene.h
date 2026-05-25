<<<<<<< HEAD
/*!
 *
 */



#ifndef _SCENE_H_
#define _SCENE_H_


#include "ma2tetris.h"



class Scene
{
public:
    virtual void onEnter() = 0;
    virtual void onUpdate() = 0;
    virtual void onExit() = 0;

    virtual void Init_BGx( void ) = 0;
    virtual void Init_Sprite( void ) = 0;           //! スプライトの初期化
    virtual void SetPalette( void ) = 0;



};

#endif //_SCENE_H_

=======
/*!
 *
 */



#ifndef _SCENE_H_
#define _SCENE_H_


#include "ma2tetris.h"



class Scene
{
public:
    virtual void onEnter() = 0;
    virtual void onUpdate() = 0;
    virtual void onExit() = 0;

    virtual void Init_BGx( void ) = 0;
    virtual void Init_Sprite( void ) = 0;           //! スプライトの初期化
    virtual void SetPalette( void ) = 0;



};

#endif //_SCENE_H_

>>>>>>> 7a597f67b01faba60b5b546452ab24bfdb597044
