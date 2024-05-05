/**

TODO-DO:
    - Fazer destrutores

- Extras:
    - Estrutura de OO para colisão. Classe Collidable possui duas funções virtuais para detecção de colisão e geração do vetor normal para reflexão.
                    Collidable
                    /         \
                  Line ---- Square


*/

#include <GL/glut.h>
#include <GL/freeglut_ext.h> //callback da wheel do mouse.
#include "gl_canvas2d.h"
#include "Square.h"
#include "Ball.h"
#include "Cannon.h"
#include "Vector2.h"
#include "ScreenManager.h"
#include "HomeScreen.h"
#include <string>

using namespace std;

//largura e altura inicial da tela . Alteram com o redimensionamento de tela.
int screenWidth = 500, screenHeight = 500;
HomeScreen *homeScreen;

Square *square;
Ball *ball;
Cannon *cannon;

void render() {
    if(ScreenManager::getInstance()->currentScreen == ScreenManager::HOME_SCREEN) {
        homeScreen->render();
    }else if(ScreenManager::getInstance()->currentScreen == ScreenManager::GAME_SCREEN) {
        CV::clear(0.0f, 0.0f, 0.2f); //TODO: Trocar a cor
        //ball->render();
        cannon->render();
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
    }else if(ScreenManager::getInstance()->currentScreen == ScreenManager::GAME_SCREEN) {
        cannon->updateDirection(x, y);

        if(state == 0) {
            cannon->fire();
        }
    }

}

int main(void) {
    homeScreen = new HomeScreen(screenWidth, screenHeight);
    square = new Square(0, 0, screenHeight, Color::RED, Color::WHITE, 10);
   //square = new Square(screenWidth/2, screenHeight/2, 40, Color::RED, Color::WHITE, 10);
   //ball = new Ball(25,25,10,Color::YELLOW);
   cannon = new Cannon(Vector2(screenWidth/2, 0), Vector2(0,0), square);
   CV::init(screenWidth, screenHeight, "T3 - Daniel Seitenfus");
   CV::run();
}
