/**
 * @file Ball.h
 * @brief Declaração da classe Ball que representa uma bola no jogo.
 *
 * A classe Ball é responsável por gerenciar as propriedades e comportamentos de uma bola, incluindo sua posição,
 * direção, velocidade, renderização e detecção de colisões.
 */

#ifndef BALL_H_INCLUDED
#define BALL_H_INCLUDED

#include "Frames.h"
#include <iostream>
#include <chrono>


/**
 * @class Ball
 * @brief Esta classe representa uma bola no jogo.
 */
class Ball {

public:
    int radius;
    Color backgroundColor;
    Vector2 position;
    Vector2 direction;

    std::chrono::steady_clock::time_point startTime = std::chrono::steady_clock::now();
    float launchTimeDelay = 0;

    float velocity;
    bool canCollide = true;

    /**
     * @brief Construtor da classe Ball com todos os parâmetros.
     * @param _position Posição inicial da bola.
     * @param _direction Direção inicial da bola.
     * @param _radius Raio da bola.
     * @param _backgroundColor Cor de fundo da bola.
     * @param _velocity Velocidade da bola.
     */
    Ball(Vector2 _position, Vector2 _direction, int _radius, Color _backgroundColor, float _velocity) : position(_position), direction(_direction), radius(_radius), backgroundColor(_backgroundColor), velocity(_velocity) {
        direction.normalize();
    }

    /**
     * @brief Construtor da classe Ball com parâmetros padrão para velocidade.
     * @param _position Posição inicial da bola.
     * @param _direction Direção inicial da bola.
     * @param _radius Raio da bola.
     * @param _backgroundColor Cor de fundo da bola.
     */
    Ball(Vector2 _position, Vector2 _direction, int _radius, Color _backgroundColor) : position(_position), direction(_direction), radius(_radius), backgroundColor(_backgroundColor) {
        velocity = 300;
        direction.normalize();
    }

    /**
     * @brief Renderiza a bola na tela.
     */
    void render() {
        backgroundColor.render();
        CV::circleFill(position, radius, 30);
        CV::color(0,1,0);
        //CV::line(position, position+(direction*15));
    }

    /**
     * @brief Define o atraso em frames para o lançamento da bola.
     * @param _launchFrameDelay Atraso em frames.
     */
    void setLaunchTimeDelay(float _launchTimeDelay) {
        launchTimeDelay = _launchTimeDelay;
    }

    /**
     * @brief Atualiza a posição da bola com base em sua direção e velocidade.
     */
    void updatePosition() {
        float normalizedVelocity = getNormalizedVelocity(velocity);

        auto elapsedTime = std::chrono::steady_clock::now() - startTime;

        if (elapsedTime >= std::chrono::milliseconds(static_cast<long long>(launchTimeDelay))) {
            position.x += direction.x * normalizedVelocity;
            position.y += direction.y * normalizedVelocity;
        }

        canCollide = true;
    }

    /**
     * @brief Calcula a velocidade normalizada da bola.
     * @param velocity Velocidade da bola.
     * @return Velocidade normalizada.
     */
    float getNormalizedVelocity(int velocity) {
        return (1.0/Frames::fps)*velocity;
    }

    /**
     * @brief Altera a direção da bola com base na colisão.
     * @param normalCollision Vetor normal da colisão.
     * @param collidedIntoACorner Indica se a colisão foi em um vértice.
     */
    void changeDirection(Vector2 normalCollision, bool collidedIntoACorner) {

        if(!canCollide) {
            //canCollide = !canCollide;
            return;
        }

        canCollide = false;

        if(collidedIntoACorner) {
            // Calcula o ângulo entre a direção atual da bola e a normal da linha de colisão
            float angle = atan2(direction.y, direction.x) - atan2(normalCollision.y, normalCollision.x);

            // Reflete a direção da bola em relação à normal da linha de colisão
            if(normalCollision.x > 0) angle = -angle; // Inverte o ângulo
            Vector2 reflectedDirection(cos(angle), sin(angle)); // Calcula a nova direção

            direction = reflectedDirection; // Atualiza a direção da bola
        } else {
            float dotProduct = direction.dot(normalCollision);
            Vector2 reflection = direction - (normalCollision * (2 * dotProduct));
            direction = reflection;
            direction.normalize();
        }

    }

};

#endif // BALL_H_INCLUDED
