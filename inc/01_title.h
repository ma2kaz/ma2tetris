<<<<<<< HEAD
/*!
 *  @file 01_title.h
 *
 */


#ifndef _TITLE_H_
#define _TITLE_H_

#include "Scene.h"

class TitleScene : public Scene
{
public:
    void onEnter( void ) override;
    void onUpdate( void ) override;
    void onExit( void ) override;

    void Init_BGx( void ) override;
    void Init_Sprite( void ) override;          //! スプライトの初期化

    void SetPalette( void ) override;
    

private:
    u16 uMenu;

};



#endif //_TITLE_H_
=======
/*!
 *  @file 01_title.h
 *
 */


#ifndef _TITLE_H_
#define _TITLE_H_

#include "Scene.h"

class TitleScene : public Scene
{
public:
    void onEnter( void ) override;
    void onUpdate( void ) override;
    void onExit( void ) override;

    void Init_BGx( void ) override;
    void Init_Sprite( void ) override;          //! スプライトの初期化

    void SetPalette( void ) override;
    

private:
    u16 uMenu;

};



#endif //_TITLE_H_
>>>>>>> 7a597f67b01faba60b5b546452ab24bfdb597044
