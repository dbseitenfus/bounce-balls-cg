/**

TODO-DO:
    - Fazer destrutores
    - Verificar colisão entre square- em quinas, em alguns momentos a bola colide centenas de vezes

- Extras:
    - Estrutura de OO para colisão. Classe Collidable possui duas funções virtuais para detecção de colisão e geração do vetor normal para reflexão.
                    Collidable
                    /         \
                  Line ---- Square


*/

#include <GL/glut.h>
#include <GL/freeglut_ext.h> //callback da wheel do mouse.
#include "gl_canvas2d.h"
#include "GameRunner.h"
#include "Vector2.h"
#include "ScreenManager.h"
#include "HomeScreen.h"
#include <string>

using namespace std;

int screenWidth = 750, screenHeight = 800;
HomeScreen *homeScreen;
GameRunner *gameRunner;

void render() {
    if(ScreenManager::getInstance()->currentScreen == ScreenManager::HOME_SCREEN) {
        homeScreen->render();
    }else if(ScreenManager::getInstance()->currentScreen == ScreenManager::GAME_SCREEN) {
        gameRunner->render();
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
    if(ScreenManager::getInstance()->currentScreen == ScreenManager::HOME_SCREEN) {
        homeScreen->onMouseUpdated(x, y, state);
    } else if(ScreenManager::getInstance()->currentScreen == ScreenManager::GAME_SCREEN) {
        gameRunner->onMouseUpdated(x, y, state);
    }
}

int main(void) {
    homeScreen = new HomeScreen(screenWidth, screenHeight);
    gameRunner = new GameRunner(screenWidth, screenHeight);
   CV::init(screenWidth, screenHeight, "T3 - Daniel Seitenfus");
   CV::run();
}
