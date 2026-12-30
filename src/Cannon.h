/**
 * @file Cannon.h
 * @brief Declaração da classe Cannon que representa um canhão no jogo.
 *
 * A classe Cannon é responsável por gerenciar as propriedades e comportamentos de um canhão, incluindo sua posição,
 * direção, capacidade de bolas e lançamento das bolas.
 */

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

/**
 * @class Cannon
 * @brief Esta classe representa um canhão no jogo.
 */
class Cannon {

public:
    Vector2 position;
    Vector2 direction;
    int ballCapacity;
    float launchDelay = 100;

    /**
     * @brief Construtor da classe Cannon.
     * @param _position Posição inicial do canhão.
     * @param _direction Direção inicial do canhão.
     * @param _ballCapacity Capacidade inicial de bolas do canhão.
     */
    Cannon(Vector2 _position, Vector2 _direction, int _ballCapacity) : position(_position), direction(_direction), ballCapacity(_ballCapacity) {

    }

    /**
     * @brief Renderiza o canhão na tela.
     */
    void render(){
        CV::color(1,1,0);
        Vector2 endPos = position + direction * 50; // Calcula a posição final do canhão
        CV::line(position, endPos); // Desenha o cano do canhão
    }

    /**
     * @brief Atualiza a direção do canhão com base na posição do mouse.
     * @param mouseX Posição X do mouse.
     * @param mouseY Posição Y do mouse.
     */
    void updateDirection(int mouseX, int mouseY) {
        direction = position.direction(Vector2(mouseX, mouseY));
    }

    /**
     * @brief Retorna um vetor de bolas prontas para serem lançadas.
     * @param ballVelocity Velocidade das bolas.
     * @return Vetor de objetos Ball.
     */
    std::vector<Ball> getBalls(int ballVelocity) {
        std::vector<Ball> balls = {};
        for (int i = 0; i <= ballCapacity; i++) {
            Ball ball = *new Ball(position + direction, direction, 6, Color::YELLOW, ballVelocity);
            ball.setLaunchTimeDelay(i*launchDelay);
            balls.push_back(ball);
        }
        return balls;
    }

    /**
     * @brief Aumenta a capacidade de bolas do canhão.
     */
    void increaseCapacity() {
        ballCapacity++;
    }
};

#endif // CANNON_H_INCLUDED
