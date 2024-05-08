#ifndef GAMERUNNER_H_INCLUDED
#define GAMERUNNER_H_INCLUDED

#include "Cannon.h"
#include "Ball.h"
#include "Collider.h"
#include "Vector2.h"
#include "Square.h"
#include "Phase.h"
#include "ScreenManager.h"
#include <vector>
#include <iostream>

using namespace std;

class GameRunner {

Cannon *cannon;
vector<Collider*> colliders;
vector<Collider*> edges;
vector<Ball> balls;
Phase *phase;
int screenWidth, screenHeight;
int turnIndex;
bool turnStarted;

Color backgroundColor = Color::getBackgroundColor();

public:
    GameRunner(int _screenWidth, int _screenHeight) : screenWidth(_screenWidth), screenHeight(_screenHeight) {
        balls = {};
        turnIndex = 0;
        turnStarted = false;
        cannon = new Cannon(Vector2(screenWidth/2, 0), Vector2(0,0), 3);
        createEdges();

        phase = new Phase(screenWidth);
        loadPhaseTurn(turnIndex);
    }

    void loadPhaseTurn(int turn) {
        if(turn > phase->colliders.size()-1) return;
        vector<Collider*> phaseCollider = phase->colliders[turn];
        for(int i=0; i<phaseCollider.size(); i++) {
            Collider *collider = phaseCollider[i];
            collider->setPositionY(screenHeight-collider->getSize());
            colliders.push_back(collider);
        }
    }

    void nextTurn() {
        turnIndex += 1;
        for(int i=0; i<colliders.size(); i++) {
            Vector2 position = colliders[i]->getPosition();
            position.y -= colliders[i]->getSize();
            colliders[i]->setPosition(position);
        }
        loadPhaseTurn(turnIndex);
    }

    void createEdges() {
        int x = 0, y = 0;
        Vector2 p0 = *new Vector2(x, y);
        Vector2 p1 = *new Vector2(x, y+screenHeight);
        Vector2 p2 = *new Vector2(x+screenWidth, y+screenHeight);
        Vector2 p3 = *new Vector2(x+screenWidth, y);
        Line *line1 = new Line(p0, p1);
        Line *line2 = new Line(p1, p2);
        Line *line3 = new Line(p2, p3);
        edges.push_back(line1);
        edges.push_back(line2);
        edges.push_back(line3);
    }

    void render() {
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
    }

    void clearRenderables() {
        colliders.clear();
        balls.clear();
    }

    void renderCollidables() {
        for(int i=0; i<colliders.size(); i++) {
            colliders[i]->render();
        }
    }

    void renderBalls() {
        for (int i=0; i<balls.size(); i++) {
            balls[i].render();
        }
    }

    void fire() {
        turnStarted = true;
        vector<Ball> newBalls = cannon->getBalls(phase->ballVelocity);
        for(int i=0; i<newBalls.size(); i++) {
            balls.push_back(newBalls[i]);
        }

        cannon->increaseCapacity();
    }

    bool isReadyToFire() {
        return balls.size() == 0;
    }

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

    void checkCollisions(Ball *ball) {
        for(int i=0; i<colliders.size(); i++) {
            Collider *collider = colliders[i];
            if(collider->isCollided(*ball)) {
                collider->calculateNormal();
                changeBallDirection(collider->getNormal(), ball, collider->isCollidedIntoACorner());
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
                changeBallDirection(collider->getNormal(), ball, collider->isCollidedIntoACorner());
                return;
            }
        }
    }

    bool isGameOver() {
        for(int i=0; i<colliders.size(); i++) {
            Collider *collider = colliders[i];
            Vector2 position = collider->getPosition();
            return position.y - collider->getSize()/2 <= 0;
        }
    }

    bool isTurnFinished() {
        return turnStarted && isReadyToFire();
    }

    bool isBallAlive(Ball *ball) {
        return ball->position.y > 0 && ball->position.x > 0 && ball->position.x < screenWidth && ball->position.y < screenHeight;
    }

    void removeBall(int index) {
        balls.erase(balls.begin() + index);
    }

    bool isColliderAlive(Collider *collider) {
        return collider->getValue() > 0;
    }

    void removeCollider(int index) {
        colliders.erase(colliders.begin() + index);
    }

    void changeBallDirection(Vector2 normalCollision, Ball *ball, bool collidedIntoACorner) {
        if(collidedIntoACorner) {
            // Calcula o ângulo entre a direção atual da bola e a normal da linha de colisão
            float angle = atan2(ball->direction.y, ball->direction.x) - atan2(normalCollision.y, normalCollision.x);

            // Reflete a direção da bola em relação à normal da linha de colisão
            angle = -angle; // Inverte o ângulo
            Vector2 reflectedDirection(cos(angle), sin(angle)); // Calcula a nova direção

            ball->direction = reflectedDirection; // Atualiza a direção da bola
        } else {
            float dotProduct = ball->direction.dot(normalCollision);
            Vector2 reflection = ball->direction - (normalCollision * (2 * dotProduct));
            ball->direction = reflection;
            ball->direction.normalize();
        }

    }

    void onMouseUpdated(int mx, int my, int state) {
        cannon->updateDirection(mx, my);

        if(state == 0) {
            if(isReadyToFire()) fire();
        }
    }

};

#endif // GAMERUNNER_H_INCLUDED
