#ifndef BALL_H_INCLUDED
#define BALL_H_INCLUDED

class Ball {

public:
    int radius;
    Color backgroundColor;
    Vector2 position;
    Vector2 direction;

    Ball(Vector2 _position, Vector2 _direction, int _radius, Color _backgroundColor) : position(_position), direction(_direction), radius(_radius), backgroundColor(_backgroundColor) {
        direction.normalize();
    }

    void render() {
        backgroundColor.render();
        CV::circleFill(position, radius, 30);
        CV::color(0,1,0);
        //CV::line(position, position+(direction*15));
    }

    void updatePosition(float velocity) {
        position.x += direction.x * velocity;
        position.y += direction.y * velocity;
    }

};

#endif // BALL_H_INCLUDED
