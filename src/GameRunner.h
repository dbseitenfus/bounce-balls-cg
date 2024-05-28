/**
 * @file GameRunner.h
 * @brief Declaração da classe GameRunner, responsável pela lógica principal do jogo.
 *
 * A classe GameRunner gerencia o fluxo do jogo, incluindo renderização, atualização de objetos,
 * controle de níveis e detecção de colisões.
 */


#ifndef GAMERUNNER_H_INCLUDED
#define GAMERUNNER_H_INCLUDED

#include "Cannon.h"
#include "Ball.h"
#include "Collider.h"
#include "Vector2.h"
#include "Square.h"
#include "Level.h"
#include "ScreenManager.h"
#include "ExplosionAnimation.h"
#include <vector>
#include <iostream>

using namespace std;


/**
 * @class GameRunner
 * @brief Classe que gerencia a execução principal do jogo, incluindo a lógica de turnos, níveis e colisões.
 */
class GameRunner {

vector<Collider*> colliders;
vector<Collider*> edges;
vector<Ball> balls;
vector<Level*> levels;
Cannon *cannon;
int screenWidth, screenHeight, headerHeight;
int turnIndex;
int levelIndex;
bool turnStarted;
ExplosionAnimation *explosionAnimation;

Color backgroundColor = Color::getBackgroundColor();
Color headerBackground = Color::HEADER_BACKGROUND;

public:
    /**
     * @brief Construtor da classe GameRunner.
     * @param _screenWidth Largura da tela.
     * @param _screenHeight Altura da tela.
     */
    GameRunner(int _screenWidth, int _screenHeight) : screenWidth(_screenWidth), screenHeight(_screenHeight) {
        balls = {};
        turnIndex = 0;
        headerHeight = 100;
        explosionAnimation = new ExplosionAnimation();
        turnStarted = false;
        cannon = new Cannon(Vector2(screenWidth/2, 0), Vector2(0,0), 0);
        createEdges();
        loadLevels();
        loadLevelTurn(turnIndex);
    }

    /**
     * @brief Carrega os níveis do jogo.
     */
    void loadLevels() {
        levelIndex = 0;
        levels.push_back(Level::getLevel1());
        levels.push_back(Level::getLevel2());
        levels.push_back(Level::getLevel3());
    }

    /**
     * @brief Carrega os colidíveis para o turno atual do nível.
     * @param turn Índice do turno.
     */
    void loadLevelTurn(int turn) {
        if(turn > levels[levelIndex]->colliders.size()-1) return;
        vector<Collider*> levelCollider = levels[levelIndex]->colliders[turn];
        for(int i=0; i<levelCollider.size(); i++) {
            Collider *collider = levelCollider[i];
            collider->setPositionY(screenHeight-headerHeight-collider->getSize());
            colliders.push_back(collider);
        }
    }

    /**
     * @brief Avança para o próximo turno.
     */
    void nextTurn() {
        if(isLevelFinished()) {
            nextLevel();
            return;
        }

        turnIndex += 1;
        for(int i=0; i<colliders.size(); i++) {
            Vector2 position = colliders[i]->getPosition();
            position.y -= colliders[i]->getSize();
            colliders[i]->setPosition(position);
        }
        loadLevelTurn(turnIndex);
    }

    /**
     * @brief Avança para o próximo nível.
     */
    void nextLevel() {
        if(levelIndex+1==levels.size()) {
            ScreenManager::getInstance()->setScreen(ScreenManager::HOME_SCREEN);
            return;
        }
        turnIndex = 0;
        levelIndex++;
        loadLevelTurn(turnIndex);
    }

    /**
     * @brief Cria as bordas da tela.
     */
    void createEdges() {
        int x = 0, y = 0;
        Vector2 p0 = *new Vector2(x, y);
        Vector2 p1 = *new Vector2(x, y+screenHeight-headerHeight);
        Vector2 p2 = *new Vector2(x+screenWidth, y+screenHeight-headerHeight);
        Vector2 p3 = *new Vector2(x+screenWidth, y);
        Line *line1 = new Line(p0, p1);
        Line *line2 = new Line(p1, p2);
        Line *line3 = new Line(p2, p3);
        edges.push_back(line1);
        edges.push_back(line2);
        edges.push_back(line3);
    }

    /**
     * @brief Renderiza o jogo.
     */
    void render() {

        renderHeader();

        if(isGameOver()) {
            clearRenderables();
            ScreenManager::getInstance()->setScreen(ScreenManager::GAME_OVER_SCREEN);
            return;
        }

        CV::clear(backgroundColor.r, backgroundColor.g, backgroundColor.b);
        cannon->render();
        renderCollidables();
        renderBalls();
        updateBalls();

        if(isTurnFinished()) {
            turnStarted = false;
            nextTurn();
        }

        explosionAnimation->render();
    }

    /**
     * @brief Renderiza o cabeçalho.
     */
    void renderHeader() {
        headerBackground.render();
        CV::rectFill(0, screenHeight-headerHeight, screenWidth, screenHeight);
        renderLevelText();
    }

    /**
     * @brief Renderiza o texto do nível e outras informações no cabeçalho.
     */
    //TODO: Otimizar
    void renderLevelText() {
        CV::color(1,1,1);
        string levelText = "Level: " + to_string(levelIndex + 1) + " / " + to_string(levels.size());
        CV::text(30, screenHeight - headerHeight / 2, levelText.c_str());

        string fpsText = "FPS: " + to_string((int) Frames::fps);
        CV::text(30, screenHeight - headerHeight / 2 - 30, fpsText.c_str());

        int numberOfBalls = balls.size() == 0 ? cannon->ballCapacity+1 : balls.size();
        string numberOfBallsText = "Qt. bolinhas: " + to_string(numberOfBalls);
        CV::text(screenWidth - 200, screenHeight - headerHeight / 2 - 30, numberOfBallsText.c_str());
    }

    /**
     * @brief Limpa os objetos renderizáveis.
     */
    void clearRenderables() {
        colliders.clear();
        balls.clear();
    }

    /**
     * @brief Renderiza os objetos colidíveis.
     */
    void renderCollidables() {
        for(int i=0; i<colliders.size(); i++) {
            colliders[i]->render();
        }
    }

    /**
     * @brief Renderiza as bolas.
     */
    void renderBalls() {
        for (int i=0; i<balls.size(); i++) {
            balls[i].render();
        }
    }

    /**
     * @brief Dispara as bolas do canhão.
     */
    void fire() {
        turnStarted = true;
        vector<Ball> newBalls = cannon->getBalls(levels[levelIndex]->ballVelocity);
        for(int i=0; i<newBalls.size(); i++) {
            balls.push_back(newBalls[i]);
        }

        cannon->increaseCapacity();
    }

    /**
     * @brief Verifica se está pronto para disparar.
     * @return Retorna true se está pronto para disparar, false caso contrário.
     */
    bool isReadyToFire() {
        return balls.size() == 0;
    }

    /**
     * @brief Atualiza a posição das bolas.
     */
    void updateBalls() {
        for (int i=0; i<balls.size(); i++) {
            Ball *ball = &balls[i];

            if(!isBallAlive(ball)) {
                removeBall(i);
                return;
            }

            ball->updatePosition();
            checkCollisions(ball);
        }
    }

    /**
     * @brief Verifica as colisões das bolas com os colidíveis e bordas.
     * @param ball Ponteiro para a bola a ser verificada.
     */
    void checkCollisions(Ball *ball) {
        for(int i=0; i<colliders.size(); i++) {
            Collider *collider = colliders[i];
            if(collider->isCollided(*ball)) {
                collider->calculateNormal();
                ball->changeDirection(collider->getNormal(), collider->isCollidedIntoACorner());
                if(!isColliderAlive(collider)) {
                    removeCollider(i);
                }
                return;
            }
        }

        for(int i=0; i<edges.size(); i++) {
            Collider *collider = edges[i];
            if(collider->isCollided(*ball)) {
                collider->calculateNormal();
                ball->changeDirection(collider->getNormal(), collider->isCollidedIntoACorner());
                return;
            }
        }
    }

    /**
     * @brief Verifica se o jogo acabou.
     * @return
     * @return Retorna true se o jogo acabou, false caso contrário.
     */
    bool isGameOver() {
        for(int i=0; i<colliders.size(); i++) {
            Collider *collider = colliders[i];
            Vector2 position = collider->getPosition();
            return position.y - collider->getSize()/2 <= 0;
        }
    }

    /**
     * @brief Verifica se o turno atual terminou.
     * @return Retorna true se o turno terminou, false caso contrário.
     */
    bool isTurnFinished() {
        return turnStarted && isReadyToFire();
    }

    /**
     * @brief Verifica se a bola está viva (dentro dos limites da tela).
     * @param ball Ponteiro para a bola a ser verificada.
     * @return Retorna true se a bola está viva, false caso contrário.
     */
    bool isBallAlive(Ball *ball) {
        return ball->position.y > 0 && ball->position.x > 0 && ball->position.x < screenWidth && ball->position.y < screenHeight;
    }

    /**
     * @brief Remove uma bola da lista de bolas.
     * @param index Índice da bola a ser removida.
     */
    void removeBall(int index) {
        balls.erase(balls.begin() + index);
    }

    /**
     * @brief Verifica se o colidível ainda está "vivo" (valor maior que 0).
     * @param collider Ponteiro para o colidível a ser verificado.
     * @return Retorna true se o colidível está vivo, false caso contrário.
     */
    bool isColliderAlive(Collider *collider) {
        return collider->getValue() > 0;
    }

    /**
     * @brief Remove um colidível da lista de colidíveis.
     * @param index Índice do colidível a ser removido.
     */
    void removeCollider(int index) {
        startExplosionAnimation(colliders[index]->getPosition());
        colliders.erase(colliders.begin() + index);
    }

    /**
     * @brief Inicia a animação de explosão na posição especificada.
     * @param position Posição da explosão.
     */
    void startExplosionAnimation(Vector2 position) {
        explosionAnimation->setPosition(position);
        explosionAnimation->startAnimation();
    }

    /**
     * @brief Atualiza a direção do canhão com base na posição do mouse.
     * @param mx Posição x do mouse.
     * @param my Posição y do mouse.
     * @param state Estado do botão do mouse (0 para pressionado, 1 para liberado).
     */
    void onMouseUpdated(int mx, int my, int state) {
        cannon->updateDirection(mx, my);

        if(state == 0) {
            if(isReadyToFire()) fire();
        }
    }

    /**
     * @brief Verifica se o nível atual foi concluído.
     * @return Retorna true se o nível foi concluído, false caso contrário.
     */
    bool isLevelFinished() {
        return colliders.size() == 0;
    }

};

#endif // GAMERUNNER_H_INCLUDED
