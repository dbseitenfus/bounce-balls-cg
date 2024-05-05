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

    std::vector<Ball> getBalls() {
        std::vector<Ball> balls = {};
        float spacing = 40.0f;
        for (int i = 0; i <= ballCapacity; i++) {
            Vector2 displacement = direction * (spacing * i); // Calcula o deslocamento com base no índice da bolinha e na direção
            balls.push_back(*new Ball(position + displacement, direction, 6, Color::YELLOW));
        }
        return balls;
    }

    void increaseCapacity() {
        ballCapacity += 1;
    }


};


#endif // CANNON_H_INCLUDED
