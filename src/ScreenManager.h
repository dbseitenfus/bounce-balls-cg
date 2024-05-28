/**
 * @file ScreenManager.h
 * @brief Define a classe ScreenManager responsável pela gestão das telas do jogo.
 * Ela utiliza o padrão de projeto Singleton.
 */

#ifndef SCREENMANAGER_H_INCLUDED
#define SCREENMANAGER_H_INCLUDED

/**
 * @class ScreenManager
 * @brief Gerencia as diferentes telas do jogo (home, jogo, game over).
 */
class ScreenManager {
private:
    static ScreenManager *screenManager; /**< Instância singleton do ScreenManager. */

    /**
     * @brief Construtor privado para implementar o padrão singleton.
     */
    ScreenManager() {
        currentScreen = HOME_SCREEN;
    }

public:
    static const int HOME_SCREEN = 0;
    static const int GAME_SCREEN = 1;
    static const int GAME_OVER_SCREEN = 2;
    int currentScreen; /**< Tela atual sendo exibida. */

    /**
     * @brief Obtém a instância singleton do ScreenManager.
     * @return Ponteiro para a instância do ScreenManager.
     */
    static ScreenManager* getInstance() {
        if (screenManager == nullptr) {
            screenManager = new ScreenManager();
        }
        return screenManager;
    }

    /**
     * @brief Define a tela atual a ser exibida.
     * @param screen A tela a ser exibida.
     */
    void setScreen(int screen) {
        currentScreen = screen;
    }

    /**
     * @brief Obtém a tela atual sendo exibida.
     * @return O código da tela atual.
     */
    int getCurrentScreen() const {
        return currentScreen;
    }
};

// Inicializando a variável estática screenManager
ScreenManager* ScreenManager::screenManager = nullptr;

#endif // SCREENMANAGER_H_INCLUDED
