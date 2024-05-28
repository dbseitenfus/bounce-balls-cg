#ifndef BALL_H_INCLUDED
#define BALL_H_INCLUDED

#include "Frames.h"
#include <iostream>

class Ball {

public:
    int radius;
    Color backgroundColor;
    Vector2 position;
    Vector2 direction;

    int launchFrameDelay = 0;
    int launchFrameDelayCount = 0;

    float velocity;

    bool canCollide = true;

    Ball(Vector2 _position, Vector2 _direction, int _radius, Color _backgroundColor, float _velocity) : position(_position), direction(_direction), radius(_radius), backgroundColor(_backgroundColor), velocity(_velocity) {
        direction.normalize();
    }

    Ball(Vector2 _position, Vector2 _direction, int _radius, Color _backgroundColor) : position(_position), direction(_direction), radius(_radius), backgroundColor(_backgroundColor) {
        velocity = 300;
        direction.normalize();
    }

    void render() {
        backgroundColor.render();
        CV::circleFill(position, radius, 30);
        CV::color(0,1,0);
        //CV::line(position, position+(direction*15));
    }

    void setLaunchFrameDelay(int _launchFrameDelay) {
        launchFrameDelay = _launchFrameDelay;
    }


    void updatePosition() {
        float normalizedVelocity = getNormalizedVelocity(velocity);
        if(launchFrameDelayCount == launchFrameDelay) {
            position.x += direction.x * normalizedVelocity;
            position.y += direction.y * normalizedVelocity;
        } else {
            launchFrameDelayCount++;
        }

        canCollide = true;
    }

    float getNormalizedVelocity(int velocity) {
        return (1.0/Frames::fps)*velocity;
    }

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
