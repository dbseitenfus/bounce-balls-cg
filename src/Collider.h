#ifndef COLLIDABLE_H_INCLUDED
#define COLLIDABLE_H_INCLUDED

#include "Ball.h"
#include "Vector2.h"

class Collider {
public:
    virtual bool isCollided(Ball ball){
        return false;
    }

    virtual bool isCollidedIntoACorner() {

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

    virtual void setPosition(Vector2 _position) {

    }

    virtual void setPositionY(float _y) {

    }

    virtual Vector2 getPosition() {

    }

    virtual int getSize() {

    }
};

#endif // COLLIDABLE_H_INCLUDED
