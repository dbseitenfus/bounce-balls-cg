#ifndef COLLIDABLE_H_INCLUDED
#define COLLIDABLE_H_INCLUDED

#include "Ball.h"
#include "Vector2.h"

/**
 * @file Collider.h
 * @brief Declaração da classe abstrata Collider que representa um objeto colidível no jogo.
 *
 * A classe Collider serve como uma interface para todos os objetos que podem colidir com uma bola no jogo.
 */

/**
 * @class Collider
 * @brief Interface para objetos colidíveis no jogo.
 */
class Collider {
public:
    /**
     * @brief Verifica se houve colisão com uma bola.
     * @param ball A bola a ser verificada para colisão.
     * @return Retorna true se houve colisão, false caso contrário.
     */
    virtual bool isCollided(Ball ball) {
        return false;
    }

    /**
     * @brief Verifica se a colisão ocorreu em um canto.
     * @return Retorna true se a colisão foi em um canto, false caso contrário.
     */
    virtual bool isCollidedIntoACorner() {
        return false;
    }

    /**
     * @brief Calcula a normal da superfície onde ocorreu a colisão.
     */
    virtual void calculateNormal() {
        // Método a ser implementado pelas classes derivadas.
    }

    /**
     * @brief Obtém a normal da superfície onde ocorreu a colisão.
     * @return Vetor representando a normal da superfície.
     */
    virtual Vector2 getNormal() {
        return Vector2();
    }

    /**
     * @brief Renderiza o objeto colidível.
     */
    virtual void render() {
        // Método a ser implementado pelas classes derivadas.
    }

    /**
     * @brief Decrementa o valor do objeto colidível.
     */
    virtual void decreaseValue() {
        // Método a ser implementado pelas classes derivadas.
    }

    /**
     * @brief Obtém o valor do objeto colidível.
     * @return Valor do objeto colidível.
     */
    virtual int getValue() {
        return 0;
    }

    /**
     * @brief Define a posição do objeto colidível.
     * @param _position Nova posição do objeto.
     */
    virtual void setPosition(Vector2 _position) {
        // Método a ser implementado pelas classes derivadas.
    }

    /**
     * @brief Define a posição Y do objeto colidível.
     * @param _y Nova posição Y do objeto.
     */
    virtual void setPositionY(float _y) {
        // Método a ser implementado pelas classes derivadas.
    }

    /**
     * @brief Obtém a posição do objeto colidível.
     * @return Posição do objeto.
     */
    virtual Vector2 getPosition() {
        return Vector2();
    }

    /**
     * @brief Obtém o tamanho do objeto colidível.
     * @return Tamanho do objeto.
     */
    virtual int getSize() {
        return 0;
    }
};

#endif // COLLIDABLE_H_INCLUDED
