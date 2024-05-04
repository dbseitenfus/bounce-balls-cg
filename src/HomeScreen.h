#ifndef HOMESCREEN_H_INCLUDED
#define HOMESCREEN_H_INCLUDED

#include "ButtonManager.h"

class HomeScreen {

private:
    ButtonManager *buttonManager;

public:
    int widht, height;
    HomeScreen(int _width, int _height) : widht(_widht), height(_height) {
        buttonManager = new ButtonManager();
        addButons();
    }

    static void startButtonAction() {

    }

    void addButons() {
        buttonManager->addButton(widht/2, height/2-100, 100, 50, "Iniciar jogo", Color::GREEN, Color::WHITE, false, startButtonAction);
    }

    void render() {
        buttonManager->render();
    }

};

#endif // HOMESCREEN_H_INCLUDED
