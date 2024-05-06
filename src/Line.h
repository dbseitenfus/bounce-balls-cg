#ifndef LINE_H_INCLUDED
#define LINE_H_INCLUDED

#include <vector>
#include "Collider.h"

class Line : public Collider {

public:
    Vector2 startPoint, finalPoint;
    std::vector<Vector2> points;
    Vector2 normal;

    int lastCollisionPointIndex;

    Line(Vector2 _startPoint, Vector2 _finalPoint) : startPoint(_startPoint), finalPoint(_finalPoint) {
        generatePoints();
        calculateNormal();
    }

    void generatePoints() {
        points.clear();
        points.push_back(startPoint);

        Vector2 direction = finalPoint - startPoint;
        float lenght = direction.magnitude();

        float incrementer = 5.0f;
        direction.normalize();

        for (float d = incrementer; d < lenght; d += incrementer) {
            Vector2 newPoint = startPoint + direction * d;
            points.push_back(newPoint);
        }

        points.push_back(finalPoint);
    }

    void render() {
        CV::line(startPoint, finalPoint);
        //renderPoints();
    }

    void renderPoints() {
        CV::color(1,1,1);
        for(int i=0; i<points.size(); i++) {
            CV::point(points[i].x, points[i].y);
        }
    }

    bool isCollided(Ball ball) override {
         for(int i=0; i<points.size(); i++) {
            if(checkIntersection(ball.position, ball.radius, points[i])) {
                lastCollisionPointIndex = i;
                return true;
            }
        }
        return false;
    }

    bool isCollidedIntoACorner() override {
        return isPointACorner(points[lastCollisionPointIndex]);
    }

    bool isPointACorner(Vector2 point) {
        return point == startPoint || point == finalPoint;
    }

    void calculateNormal() override {
        if(points.size() > 1) {
            Vector2 direcao = points[1] - points[0];
            normal.set(-direcao.y, direcao.x);
            normal.normalize();
        }
    }

    Vector2 getNormal() override {
        return normal;
    }

    /**
    TODO: UNUSED, TO REMOVE */

    void decreaseValue() override {

    }

    int getValue() override {
        return 1;
    }

    void setPosition(Vector2 _position) override {

    }

    void setPositionY(float _y) override {

    }

    Vector2 getPosition() override {
        return startPoint;
    }

    int getSize() override {
        return 0;
    }

private:
    bool checkIntersection(Vector2 circlePoint, float radius, Vector2 point) {
        float dist = point.distance(circlePoint);
        return dist <= radius;
    }

};

#endif // LINE_H_INCLUDED
