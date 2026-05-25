<<<<<<< HEAD
/*!
 *  SceneManager.h
 *
 */


#ifndef _SCENEMANAGER_H_
#define _SCENEMANAGER_H_


#include "ma2tetris.h"
#include "Scene.h"



class SceneManager
{

public:
    void init(Scene* start) {
        current = start;
        current->onEnter();
    }

    void update() {
        if (next) {
            current->onExit();
            current = next;
            next = nullptr;
            current->onEnter();
        }
        current->onUpdate();
    }

    void change(Scene* s) {
        next = s;
    }

private:
    Scene* current;
    Scene* next;

};

#endif //_SCENEMANAGER_H_

=======
/*!
 *  SceneManager.h
 *
 */


#ifndef _SCENEMANAGER_H_
#define _SCENEMANAGER_H_


#include "ma2tetris.h"
#include "Scene.h"



class SceneManager
{

public:
    void init(Scene* start) {
        current = start;
        current->onEnter();
    }

    void update() {
        if (next) {
            current->onExit();
            current = next;
            next = nullptr;
            current->onEnter();
        }
        current->onUpdate();
    }

    void change(Scene* s) {
        next = s;
    }

private:
    Scene* current;
    Scene* next;

};

#endif //_SCENEMANAGER_H_

>>>>>>> 7a597f67b01faba60b5b546452ab24bfdb597044
