#ifndef GAMERUNNER_H_INCLUDED
#define GAMERUNNER_H_INCLUDED

#include "Cannon.h"
#include "Ball.h"
#include "Collider.h"
#include "Vector2.h"
#include "Square.h"
#include <vector>

using namespace std;

class GameRunner {

Cannon *cannon;
vector<Collider*> colliders;
vector<Ball> balls;

float ballVelocity;

public:
    GameRunner(int screenWidth, int screenHeight) {
        ballVelocity = 0.1;
        balls = {};
        cannon = new Cannon(Vector2(screenWidth/2, 0), Vector2(0,0), 3);
        Square *square2 = new Square(250, 250, 50, Color::GREEN, Color::WHITE, 10);
        int x = 10, y = 10, size = 490;
        Vector2 p0 = *new Vector2(x, y);
        Vector2 p1 = *new Vector2(x, y+size);
        Vector2 p2 = *new Vector2(x+size, y+size);
        Vector2 p3 = *new Vector2(x+size, y);
        Line *line1 = new Line(p0, p1);
        Line *line2 = new Line(p1, p2);
        Line *line3 = new Line(p2, p3);

        Square *square3 = new Square(50, 90, 30, Color::GREEN, Color::WHITE, 10);

        colliders.push_back(line1);
        colliders.push_back(line2);
        colliders.push_back(line3);
        colliders.push_back(square2);
        colliders.push_back(square3);
    }

    void render() {
        CV::clear(0.0f, 0.0f, 0.2f); //TODO: Trocar a cor
        cannon->render();
        renderCollidables();
        renderBalls();
        update();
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
        vector<Ball> newBalls = cannon->getBalls();
        for(int i=0; i<newBalls.size(); i++) {
            balls.push_back(newBalls[i]);
        }
    }

    void update() {
        for (int i=0; i<balls.size(); i++) {
            balls[i].position.x += balls[i].direction.x * ballVelocity; // Atualiza a posição horizontal do projétil
            balls[i].position.y += balls[i].direction.y * ballVelocity; // Atualiza a posição vertical do projétil
            checkCollision(i);
        }
    }

    void checkCollision(int ballIndex) {
        Ball *ball = &balls[ballIndex];

        if(!isBallAlive(ball)) {
            removeBall(ballIndex);
            return;
        }

        for(int i=0; i<colliders.size(); i++) {
            Collider *collider = colliders[i];
            if(collider->isCollided(*ball)) {
                collider->calculateNormal();
                changeBallDirection(collider->getNormal(), ball);
                if(!isColliderAlive(collider)) {
                    removeCollider(i);
                }
                return;
            }
        }
    }

    bool isBallAlive(Ball *ball) {
        return ball->position.y > 0;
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

    void changeBallDirection(Vector2 normalCollision, Ball *ball) {
        float dotProduct = ball->direction.dot(normalCollision);
        Vector2 reflection = ball->direction - (normalCollision * (2 * dotProduct));
        ball->direction = reflection;
        ball->direction.normalize();
    }

    void onMouseUpdated(int mx, int my, int state) {
        cannon->updateDirection(mx, my);

        if(state == 0) {
            fire();
        }

    }


};

#endif // GAMERUNNER_H_INCLUDED
