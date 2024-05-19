#ifndef COLLISIONDETECTOR_H_INCLUDED
#define COLLISIONDETECTOR_H_INCLUDED

#include "Vector2.h"
#include "Ball.h"
#include "Line.h"


class CollisionDetector {
public:
    static bool isCollided(Ball ball, Vector2 p1, Vector2 p2) {
        return checkIntersection(ball.position, ball.radius, p1) || checkIntersection(ball.position, ball.radius, p2);
    }

    static bool isCollided(Ball ball, Line line) {
        for(int i=0; i<sizeof(line.points); i++) {
            if(checkIntersection(ball.position, ball.radius, line.points[i])) {
                return true;
            }
        }
        return false;
    }

private:
     static bool checkIntersection(Vector2 circlePoint, float radius, Vector2 point) {
        float dist = point.distance(circlePoint);
        return dist <= radius;
    }


};

#endif // COLLISIONDETECTOR_H_INCLUDED
