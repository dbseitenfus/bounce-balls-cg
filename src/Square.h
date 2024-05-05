#ifndef SQUARE_H_INCLUDED
#define SQUARE_H_INCLUDED

#include "Color.h"
#include "Vector2.h"
#include "Line.h"
#include "Collidable.h"
#include <string>

class Square : public Collidable {

public:
    Line* lines[4];
    int value;
    Color backgroundColor, textColor;
    const char* text;
    int collidedLineIndex;
    int x1, y1, x2, y2;

    Square(int x, int y, int size, Color _backgroundColor, Color _textColor, int _value) : backgroundColor(_backgroundColor), textColor(_textColor), value(_value) {
        generateLines(x, y, size);
        generateText();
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

private:
    void generateText() {
        std::string str = std::to_string(value);
        text = new char[str.length() + 1]; // Alocar memória para o texto
        strcpy(const_cast<char*>(text), str.c_str()); // Copiar a string convertida para a memória alocada
    }
};


#endif // SQUARE_H_INCLUDED
