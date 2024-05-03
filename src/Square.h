#ifndef SQUARE_H_INCLUDED
#define SQUARE_H_INCLUDED

#include "Color.h"
#include <string>
#include "Vector2.h"

class Square {

public:
    Vector2 points[4];
    int value;
    Color backgroundColor, textColor;
    const char* text;

    Square(int x, int y, int size, Color _backgroundColor, Color _textColor, int _value) : backgroundColor(_backgroundColor), textColor(_textColor), value(_value) {
        points[0] = Vector2(x, y);
        points[1] = Vector2(x, y+size);
        points[2] = Vector2(x+size, y+size);
        points[3] = Vector2(x+size, y);
        generateText();
    }

    void render() {
        CV::color(backgroundColor.r, backgroundColor.g, backgroundColor.b);

        for(int i=0; i<4; i++) {
            int next = (i + 1) % 4;
            CV::line(points[i], points[next]);
        }

       /* CV::rectFill(x1, y1, x2, y2);
        CV::color(textColor.r, textColor.g, textColor.b);
        CV::text(x1+(x2-x1)/2, y1+(y2-y1)/2, text);*/
    }

    void setValue(int _value) {
        value = _value;
        generateText();
    }

    bool checkCollision(Vector2 positionVector) {
    // Verifica se o ponto definido pelo vetor posição está dentro do quadrado
        return pointInsideSquare(positionVector);
    }

    Vector2 calculateCollisionDirection(Vector2 positionVector) {
        // Calcula a normal da superfície de colisão como a normal do plano do quadrado
        Vector2 collisionNormal = calculateSurfaceNormal();

        // Calcula o vetor direção para a refração (reflexão do vetor posição)
        positionVector.normalize();
        float aux = 2 * positionVector.dot(collisionNormal);
        Vector2 collisionDirection = positionVector - collisionNormal * aux;


        return collisionDirection;
    }

    Vector2 calculateSurfaceNormal() {
        // Calcula a normal da superfície de colisão como o vetor perpendicular ao plano do quadrado
        Vector2 edge1 = points[1] - points[0];
        Vector2 edge2 = points[2] - points[0];
        edge1.perpendicular().normalize();
        return edge1;
    }

    bool pointInsideSquare(Vector2& point) {
        // Verifica se o ponto está à esquerda de cada linha formada pelos lados do quadrado
        for (int i = 0; i < 4; ++i) {
            Vector2 a = points[i];
            Vector2 b = points[(i + 1) % 4];
            Vector2 edge = b - a;
            Vector2 pointToA = point - a;
            if (edge.cross(pointToA) < 0) {
                return false; // O ponto está à esquerda da linha, logo está fora
            }
        }
        return true; // Se o ponto estiver à esquerda de todas as linhas, está dentro
    }

private:
    void generateText() {
        text = std::to_string(value).c_str();
    }
};


#endif // SQUARE_H_INCLUDED
