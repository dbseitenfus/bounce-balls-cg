/**
 * @file Text.h
 * @brief Definição da classe Text para renderização de texto na tela.
 *
 * Este arquivo contém a definição da classe Text, que é utilizada para renderizar texto na tela.
 */

#ifndef TEXT_H_INCLUDED
#define TEXT_H_INCLUDED

#include "Color.h"
#include "gl_canvas2d.h"
#include <string>

/**
 * Classe para renderização de texto na tela.
 */
class Text {
public:
    int x;
    int y;
    const char* text;
    Color color;
    int spacing;
    int textLength;

    /**
     *  Construtor da classe Text.
     * @param _x Coordenada x do texto.
     * @param _y Coordenada y do texto.
     * @param _text Texto a ser renderizado.
     * @param _color Cor do texto.
     */
    Text(int _x, int _y, const char* _text, Color _color, int _spacing) : x(_x), y(_y), text(_text), color(_color), spacing(_spacing) {}

    Text(int _x, int _y, const char* _text, Color _color) : x(_x), y(_y), text(_text), color(_color) {
        spacing = 10;
    }

    Text(int _x, int _y, int value, Color _color) : x(_x), y(_y), color(_color) {
        generateTextByValue(value);
    }

    Text() {
        x=-1;
        y=-1;
        text = "";
        spacing = 10;
    }

    ~Text() {
        delete[] text; // Liberar a memória alocada para o texto
    }

    /**
     * Renderiza o texto na tela.
     */
    void render() {
        color.render();
        CV::text(x, y, text, spacing);
    }

    void generateTextByValue(int _value) {
        std::string str = std::to_string(_value);
        textLength = str.length();
        text = new char[textLength + 1]; // Alocar memória para o texto
        strcpy(const_cast<char*>(text), str.c_str()); // Copiar a string convertida para a memória alocada
    }
};

#endif // TEXT_H_INCLUDED
