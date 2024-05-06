#ifndef SCREENMANAGER_H_INCLUDED
#define SCREENMANAGER_H_INCLUDED

class ScreenManager {
private:
    static ScreenManager *screenManager;

    ScreenManager() {
        currentScreen = GAME_SCREEN;
    }

public:
    int currentScreen;
    static const int HOME_SCREEN = 0;
    static const int GAME_SCREEN = 1;
    static const int GAME_OVER_SCREEN = 2;

    static ScreenManager* getInstance() {
        if (screenManager == nullptr) {
            screenManager = new ScreenManager();
        }
        return screenManager;
    }

    void setScreen(int screen) {
        currentScreen = screen;
    }
};

// Inicializando a variável estática screenManager
ScreenManager* ScreenManager::screenManager = nullptr;

#endif // SCREENMANAGER_H_INCLUDED
