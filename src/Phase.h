#ifndef PHASE_H_INCLUDED
#define PHASE_H_INCLUDED

#include <vector>
#include "Collider.h"

using namespace std;

/**
    Os colisores são criados em uma matriz, representando cada turno do jogo. A cada turno, uma nova linha é renderizada, até acabar.
    As posições dos colisores são iniciadas nessa classe apenas com sua posição x, pois a posição x é alterada conforme o turno da partida.
*/

class Phase {

public:
    vector<vector<Collider*>> colliders;
    float ballVelocity;


    Phase(vector<vector<Collider*>> _colliders) : colliders(_colliders) {
        ballVelocity = 0.1;
    }

    Phase(int screenWidth) {
        ballVelocity = 300;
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

};

#endif // PHASE_H_INCLUDED
