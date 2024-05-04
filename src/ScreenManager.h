#ifndef SCREENMANAGER_H_INCLUDED
#define SCREENMANAGER_H_INCLUDED

class ScreenManager {

public:

    static const int HOME_SCREEN = 0;
    static const int GAME_SCREEN = 1;

    int currentScreen;

    ScreenManager() {
        currentScreen = HOME_SCREEN;
    }


};


#endif // SCREENMANAGER_H_INCLUDED
