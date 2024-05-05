#ifndef LINE_H_INCLUDED
#define LINE_H_INCLUDED

#include <vector>
#include "Collidable.h"

class Line : public Collidable {

public:
    Vector2 startPoint, finalPoint;
    std::vector<Vector2> points;
    Vector2 normal;

    Line(Vector2 _startPoint, Vector2 _finalPoint) : startPoint(_startPoint), finalPoint(_finalPoint) {
        generatePoints();
        calculateNormal();
    }

    void generatePoints() {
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
        //CV::line(startPoint, finalPoint);

        if (points.size() >= 2) {
            CV::color(1, 0, 0);
            for (int i = 0; i < points.size() - 1; ++i) {
                //CV::circleFill(pontos[i].x, pontos[i].y, 5, 10);
                CV::line(points[i].x, points[i].y, points[i + 1].x, points[i + 1].y);

            }

                Vector2 meio = (points[0] + points[points.size()-1]) * 0.5f;
                Vector2 normalDirection = meio + getNormal() * -20.0f;
                CV::color(0, 1.0, 0);
                CV::line(meio.x, meio.y, normalDirection.x, normalDirection.y);

        }
    }

    bool isCollided(Ball ball) override {
         for(int i=0; i<points.size(); i++) {
            if(checkIntersection(ball.position, ball.radius, points[i])) {
                return true;
            }
        }
        return false;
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

    void decreaseValue() override {

    }

    int getValue() override {
        return 1;
    }

private:
    bool checkIntersection(Vector2 circlePoint, float radius, Vector2 point) {
        float dist = point.distance(circlePoint);
        return dist <= radius;
    }

};

#endif // LINE_H_INCLUDED
