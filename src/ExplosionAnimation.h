#ifndef EXPLOSIONANIMATION_H_INCLUDED
#define EXPLOSIONANIMATION_H_INCLUDED

#include <vector>
#include "Ball.h"
#include "Vector2.h"

class ExplosionAnimation {

private:
    int durationCounter;

    void initialize() {
        isAnimating = false;
        numberParticles = 60;
        duration = 1000;
        durationCounter = 0;
    }

public:
    vector<Ball> particles;
    Vector2 position;
    int duration; //in frames
    int numberParticles;
    bool isAnimating;

    ExplosionAnimation() {
        initialize();
    }

    ExplosionAnimation(Vector2 _position) : position(_position) {
        initialize();
        setPosition(_position);
    }


    void render() {
        if(!isAnimating) return;

        for(int i=0; i<numberParticles; i++) {
            particles[i].render();
        }

        update();
    }

    void update() {
        if(duration == durationCounter){
            isAnimating = 0;
            durationCounter = 0;
            return;
        }

        for(int i=0; i<numberParticles; i++) {
            particles[i].updatePosition();
            if(durationCounter == 333 || durationCounter == 666 || durationCounter == 900) {
                particles[i].radius--;
            }
        }

        durationCounter++;
    }

    void setPosition(Vector2 _position) {
        position = _position;
        particles.clear();
        for(int i=0; i<numberParticles; i++) {
            Vector2 direction;
            direction.x = (rand() % 200)-100;
            direction.y = (rand() % 200)-100;
            direction.normalize();
            Ball ball = *new Ball(position, direction, 3, Color::MAGIC_MINT, 200);
            ball.setLaunchFrameDelay(i*2);
            particles.push_back(ball);
        }
    }

    void startAnimation() {
        isAnimating = true;
    }


};

#endif // EXPLOSIONANIMATION_H_INCLUDED
