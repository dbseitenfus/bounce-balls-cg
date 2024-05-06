#ifndef SQUARE_H_INCLUDED
#define SQUARE_H_INCLUDED

#include "Color.h"
#include "Vector2.h"
#include "Line.h"
#include "Collider.h"
#include <string>
#include <iostream>

class Square : public Collider {

public:
    Line* lines[4];
    int value;
    Color backgroundColor, textColor;
    const char* text;
    int collidedLineIndex;
    int x1, y1, x2, y2, size;

    Square(int x, int y, int _size, Color _backgroundColor, Color _textColor, int _value) : backgroundColor(_backgroundColor), textColor(_textColor), value(_value), size(_size) {
        generateLines(x, y, size);
        generateText();
        generateBackgroundColor();
        collidedLineIndex = 0;
    }

    ~Square() {
        delete[] text; // Liberar a memória alocada para o texto
    }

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

    void render() {
        backgroundColor.render();

        CV::rectFill(x1, y1, x2, y2);
        CV::color(textColor.r, textColor.g, textColor.b);
        CV::text(x1+(x2-x1)/2, y1+(y2-y1)/2, text);
    }

    void setValue(int _value) {
        value = _value;
        generateText();
        generateBackgroundColor();
    }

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

     void calculateNormal() {
        Line *line = lines[collidedLineIndex];
        line->calculateNormal();
    }

    Vector2 getNormal() {
        Line *line = lines[collidedLineIndex];
        return line->getNormal();
    }

    void decreaseValue() override {
        value -= 1;
        generateText();
    }

    int getValue() override {
        return value;
    }

    void setPosition(Vector2 _position) override {
        std::cout << "\natualizando posicao!!! " << _position.x;
        generateLines(_position.x, _position.y, size);
    }

    void setPositionY(float _y) override {
        generateLines(x1, _y, size);
    }

    Vector2 getPosition() override {
        return *new Vector2(x1, y1);
    }

    int getSize() override {
        return size;
    }

private:
    void generateText() {
        std::string str = std::to_string(value);
        text = new char[str.length() + 1]; // Alocar memória para o texto
        strcpy(const_cast<char*>(text), str.c_str()); // Copiar a string convertida para a memória alocada
    }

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
        }
};


#endif // SQUARE_H_INCLUDED
