/**
 * @file Square.h
 * @brief Define a classe Square que representa um quadrado colídivel no jogo.
 */

#ifndef SQUARE_H_INCLUDED
#define SQUARE_H_INCLUDED

#include "Color.h"
#include "Vector2.h"
#include "Line.h"
#include "Collider.h"
#include "Text.h"
#include <string>
#include <iostream>

/**
 * @class Square
 * @brief Representa um quadrado com propriedades como valor, cor de fundo e cor do texto.
 */
class Square : public Collider {

public:
    Line* lines[4];
    int value;
    Color backgroundColor, textColor;
    //const char* text;
    Text *text;
    int collidedLineIndex;
    int x1, y1, x2, y2, size;
    int textPaddingLeft;


    Square(int x, int y, int _size, Color _backgroundColor, Color _textColor, int _value) : backgroundColor(_backgroundColor), textColor(_textColor), value(_value), size(_size) {
        text = new Text();
        generateLines(x, y, size);
        generateText();
        generateBackgroundColor();
        collidedLineIndex = 0;
    }

    Square(int x, int y, int _size, int _value) : value(_value), size(_size) {
        text = new Text();
        generateLines(x, y, size);
        generateText();
        generateBackgroundColor();
        collidedLineIndex = 0;
    }

    /**
     * @brief Gera as linhas que compõem o quadrado.
     * @param x A coordenada x do canto superior esquerdo do quadrado.
     * @param y A coordenada y do canto superior esquerdo do quadrado.
     * @param size O tamanho do quadrado.
     */
    void generateLines(int x, int y, int size) {
        x1 = x;
        y1 = y;
        x2 = x+size;
        y2 = y+size;

        Vector2 p0 = *new Vector2(x, y);
        Vector2 p1 = *new Vector2(x, y2);
        Vector2 p2 = *new Vector2(x2, y2);
        Vector2 p3 = *new Vector2(x2, y);

        lines[0] = new Line(p0, p1);
        lines[1] = new Line(p1, p2);
        lines[2] = new Line(p2, p3);
        lines[3] = new Line(p3, p0);
    }

    /**
     * @brief Renderiza o quadrado na tela.
     */
    void render() {
        backgroundColor.render();
        CV::rectFill(x1, y1, x2, y2);
        text->render();
        renderLines();
    }

    /**
     * @brief Renderiza as linhas do quadrado.
     */
    void renderLines() {
        textColor.render();
        for(int i=0; i<4; i++) {
            lines[i]->render();
        }
    }

    void setValue(int _value) {
        value = _value;
        generateText();
        generateBackgroundColor();
    }

     /**
     * @brief Verifica se o quadrado colidiu com a bola.
     * @param ball A bola com a qual verificar a colisão.
     * @return true se houve colisão, false caso contrário.
     */
    bool isCollided(Ball ball) override {
        for(int i=0; i<4; i++) {
            if(lines[i]->isCollided(ball)) {
                collidedLineIndex = i;
                decreaseValue();
                return true;
            }
        }
        return false;
    }

    /**
     * @brief Verifica se a colisão ocorreu em um canto do quadrado.
     * @return true se a colisão foi em um canto, false caso contrário.
     */
    bool isCollidedIntoACorner() override {
        return lines[collidedLineIndex]->isCollidedIntoACorner();
    }

    /**
     * @brief Calcula a normal da linha de colisão.
     */
     void calculateNormal() {
        Line *line = lines[collidedLineIndex];
        line->calculateNormal();
    }

    /**
     * @brief Obtém a normal da linha de colisão.
     * @return A normal da linha de colisão.
     */
    Vector2 getNormal() {
        Line *line = lines[collidedLineIndex];
        return line->getNormal();
    }

    /**
     * @brief Decrementa o valor do quadrado.
     */
    void decreaseValue() override {
        value -= 1;
        generateText();
        generateBackgroundColor();
    }

    /**
     * @brief Obtém o valor atual do quadrado.
     * @return O valor atual do quadrado.
     */
    int getValue() override {
        return value;
    }

    /**
     * @brief Define a posição do quadrado.
     * @param _position A posição a ser definida.
     */
    void setPosition(Vector2 _position) override {
        generateLines(_position.x, _position.y, size);
        generateText();
    }

    /**
     * @brief Define a posição vertical do quadrado.
     * @param _y A coordenada y da nova posição.
     */
    void setPositionY(float _y) override {
        generateLines(x1, _y, size);
        generateText();
    }

    /**
     * @brief Obtém a posição do quadrado.
     * @return A posição atual do quadrado.
     */
    Vector2 getPosition() override {
        return *new Vector2(x1, y1);
    }

    /**
     * @brief Obtém o tamanho do quadrado.
     * @return O tamanho do quadrado.
     */
    int getSize() override {
        return size;
    }

private:
    /**
     * @brief Gera o texto associado ao valor do quadrado.
     */
    void generateText() {
        text->generateTextByValue(value);
        text->color = Color::getBackgroundColor();
        text->x = (x1+(x2-x1)/2)-textPaddingLeft;
        text->y = y1+(y2-y1)/2;

        if(text->textLength >= 100) {
            textPaddingLeft = 20;
        } else if (text->textLength >= 10) {
            textPaddingLeft = 20;
        } else {
            textPaddingLeft = 5;
        }
    }

    /**
     * @brief Gera a cor de fundo do quadrado com base em seu valor.
     */
        void generateBackgroundColor() {
            if(value > 0 && value <= 10) {
                backgroundColor = Color::MAGIC_MINT;
            } else if (value > 10 && value <= 20){
                backgroundColor = Color::LEMON_YELLOW;
            } else if (value > 20 && value <= 30) {
                backgroundColor = Color::JASMINE;
            } else if (value > 30 && value <= 50) {
                backgroundColor = Color::MELON_APRICOT;
            } else if (value > 50 && value <= 80) {
                backgroundColor = Color::TOMATO;
            } else {
                backgroundColor = Color::AMERICAN_PURPLE;
            }

            textColor = Color::getBackgroundColor();
        }
};


#endif // SQUARE_H_INCLUDED

