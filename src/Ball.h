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
    }

    float getNormalizedVelocity(int velocity) {
        return (1.0/Frames::fps)*velocity;
    }

};

#endif // BALL_H_INCLUDED
