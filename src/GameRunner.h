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

    void loadLevels() {
        levelIndex = 0;
        levels.push_back(Level::getLevel1());
        levels.push_back(Level::getLevel2());
    }

    void loadLevelTurn(int turn) {
        if(turn > levels[levelIndex]->colliders.size()-1) return;
        vector<Collider*> levelCollider = levels[levelIndex]->colliders[turn];
        for(int i=0; i<levelCollider.size(); i++) {
            Collider *collider = levelCollider[i];
            collider->setPositionY(screenHeight-headerHeight-collider->getSize());
            colliders.push_back(collider);
        }
    }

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

    void nextLevel() {
        if(levelIndex+1==levels.size()) {
            ScreenManager::getInstance()->setScreen(ScreenManager::HOME_SCREEN);
            return;
        }
        turnIndex = 0;
        levelIndex++;
        loadLevelTurn(turnIndex);
    }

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

    void renderHeader() {
        headerBackground.render();
        CV::rectFill(0, screenHeight-headerHeight, screenWidth, screenHeight);
        renderLevelText();
    }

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
        vector<Ball> newBalls = cannon->getBalls(levels[levelIndex]->ballVelocity);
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

    bool isLevelFinished() {
        return colliders.size() == 0;
    }

};

#endif // GAMERUNNER_H_INCLUDED
