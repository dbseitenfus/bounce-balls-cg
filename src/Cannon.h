#ifndef CANNON_H_INCLUDED
#define CANNON_H_INCLUDED

#include "Color.h"
#include "Vector2.h"
#include "Square.h"
#include "CollisionDetector.h"
#include "Line.h"
#include "Collider.h"
#include <vector>
#include <iostream>

class Cannon {

public:
    Vector2 position;
    Vector2 direction;
    int ballCapacity;
    int launchDelay = 200;

    Cannon(Vector2 _position, Vector2 _direction, int _ballCapacity) : position(_position), direction(_direction), ballCapacity(_ballCapacity) {

    }

    void render(){
        CV::color(1,1,0);
        Vector2 endPos = position + direction * 50; // Calcula a posição final do canhão
        CV::line(position, endPos); // Desenha o cano do canhão
    }

    void updateDirection(int mouseX, int mouseY) {
        direction = position.direction(Vector2(mouseX, mouseY));
    }

    std::vector<Ball> getBalls(int ballVelocity) {
        std::vector<Ball> balls = {};
        for (int i = 0; i <= ballCapacity; i++) {
            Ball ball = *new Ball(position + direction, direction, 6, Color::YELLOW, ballVelocity);
            ball.setLaunchFrameDelay(i*launchDelay);
            balls.push_back(ball);
        }
        return balls;
    }

    void increaseCapacity() {
        ballCapacity++;
    }


};


#endif // CANNON_H_INCLUDED
