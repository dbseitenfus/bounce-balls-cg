/**
 * @file Color.h
 * @brief Define a classe Color, que abstrai a definição de cores RGB. Isso abstrai complexidade do restante do código, melhora a refatoração do projeto e legibilidade do código.
 * É muito mais fácil identificar uma cor por nome, do que por inteiros.
 */

#ifndef COLOR_H_INCLUDED
#define COLOR_H_INCLUDED

/**
 * Classe para representar cores RGB.
 */
class Color {
public:
    static const Color RED;
    static const Color GREEN;
    static const Color BLUE;
    static const Color WHITE;
    static const Color GREY;
    static const Color BLACK;
    static const Color YELLOW;
    static const Color MAGIC_MINT;
    static const Color LEMON_YELLOW;
    static const Color JASMINE;
    static const Color MELON_APRICOT;
    static const Color TOMATO;
    static const Color AMERICAN_PURPLE;
    static const Color DEEP_SPACE_SPARKLE;
    static const Color HEADER_BACKGROUND;

    float r, g, b, alpha;

    void render() {
        CV::color(r,g,b);
    }

    static Color getBackgroundColor() {
        return Color::DEEP_SPACE_SPARKLE;
    }

    /**
     * Construtor da classe Color.
     * @param _r Componente vermelho da cor.
     * @param _g Componente verde da cor.
     * @param _b Componente azul da cor.
     */

    Color(float _r, float _g, float _b) : r(_r), g(_g), b(_b) {
        alpha = 1;
    }

    /**
     * Construtor da classe Color.
     * @param _r Componente vermelho da cor.
     * @param _g Componente verde da cor.
     * @param _b Componente azul da cor.
     * @param _alpha Valor de opacidade da cor.
     */
    Color(float _r, float _g, float _b, float _alpha) : r(_r), g(_g), b(_b), alpha(_alpha) {}

    Color() {}


    static Color getRandomColor() {
        return Color((rand()%255)/255.0, (rand()%255)/255.0, rand()%255/255.0);
    }

};

/** Basic Colors */
const Color Color::RED(1, 0, 0);
const Color Color::GREEN(0, 1, 0);
const Color Color::BLUE(0, 0, 1);
const Color Color::WHITE(1, 1, 1);
const Color Color::GREY(0.8, 0.8, 0.8);
const Color Color::BLACK(0, 0, 0);
const Color Color::YELLOW(1, 1, 0);

/** Squares Colors */
const Color Color::MAGIC_MINT(0.7098, 0.9568, 0.7325);
const Color Color::LEMON_YELLOW(1, 0.945098039, 0.619607843);
const Color Color::JASMINE(1, 0.8662745098, 0.54117647);
const Color Color::MELON_APRICOT(1, 0.729411764, 0.41960743);
const Color Color::TOMATO(1, 0.396078431, 0.262745098);
const Color Color::AMERICAN_PURPLE(0.258823529, 0.137254902, 0.262745098);

/** Background Color*/
const Color Color::DEEP_SPACE_SPARKLE(0.239215686, 0.407843137, 0.407843137);

/** Game Header Color*/
const Color Color::HEADER_BACKGROUND(0.0392156862745098, 0.3607843137254902, 0.35294117647058826);

#endif // COLOR_H_INCLUDED
