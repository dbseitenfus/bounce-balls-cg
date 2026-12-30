/**
 * @file Line.h
 * @brief Define a classe Line que representa uma linha colidível no jogo.
 */

#ifndef LINE_H_INCLUDED
#define LINE_H_INCLUDED

#include <vector>
#include "Collider.h"

/**
 * @class Line
 * @brief Representa uma linha colidível no jogo.
 */
class Line : public Collider {

public:
    Vector2 startPoint, finalPoint;
    std::vector<Vector2> points;
    Vector2 normal;

    int lastCollisionPointIndex;

    /**
     * @brief Construtor da classe Line.
     * @param _startPoint Ponto inicial da linha.
     * @param _finalPoint Ponto final da linha.
     */
    Line(Vector2 _startPoint, Vector2 _finalPoint) : startPoint(_startPoint), finalPoint(_finalPoint) {
        generatePoints();
        calculateNormal();
    }

    /**
     * @brief Gera pontos intermediários ao longo da linha para detecção de colisão.
     */
    void generatePoints() {
        points.clear();
        points.push_back(startPoint);

        Vector2 direction = finalPoint - startPoint;
        float lenght = direction.magnitude();

        float incrementer = 4.0f;
        direction.normalize();

        for (float d = incrementer; d < lenght; d += incrementer) {
            Vector2 newPoint = startPoint + direction * d;
            points.push_back(newPoint);
        }

        points.push_back(finalPoint);
    }

    /**
     * @brief Renderiza a linha na tela.
     */
    void render() {
        CV::line(startPoint, finalPoint);
    }

    /**
     * @brief Verifica se uma bola colidiu com a linha.
     * @param ball A bola a ser verificada.
     * @return Retorna true se houve colisão, false caso contrário.
     */
    bool isCollided(Ball ball) override {
         for(int i=0; i<points.size(); i++) {
            if(checkIntersection(ball.position, ball.radius, points[i])) {
                lastCollisionPointIndex = i;
                return true;
            }
        }
        return false;
    }

    /**
     * @brief Verifica se a colisão ocorreu em um dos cantos da linha.
     * @return Retorna true se a colisão foi em um canto, false caso contrário.
     */
    bool isCollidedIntoACorner() override {
        return isPointACorner(points[lastCollisionPointIndex]);
    }

    /**
     * @brief Verifica se um ponto é um dos cantos da linha.
     * @param point O ponto a ser verificado.
     * @return Retorna true se o ponto é um canto, false caso contrário.
     */
    bool isPointACorner(Vector2 point) {
        return point == startPoint || point == finalPoint;
    }

    /**
     * @brief Calcula o vetor normal da linha.
     */
    void calculateNormal() override {
        if(points.size() > 1) {
            Vector2 direcao = points[1] - points[0];
            normal.set(-direcao.y, direcao.x);
            normal.normalize();
        }
    }

    /**
     * @brief Obtém o vetor normal da linha.
     * @return O vetor normal da linha.
     */
    Vector2 getNormal() override {
        return normal;
    }

    /** OVERRIDE METHODS */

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
    /**
     * @brief Verifica se há interseção entre um ponto e um círculo (bola).
     * @param circlePoint O ponto central do círculo.
     * @param radius O raio do círculo.
     * @param point O ponto a ser verificado.
     * @return Retorna true se há interseção, false caso contrário.
     */
    bool checkIntersection(Vector2 circlePoint, float radius, Vector2 point) {
        float dist = point.distance(circlePoint);
        return dist <= radius;
    }

};

#endif // LINE_H_INCLUDED
