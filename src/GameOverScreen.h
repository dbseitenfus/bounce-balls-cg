#ifndef GAMEOVERSCREEN_H_INCLUDED
#define GAMEOVERSCREEN_H_INCLUDED

class GameOverScreen {
public:
    int width, height;
    Text *text;
    GameOverScreen(int _width, int _height) : width(_width), height(_height) {
        text = new Text(width/2, height/2, "GAME OVER", Color::RED);
    }

    void render() {
        text->render();
    }

};

#endif // GAMEOVERSCREEN_H_INCLUDED
