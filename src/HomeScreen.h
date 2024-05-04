#ifndef HOMESCREEN_H_INCLUDED
#define HOMESCREEN_H_INCLUDED

#include "ButtonManager.h"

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

    }

    void addButons() {
        std::cout << "teste: " << width << ", " << height << std::endl;
        buttonManager->addButton(width/2-100, height/2-70-40, width/2+100, height/2-70+40, "Iniciar jogo", Color::GREEN, Color::WHITE, false, startButtonAction);
    }

    void render() {
        buttonManager->render();
    }

};

#endif // HOMESCREEN_H_INCLUDED
