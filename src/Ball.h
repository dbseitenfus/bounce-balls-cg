#ifndef BALL_H_INCLUDED
#define BALL_H_INCLUDED

class Ball {

public:
    int radius;
    Color backgroundColor;
    Vector2 position;
    Vector2 direction;

    Ball(Vector2 _position, Vector2 _direction, int _radius, Color _backgroundColor) : position(_position), direction(_direction), radius(_radius), backgroundColor(_backgroundColor) {}

    void render() {
        backgroundColor.render();
        CV::circleFill(position, radius, 30);
    }

};

#endif // BALL_H_INCLUDED
