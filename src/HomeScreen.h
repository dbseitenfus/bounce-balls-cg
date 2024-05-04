#ifndef HOMESCREEN_H_INCLUDED
#define HOMESCREEN_H_INCLUDED

#include "ButtonManager.h"
#include "ScreenManager.h"

class HomeScreen {

private:
    ButtonManager *buttonManager;

public:
    int width, height;
    HomeScreen(int _width, int _height) : width(_width), height(_height) {
        buttonManager = new ButtonManager();
        addButons();
    }

    static void startButtonAction() {
        ScreenManager::getInstance()->setScreen(ScreenManager::GAME_SCREEN);
    }

    void addButons() {
        buttonManager->addButton(width/2-100, height/2-70-40, width/2+100, height/2-70+40, "Iniciar jogo", Color::GREEN, Color::WHITE, false, startButtonAction);
    }

    void render() {
        buttonManager->render();
    }

    void onMouseUpdated(int mx, int my, int state) {
        buttonManager->onMouseUpdated(mx, my, state);
    }

};

#endif // HOMESCREEN_H_INCLUDED
