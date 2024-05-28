#ifndef PHASE_H_INCLUDED
#define PHASE_H_INCLUDED

#include <vector>
#include "Collider.h"

using namespace std;

/**
    Os colisores são criados em uma matriz, representando cada turno do jogo. A cada turno, uma nova linha é renderizada, até acabar.
    As posições dos colisores são iniciadas nessa classe apenas com sua posição x, pois a posição x é alterada conforme o turno da partida.
*/

class Level {

public:
    vector<vector<Collider*>> colliders;
    float ballVelocity = 500;

    Level() {

    }

    Level(vector<vector<Collider*>> _colliders) : colliders(_colliders) {

    }

    Level(int screenWidth) {
        int squareSize = 50;
        int numberSquares = screenWidth/squareSize;
        //int numberSquares = 1;
        int numberPhases = 5;
        for(int i=0; i<numberPhases; i++) {
            int posX = 0;
            vector<Collider*> row = {};
            int value = 4;
            for(int j=0; j<numberSquares; j++) {
                posX = squareSize*j;
                row.push_back(new Square(posX, 0, squareSize, Color::RED, Color::WHITE, value));
                value+=2;
            }
            colliders.push_back(row);
        }
    }

    static Level* getLevel1() {
        vector<vector<Collider*>> colliders;
        int squareSize = 50;
        int numberSquares = screenWidth/squareSize;
        int numberPhases = 3;
        for(int i=0; i<numberPhases; i++) {
            int posX = 0;
            vector<Collider*> row = {};
            int value = i+1;
            for(int j=0; j<numberSquares; j++) {
                posX = squareSize*j;
                row.push_back(new Square(posX, 0, squareSize, Color::RED, Color::WHITE, value));
                if(j==numberSquares/2) row.push_back(new Square(posX, 0, squareSize, Color::RED, Color::WHITE, 15));
            }
            colliders.push_back(row);
        }
        return new Level(colliders);
    }

    static Level* getLevel2() {
        int squareSize = 50;
        vector<vector<Collider*>> colliders;
        vector<Collider*> line1 = {};
        for(int i=3; i<11; i++) {
            if(i!=6 || i!=7) line1.push_back(new Square(i*squareSize, 0, squareSize, 10));
            else line1.push_back(new Square(i*squareSize, 0, squareSize, 15));
        }

        vector<Collider*> line2 = {};
        line2.push_back(new Square(150, 0, squareSize, 10));
        line2.push_back(new Square(300, 0, squareSize, 20));
        line2.push_back(new Square(350, 0, squareSize, 20));
        line2.push_back(new Square(500, 0, squareSize, 10));

        vector<Collider*> line3 = {};
        line3.push_back(new Square(150, 0, squareSize, 10));
        line3.push_back(new Square(300, 0, squareSize, 20));
        line3.push_back(new Square(350, 0, squareSize, 20));
        line3.push_back(new Square(500, 0, squareSize, 10));

        vector<Collider*> line4 = {};
        for(int i=3; i<11; i++) {
            line4.push_back(new Square(i*squareSize, 0, squareSize, 10));
        }

        colliders.push_back(line1);
        colliders.push_back(line2);
        colliders.push_back(line3);
        colliders.push_back(line4);

        return new Level(colliders);
    }

    static Level* getLevel3() {
        int squareSize = 50;
        vector<vector<Collider*>> colliders;
        vector<Collider*> line1 = {};
        line1.push_back(new Square(50, 0, squareSize, 10));
        line1.push_back(new Square(100, 0, squareSize, 10));
        line1.push_back(new Square(150, 0, squareSize, 10));
        line1.push_back(new Square(200, 0, squareSize, 10));
        line1.push_back(new Square(250, 0, squareSize, 10));
        line1.push_back(new Square(300, 0, squareSize, 30));
        line1.push_back(new Square(350, 0, squareSize, 20));
        line1.push_back(new Square(400, 0, squareSize, 30));
        line1.push_back(new Square(450, 0, squareSize, 10));
        line1.push_back(new Square(500, 0, squareSize, 10));
        line1.push_back(new Square(550, 0, squareSize, 10));
        line1.push_back(new Square(600, 0, squareSize, 10));
        line1.push_back(new Square(650, 0, squareSize, 10));

        vector<Collider*> line2 = {};

        vector<Collider*> line3;
        line3.push_back(new Square(50, 0, squareSize, 10));
        line3.push_back(new Square(100, 0, squareSize, 10));
        line3.push_back(new Square(150, 0, squareSize, 10));
        line3.push_back(new Square(200, 0, squareSize, 10));
        line3.push_back(new Square(250, 0, squareSize, 50));
        line3.push_back(new Square(300, 0, squareSize, 20));
        line3.push_back(new Square(350, 0, squareSize, 50));
        line3.push_back(new Square(400, 0, squareSize, 10));
        line3.push_back(new Square(450, 0, squareSize, 10));
        line3.push_back(new Square(500, 0, squareSize, 10));
        line3.push_back(new Square(550, 0, squareSize, 10));
        line3.push_back(new Square(600, 0, squareSize, 10));
        line3.push_back(new Square(650, 0, squareSize, 10));

        vector<Collider*> line4 = {};

        vector<Collider*> line5;
        line5.push_back(new Square(50, 0, squareSize, 10));
        line5.push_back(new Square(100, 0, squareSize, 10));
        line5.push_back(new Square(150, 0, squareSize, 10));
        line5.push_back(new Square(200, 0, squareSize, 10));
        line5.push_back(new Square(250, 0, squareSize, 70));
        line5.push_back(new Square(300, 0, squareSize, 20));
        line5.push_back(new Square(350, 0, squareSize, 70));
        line5.push_back(new Square(400, 0, squareSize, 10));
        line5.push_back(new Square(450, 0, squareSize, 10));
        line5.push_back(new Square(500, 0, squareSize, 10));
        line5.push_back(new Square(550, 0, squareSize, 10));
        line5.push_back(new Square(600, 0, squareSize, 10));
        line5.push_back(new Square(650, 0, squareSize, 10));


        colliders.push_back(line1);
        colliders.push_back(line2);
        colliders.push_back(line3);
        colliders.push_back(line4);
        colliders.push_back(line5);
        return new Level(colliders);
    }

};

#endif // PHASE_H_INCLUDED
