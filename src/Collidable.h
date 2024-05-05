#ifndef COLLIDABLE_H_INCLUDED
#define COLLIDABLE_H_INCLUDED

#include "Ball.h"
#include "Vector2.h"

class Collidable {
public:
    virtual bool isCollided(Ball ball){
        return false;
    }

    virtual void calculateNormal() {

    }

    virtual Vector2 getNormal() {

    }

    virtual void render() {

    }

    //Utilizado para Squares
    virtual void decreaseValue() {

    }

    virtual int getValue() {

    }
};

#endif // COLLIDABLE_H_INCLUDED
