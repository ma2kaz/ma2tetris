<<<<<<< HEAD





#ifndef _LOGO_MARK_H_
#define _LOGO_MARK_H_

#include "Scene.h"

class LogoScene : public Scene
{
public:
    void onEnter( void ) override;
    void onUpdate( void ) override;
    void onExit( void ) override;

    void Init_BGx( void ) override;
    void Init_Sprite( void ) override;      //! スプライトの初期化

    void SetPalette( void ) override;


private:
    //! 基準位置
    //  - BG00(フォント)
    //  - BG01(ロゴ)
    vu16 nBaseX;
    vu16 nBaseY;

    //! ロゴの位置を参照する変数
    s16 nPosY;

    //! ロゴの流れる/止まる状態を管理する変数
    u8 nCondition = 0;
};



#endif //_LOGO_MARK_H_
=======





#ifndef _LOGO_MARK_H_
#define _LOGO_MARK_H_

#include "Scene.h"

class LogoScene : public Scene
{
public:
    void onEnter( void ) override;
    void onUpdate( void ) override;
    void onExit( void ) override;

    void Init_BGx( void ) override;
    void Init_Sprite( void ) override;      //! スプライトの初期化

    void SetPalette( void ) override;


private:
    //! 基準位置
    //  - BG00(フォント)
    //  - BG01(ロゴ)
    vu16 nBaseX;
    vu16 nBaseY;

    //! ロゴの位置を参照する変数
    s16 nPosY;

    //! ロゴの流れる/止まる状態を管理する変数
    u8 nCondition = 0;
};



#endif //_LOGO_MARK_H_
>>>>>>> 7a597f67b01faba60b5b546452ab24bfdb597044
