#ifndef CANNON_H_INCLUDED
#define CANNON_H_INCLUDED

#include "Color.h"
#include "Vector2.h"
#include "Square.h"
#include "CollisionDetector.h"
#include "Line.h"
#include "Collidable.h"
#include <vector>
#include <iostream>

class Cannon {

public:
    Vector2 position;
    Vector2 direction;
    std::vector<Ball> balls;
    Square *square;
    Square *square2;
    std::vector<Collidable*> collidables;

    float ballVelocity;

    Cannon(Vector2 _position, Vector2 _direction, Square *_square) : position(_position), direction(_direction), square(_square) {
        ballVelocity = 0.1;
        square2 = new Square(250, 250, 50, Color::GREEN, Color::WHITE, 5);
        /*int x = 10, y = 10, size = 490;
        Vector2 p0 = *new Vector2(x, y);
        Vector2 p1 = *new Vector2(x, y+size);
        Vector2 p2 = *new Vector2(x+size, y+size);
        Vector2 p3 = *new Vector2(x+size, y);
        Line *line1 = new Line(p0, p1);
        Line *line2 = new Line(p1, p2);
        Line *line3 = new Line(p2, p3);
        Line *line4 = new Line(p3, p0);

        collidables.push_back(line1);
        collidables.push_back(line2);
        collidables.push_back(line3);
        collidables.push_back(line4);*/



        int largura = 500, altura = 500, margin = 40;

        Vector2 bordas[4];

        bordas[0] = Vector2(margin,margin);
        bordas[1] = Vector2(largura-margin,margin);
        bordas[2] = Vector2(largura-margin,altura-margin);
        bordas[3] = Vector2(margin,altura-margin);

        collidables.push_back(new Line(bordas[0], bordas[1]));
        collidables.push_back(new Line(bordas[1], bordas[2]));
        collidables.push_back(new Line(bordas[2], bordas[3]));
        collidables.push_back(new Line(bordas[3], bordas[0]));
        //collidables.push_back(square);

        collidables.push_back(square2);



    }

    void render(){
        //CV::circleFill(position, 20, 20); // Desenha o corpo do canhão
        //lineColor.render();
        //square2->render();
        renderCollidables();
        CV::color(1,1,0);
        Vector2 endPos = position + direction * 50; // Calcula a posição final do canhão
        CV::line(position, endPos); // Desenha o cano do canhão

        renderBalls();
        update();
    }

    void renderCollidables() {
        for(int i=0; i<collidables.size(); i++) {
            collidables[i]->render();
        }
    }

    void renderBalls() {
        for (int i=0; i<balls.size(); i++) {
            balls[i].render();
        }
    }

    void updateDirection(int mouseX, int mouseY) {
        direction = position.direction(Vector2(mouseX, mouseY));
    }

    void addBall(Vector2 pos, Vector2 direction) {
        balls.push_back(Ball(pos, direction, 10, Color::YELLOW));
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
        Ball *ball = &balls[ballIndex];

        for(int i=0; i<collidables.size(); i++) {
            Collidable *collidable = collidables[i];
            if(collidable->isCollided(*ball)) {
                collidable->calculateNormal();
                generateNewDirection(collidable->getNormal(), ball);
                return;
            }
        }
    }

    void generateNewDirection(Vector2 normalColisao, Ball *ball) {
        normalColisao.normalize();
        float aux = direction.dot(normalColisao);
        Vector2 v = normalColisao * aux;
        v = v * 2;
        ball->direction = ball->direction - v;
        ball->direction.normalize();
    }

};


#endif // CANNON_H_INCLUDED
