#ifndef BALL_H_INCLUDED
#define BALL_H_INCLUDED

class Ball {

public:
    int x, y, radius;
    Color backgroundColor;

    Ball(int _x, int _y, int _radius, Color _backgroundColor) : x(_x), y(_y), radius(_radius), backgroundColor(_backgroundColor) {}

    void render() {
        backgroundColor.render();
        CV::circleFill(x,y, radius, 30);
    }

};

#endif // BALL_H_INCLUDED
