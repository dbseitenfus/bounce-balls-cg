#ifndef CANNON_H_INCLUDED
#define CANNON_H_INCLUDED

#include "Color.h"
#include "Vector2.h"
#include "Square.h"
#include <vector>
#include <iostream>

class Cannon {

public:
    Vector2 position;
    Vector2 direction;
    std::vector<Ball> balls;
    Square *square;

    float ballVelocity;

    Cannon(Vector2 _position, Vector2 _direction, Square *_square) : position(_position), direction(_direction), square(_square) {
        ballVelocity = 0.01f;
    }

    void render(){
        //CV::circleFill(position, 20, 20); // Desenha o corpo do canhão
        //lineColor.render();
        CV::color(1,1,0);
        Vector2 endPos = position + direction * 50; // Calcula a posição final do canhão
        CV::line(position, endPos); // Desenha o cano do canhão

        renderBalls();
        update();

        //if(!balls.empty())
        //std::cout << "ball[0] = " << balls[0].position.x << ", " << balls[0].position.y << std::endl;
    }

    void renderBalls() {
        for (int i=0; i<balls.size(); i++) {
            CV::color(1.0f, 0.0f, 0.0f); // Define a cor dos projéteis (vermelho)
            CV::circleFill(balls[i].position, 15, 20); // Desenha os projéteis como círculos vermelhos
        }
    }

    void updateDirection(int mouseX, int mouseY) {
        direction = Vector2::direction(position, Vector2(mouseX, mouseY));
        //direction.normalize();
        //std::cout << "Direction: " << direction.x << ", " << direction.y << std::endl;
    }

    void addBall(Vector2 pos, Vector2 direction) {
        balls.push_back(Ball(pos, direction, 25, Color::YELLOW));
    }

    void fire() {
        std::cout << "FIRE!!!!";
        //Vector2 direction = Vector2::direction(position, Vector2(mouseX, mouseY));
        float spacing = 40.0f; // Espaçamento entre as bolinhas
        for (int i = 0; i < 5; ++i) {
            Vector2 displacement = direction * (spacing * i); // Calcula o deslocamento com base no índice da bolinha e na direção
            addBall(position + displacement, direction);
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
        if(square->checkCollision(balls[ballIndex].position)) {
            std::cout << "COLIDIU!!!!!" << std::endl;
        }
    }

};


#endif // CANNON_H_INCLUDED
