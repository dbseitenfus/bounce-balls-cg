#ifndef HOMESCREEN_H_INCLUDED
#define HOMESCREEN_H_INCLUDED

#include "ButtonManager.h"
#include "ScreenManager.h"
#include "Image.h"
#include "Ball.h"
#include <vector>

using namespace std;

class HomeScreen {

private:
    ButtonManager *buttonManager;
    Image *logo;
    Color backgroundColor;
    vector<Ball*> balls;
    vector<Line*> edges;

public:
    int width, height;
    HomeScreen(int _width, int _height) : width(_width), height(_height) {
        backgroundColor = Color::getBackgroundColor();
        setupLogo();
        createEdges();
        createBalls();
        buttonManager = new ButtonManager();
        addButons();
    }

    void setupLogo() {
        logo = new Image(new Bmp(".\\bounce-balls-cg\\images\\logo.bmp"), 0, 0);
        logo->transparency = true;
        centralizeImage(logo, 0, 0, width, height, 0, 0, 0, 100);
    }

    void createBalls() {
        Vector2 position;
        position.x = width/2;
        position.y = height/2;
        for(int i=0; i<200; i++) {
            Vector2 direction;
            direction.x = (rand() % 200)-100;
            direction.y = (rand() % 200)-100;
            direction.normalize();
            Ball *ball = new Ball(position, direction, rand()%10, Color::getRandomColor(), rand()%150+50);
            ball->setLaunchFrameDelay(i*2);
            balls.push_back(ball);
        }
    }

    void createEdges() {
        int x = 0, y = 0;
        Vector2 p0 = *new Vector2(x, y);
        Vector2 p1 = *new Vector2(x, y+screenHeight);
        Vector2 p2 = *new Vector2(x+screenWidth, y+screenHeight);
        Vector2 p3 = *new Vector2(x+screenWidth, y);
        Line *line1 = new Line(p0, p1);
        Line *line2 = new Line(p1, p2);
        Line *line3 = new Line(p2, p3);
        Line *line4 = new Line(p3, p0);
        edges.push_back(line1);
        edges.push_back(line2);
        edges.push_back(line3);
        edges.push_back(line4);
    }

    void checkCollisions(Ball *ball) {
        for(int i=0; i<edges.size(); i++) {
            Line *line = edges[i];
            if(line->isCollided(*ball)) {
                line->calculateNormal();
                changeBallDirection(line->getNormal(), ball, line->isCollidedIntoACorner());
                return;
            }
        }
    }

    void changeBallDirection(Vector2 normalCollision, Ball *ball, bool collidedIntoACorner) {
        if(collidedIntoACorner) {
            // Calcula o ângulo entre a direção atual da bola e a normal da linha de colisão
            float angle = atan2(ball->direction.y, ball->direction.x) - atan2(normalCollision.y, normalCollision.x);

            // Reflete a direção da bola em relação à normal da linha de colisão
            angle = -angle; // Inverte o ângulo
            Vector2 reflectedDirection(cos(angle), sin(angle)); // Calcula a nova direção

            ball->direction = reflectedDirection; // Atualiza a direção da bola
        } else {
            float dotProduct = ball->direction.dot(normalCollision);
            Vector2 reflection = ball->direction - (normalCollision * (2 * dotProduct));
            ball->direction = reflection;
            ball->direction.normalize();
        }

    }

    void centralizeImage(Image *image, int x1, int y1, int x2, int y2, int topMargin, int leftMargin, int rightMargin, int bottomMargin) {
        int containerWidth = x2 - x1;
        int containerHeight = y2 - y1;
        int imageX = x1 + (containerWidth - image->getWidth())/2;
        int imageY = y1 + (containerHeight - image->getHeight())/2;
        image->setPosition(imageX+leftMargin-rightMargin, imageY-topMargin+bottomMargin);
    }

    static void startButtonAction() {
        ScreenManager::getInstance()->setScreen(ScreenManager::GAME_SCREEN);
    }

    void addButons() {
        buttonManager->addButton(width/2-100, height/2-70-40, width/2+100, height/2-70+40, "Iniciar jogo", Color::GREEN, Color::WHITE, false, startButtonAction);
    }

    void render() {
        CV::clear(backgroundColor.r, backgroundColor.g, backgroundColor.b);
        renderBalls();
        logo->render();
        buttonManager->render();
    }

    void renderBalls() {
        for(int i=0; i<balls.size(); i++) {
            Ball *ball = balls[i];
            ball->render();
            ball->updatePosition();
            checkCollisions(ball);
        }

    }

    void onMouseUpdated(int mx, int my, int state) {
        buttonManager->onMouseUpdated(mx, my, state);

        /*for(int i=0; i<balls.size(); i++) {
            Ball *ball = balls[i];
          //  ball->render();
            ball->updatePosition();
            checkCollisions(ball);
        }*/
    }

};

#endif // HOMESCREEN_H_INCLUDED
