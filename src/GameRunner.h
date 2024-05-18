#ifndef GAMERUNNER_H_INCLUDED
#define GAMERUNNER_H_INCLUDED

#include "Cannon.h"
#include "Ball.h"
#include "Collider.h"
#include "Vector2.h"
#include "Square.h"
#include "Phase.h"
#include "ScreenManager.h"
#include "ExplosionAnimation.h"
#include <vector>
#include <iostream>

using namespace std;

class GameRunner {

Cannon *cannon;
vector<Collider*> colliders;
vector<Collider*> edges;
vector<Ball> balls;
vector<Phase*> phases;
int screenWidth, screenHeight;
int turnIndex;
int phaseIndex;
bool turnStarted;
Color backgroundColor = Color::getBackgroundColor();
ExplosionAnimation *explosionAnimation;

public:
    GameRunner(int _screenWidth, int _screenHeight) : screenWidth(_screenWidth), screenHeight(_screenHeight) {
        balls = {};
        turnIndex = 0;
        explosionAnimation = new ExplosionAnimation();
        turnStarted = false;
        cannon = new Cannon(Vector2(screenWidth/2, 0), Vector2(0,0), 1);
        createEdges();
        loadPhases();
        loadPhaseTurn(turnIndex);
    }

    void loadPhases() {
        phaseIndex = 0;
        phases.push_back(Phase::getPhase1());
        phases.push_back(Phase::getPhase2());
    }

    void loadPhaseTurn(int turn) {
        if(turn > phases[phaseIndex]->colliders.size()-1) return;
        vector<Collider*> phaseCollider = phases[phaseIndex]->colliders[turn];
        for(int i=0; i<phaseCollider.size(); i++) {
            Collider *collider = phaseCollider[i];
            collider->setPositionY(screenHeight-collider->getSize());
            colliders.push_back(collider);
        }
    }

    void nextTurn() {
        if(isPhaseFinished()) {
            nextPhase();
            return;
        }

        turnIndex += 1;
        for(int i=0; i<colliders.size(); i++) {
            Vector2 position = colliders[i]->getPosition();
            position.y -= colliders[i]->getSize();
            colliders[i]->setPosition(position);
        }
        loadPhaseTurn(turnIndex);
    }

    void nextPhase() {
        if(phaseIndex+1==phases.size()) {
            ScreenManager::getInstance()->setScreen(ScreenManager::HOME_SCREEN);
            return;
        }
        turnIndex = 0;
        phaseIndex++;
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

        explosionAnimation->render();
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
        vector<Ball> newBalls = cannon->getBalls(phases[phaseIndex]->ballVelocity);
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
        startExplosionAnimation(colliders[index]->getPosition());
        colliders.erase(colliders.begin() + index);
    }

    void startExplosionAnimation(Vector2 position) {
        explosionAnimation->setPosition(position);
        explosionAnimation->startAnimation();
    }

    void onMouseUpdated(int mx, int my, int state) {
        cannon->updateDirection(mx, my);

        if(state == 0) {
            if(isReadyToFire()) fire();
        }
    }

    bool isPhaseFinished() {
        return colliders.size() == 0;
    }

};

#endif // GAMERUNNER_H_INCLUDED
