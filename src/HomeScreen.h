/**
 * @file HomeScreen.h
 * @brief Declaração da classe HomeScreen que representa a tela inicial da aplicação.
 *
 * A classe HomeScreen é responsável por configurar e renderizar a tela inicial da aplicação,
 * incluindo o logotipo, a cor de fundo, as bolas, as bordas e os botões.
 */

#ifndef HOMESCREEN_H_INCLUDED
#define HOMESCREEN_H_INCLUDED

#include "ButtonManager.h"
#include "ScreenManager.h"
#include "Image.h"
#include "Ball.h"
#include <vector>

using namespace std;

/**
 * @class HomeScreen
 * @brief Esta classe representa a tela inicial da aplicação.
 */
class HomeScreen {

private:
    ButtonManager *buttonManager;
    Image *logo;
    Color backgroundColor;
    vector<Ball*> balls;
    vector<Line*> edges;

public:
    int width, height;

    /**
     * @brief Construtor da classe HomeScreen com a largura e altura especificadas.
     * @param _width Largura da tela inicial.
     * @param _height Altura da tela inicial.
     */
    HomeScreen(int _width, int _height) : width(_width), height(_height) {
        backgroundColor = Color::getBackgroundColor();
        setupLogo();
        createEdges();
        createBalls();
        buttonManager = new ButtonManager();
        addButons();
    }

    /**
     * @brief Configura a imagem do logotipo e sua posição na tela inicial.
     */
    void setupLogo() {
        logo = new Image(new Bmp(".\\bounce-balls-cg\\images\\logo.bmp"), 0, 0);
        logo->transparency = true;
        centralizeImage(logo, 0, 0, width, height, 0, 0, 0, 100);
    }

    /**
     * @brief Cria as bolas e define suas posições e direções iniciais.
     */
    void createBalls() {
        Vector2 position;
        position.x = width/2;
        position.y = height/2;
        for(int i=0; i<150; i++) {
            Vector2 direction;
            direction.x = (rand() % 200)-100;
            direction.y = (rand() % 200)-100;
            direction.normalize();
            Ball *ball = new Ball(position, direction, rand()%10, Color::getRandomColor(), rand()%150+50);
            ball->setLaunchFrameDelay(i*2);
            balls.push_back(ball);
        }
    }

    /**
     * @brief Cria as bordas (limites) para a tela inicial.
     */
    void createEdges() {
        int x = 0, y = 0;
        Vector2 p0 = *new Vector2(x, y);
        Vector2 p1 = *new Vector2(x, y+screenHeight);
        Vector2 p2 = *new Vector2(x+screenWidth, y+screenHeight);
        Vector2 p3 = *new Vector2(x+screenWidth, y);
        Line *line1 = new Line(p0, p1);
        Line *line2 = new Line(p1, p2);
        Line *line3 = new Line(p2, p3);
        Line *line4 = new Line(p3, p0);
        edges.push_back(line1);
        edges.push_back(line2);
        edges.push_back(line3);
        edges.push_back(line4);
    }

    /**
     * @brief Verifica colisões entre uma bola e as bordas da tela.
     * @param ball Ponteiro para a bola a ser verificada quanto a colisões.
     */
    void checkCollisions(Ball *ball) {
        for(int i=0; i<edges.size(); i++) {
            Line *line = edges[i];
            if(line->isCollided(*ball)) {
                line->calculateNormal();
                ball->changeDirection(line->getNormal(), line->isCollidedIntoACorner());
                return;
            }
        }
    }

    /**
     * @brief Centraliza a imagem fornecida dentro do contêiner especificado.
     * @param image Ponteiro para a imagem a ser centralizada.
     * @param x1 Limite esquerdo do contêiner.
     * @param y1 Limite superior do contêiner.
     * @param x2 Limite direito do contêiner.
     * @param y2 Limite inferior do contêiner.
     * @param topMargin Margem do limite superior.
     * @param leftMargin Margem do limite esquerdo.
     * @param rightMargin Margem do limite direito.
     * @param bottomMargin Margem do limite inferior.
     */
    void centralizeImage(Image *image, int x1, int y1, int x2, int y2, int topMargin, int leftMargin, int rightMargin, int bottomMargin) {
        int containerWidth = x2 - x1;
        int containerHeight = y2 - y1;
        int imageX = x1 + (containerWidth - image->getWidth())/2;
        int imageY = y1 + (containerHeight - image->getHeight())/2;
        image->setPosition(imageX+leftMargin-rightMargin, imageY-topMargin+bottomMargin);
    }

    /**
     * @brief Ação a ser executada quando o botão de iniciar é clicado.
     */
    static void startButtonAction() {
        ScreenManager::getInstance()->setScreen(ScreenManager::GAME_SCREEN);
    }

    /**
     * @brief Adiciona botões à tela inicial.
     */
    void addButons() {
        buttonManager->addButton(width/2-100, height/2-70-40, width/2+100, height/2-70+40, "Iniciar jogo", Color::GREEN, Color::WHITE, false, startButtonAction);
    }

    /**
     * @brief Renderiza a tela inicial, incluindo o fundo, bolas, logotipo e botões.
     */
    void render() {
        CV::clear(backgroundColor.r, backgroundColor.g, backgroundColor.b);
        renderBalls();
        logo->render();
        buttonManager->render();
    }

    /**
     * @brief Renderiza as bolas, atualiza suas posições e verifica colisões.
     */
    void renderBalls() {
        for(int i=0; i<balls.size(); i++) {
            Ball *ball = balls[i];
            ball->render();
            ball->updatePosition();
            checkCollisions(ball);
        }
    }

    /**
     * @brief Atualiza o estado do mouse para interações com os botões.
     * @param mx Coordenada X do mouse.
     * @param my Coordenada Y do mouse.
     * @param state Estado do botão do mouse.
     */
    void onMouseUpdated(int mx, int my, int state) {
        buttonManager->onMouseUpdated(mx, my, state);
    }

};

#endif // HOMESCREEN_H_INCLUDED
