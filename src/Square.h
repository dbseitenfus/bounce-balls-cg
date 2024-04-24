#ifndef SQUARE_H_INCLUDED
#define SQUARE_H_INCLUDED

#include "Color.h"
#include <string>

class Square {

public:
    int x1, y1, x2, y2, value;
    Color backgroundColor, textColor;
    const char* text;

    Square(int _x1, int _y1, int _x2, int _y2, Color _backgroundColor, Color _textColor, int _value) : x1(_x1), y1(_y1), x2(_x2), y2(_y2), backgroundColor(_backgroundColor), textColor(_textColor), value(_value) {
         generateText();
    }

    void render() {
        CV::color(backgroundColor.r, backgroundColor.g, backgroundColor.b);
        CV::rectFill(x1, y1, x2, y2);
        CV::color(textColor.r, textColor.g, textColor.b);
        CV::text(x1+(x2-x1)/2, y1+(y2-y1)/2, text);
    }

    void setValue(int _value) {
        value = _value;
        generateText();
    }

private:
    void generateText() {
        text = std::to_string(value).c_str();
    }
};


#endif // SQUARE_H_INCLUDED
