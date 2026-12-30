/**
 * @file CollisionDetector.h
 * @brief Declaração da classe CollisionDetector que contém métodos estáticos para detecção de colisões.
 *
 * A classe CollisionDetector fornece métodos para verificar colisões entre bolas e outros objetos no jogo.
 */

#ifndef COLLISIONDETECTOR_H_INCLUDED
#define COLLISIONDETECTOR_H_INCLUDED

#include "Vector2.h"
#include "Ball.h"
#include "Line.h"

/**
 * @class CollisionDetector
 * @brief Classe que fornece métodos para detecção de colisões no jogo.
 */
class CollisionDetector {
public:
    /**
     * @brief Verifica se houve colisão entre uma bola e dois pontos.
     * @param ball A bola a ser verificada para colisão.
     * @param p1 O primeiro ponto.
     * @param p2 O segundo ponto.
     * @return Retorna true se houve colisão, false caso contrário.
     */
    static bool isCollided(Ball ball, Vector2 p1, Vector2 p2) {
        return checkIntersection(ball.position, ball.radius, p1) || checkIntersection(ball.position, ball.radius, p2);
    }

    /**
     * @brief Verifica se houve colisão entre uma bola e uma linha.
     * @param ball A bola a ser verificada para colisão.
     * @param line A linha a ser verificada para colisão.
     * @return Retorna true se houve colisão, false caso contrário.
     */
    static bool isCollided(Ball ball, Line line) {
        for(int i = 0; i < sizeof(line.points) / sizeof(Vector2); i++) {
            if(checkIntersection(ball.position, ball.radius, line.points[i])) {
                return true;
            }
        }
        return false;
    }

private:
    /**
     * @brief Verifica se um ponto está dentro do círculo definido pela posição e raio da bola.
     * @param circlePoint A posição do centro do círculo.
     * @param radius O raio do círculo.
     * @param point O ponto a ser verificado.
     * @return Retorna true se o ponto está dentro do círculo, false caso contrário.
     */
    static bool checkIntersection(Vector2 circlePoint, float radius, Vector2 point) {
        float dist = point.distance(circlePoint);
        return dist <= radius;
    }
};

#endif // COLLISIONDETECTOR_H_INCLUDED
