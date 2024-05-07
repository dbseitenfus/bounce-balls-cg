/**

TODO-DO:
    - Fazer destrutores
    - Verificar colisão entre square-ball em quinas, em alguns momentos a bola colide centenas de vezes
    - Criar superclasse SCREEN pra evitar duplicação de código
    - Modificar o delay de lançamento de frame para tempo

- Extras:
    - Tela inicial
    - Tela de game over
    - Estrutura de OO e padrões de projeto.
        - COLISÃO: Classe Collidable possui duas funções virtuais para detecção de colisão e geração do vetor normal para reflexão.
                    Collidable
                    /         \
                  Line ---- Square\
        - Screen Manager com design pattern Singleton para gerenciamento de telas.
        - Mediator para ..... ?

    - Interação/reflexão da bola com o canto dos quadrados


*/

#include <GL/glut.h>
#include <GL/freeglut_ext.h> //callback da wheel do mouse.
#include "gl_canvas2d.h"
#include "GameRunner.h"
#include "Vector2.h"
#include "ScreenManager.h"
#include "HomeScreen.h"
#include "GameOverScreen.h"
#include "Frames.h"
#include <string>
#include <iostream>

using namespace std;

int screenWidth = 750, screenHeight = 500;
HomeScreen *homeScreen;
GameRunner *gameRunner;
GameOverScreen *gameOverScreen;
Frames *fpsController;

void render() {
    fpsController->calculateFps();
    int currentScreen = ScreenManager::getInstance()->currentScreen;
    if(currentScreen == ScreenManager::HOME_SCREEN) {
        homeScreen->render();
    } else if(currentScreen == ScreenManager::GAME_SCREEN) {
        gameRunner->render();
    } else if(currentScreen == ScreenManager::GAME_OVER_SCREEN) {
        gameOverScreen->render();
    }
}

//funcao chamada toda vez que uma tecla for pressionada.
void keyboard(int key) {

}

//funcao chamada toda vez que uma tecla for liberada
void keyboardUp(int key) {

}

//funcao para tratamento de mouse: cliques, movimentos e arrastos
void mouse(int button, int state, int wheel, int direction, int x, int y) {
    int currentScreen = ScreenManager::getInstance()->currentScreen;
    if(currentScreen == ScreenManager::HOME_SCREEN) {
        homeScreen->onMouseUpdated(x, y, state);
    } else if(currentScreen == ScreenManager::GAME_SCREEN) {
        gameRunner->onMouseUpdated(x, y, state);
    } else if(currentScreen == ScreenManager::GAME_OVER_SCREEN) {
        //gameOverScreen->render();
    }
}


int main(void) {
    fpsController = new Frames();
    homeScreen = new HomeScreen(screenWidth, screenHeight);
    gameRunner = new GameRunner(screenWidth, screenHeight);
    gameOverScreen = new GameOverScreen(screenWidth, screenHeight);
   CV::init(screenWidth, screenHeight, "T3 - Daniel Seitenfus");
   CV::run();
}
