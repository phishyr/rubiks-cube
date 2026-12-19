#include <iostream>

enum Color { W, O, G, R, B, Y };

void PrintSquare(int color) {
    switch (color) {
        case W:
            std::cout << "⬜ "; break;
        case O:
            std::cout << "🟧 "; break;
        case G:
            std::cout << "🟩 "; break;
        case R:
            std::cout << "🟥 "; break;
        case B:
            std::cout << "🟦 "; break;
        case Y:
            std::cout << "🟨 "; break;
    }        
}

void PrintRow(int* RowFirstElement) {
    std::cout << "  ";
    for (int i = 0; i < 3; ++i) {
        PrintSquare(RowFirstElement[i]);
    }
}

void PrintCube(int ptrCube[][3][3]) {

    for (int i = 0; i < 3; ++i) {                                       // white face rows          
        std::cout << "           "; 
        PrintRow(&ptrCube[W][i][0]);                                    // [W] - face; [i] - row (1 of 3); 
        std::cout << "\n";                                              // [0] - element in this row (function takes 0)
    }
    std::cout << "\n";
    
    for (int i = 0; i < 3; ++i) {                                       // through rows
        for (int j = O; j < 5; ++j) {                                   // through orange, green, red and blue face
            PrintRow(&ptrCube[j][i][0]);
        }
        std::cout << "\n";
    }
    std::cout << "\n";    
   
    for (int i = 0; i < 3; ++i) {                                       // yellow face rows          
        std::cout << "           "; 
        PrintRow(&ptrCube[Y][i][0]);                                    // [Y] - face; [i] - row (1 of 3); 
        std::cout << "\n";                                              // [0] - element in this row (function takes 0)
    }
    std::cout << "\n";

}


void RotateFaceClockwise(int face[][3]) {

    int tempSquareCorner = face[0][0];
    int tempSquareEdge = face[0][1];

    face[0][0] = face[2][0];
    face[2][0] = face[2][2];
    face[2][2] = face[0][2];
    face[0][2] = tempSquareCorner;
    
    face[0][1] = face[1][0];
    face[1][0] = face[2][1];
    face[2][1] = face[1][2];
    face[1][2] = tempSquareEdge;

}

void RotateFaceCounterClockwise(int face[][3]) {

    int tempSquareCorner = face[0][0];
    int tempSquareEdge = face[0][1];

    face[0][0] = face[0][2];
    face[0][2] = face[2][2];
    face[2][2] = face[2][0];
    face[2][0] = tempSquareCorner;
    
    face[0][1] = face[1][2];
    face[1][2] = face[2][1];
    face[2][1] = face[1][0];
    face[1][0] = tempSquareEdge;
    
}

void Rotate(int cube[][3][3], int center, bool clockwise) {

    if (clockwise) {
        RotateFaceClockwise(cube[center]);
    } else {
        RotateFaceCounterClockwise(cube[center]);
    }

    switch (center) {
        case W: case Y:

            break;
        case O: case R:

            break;
        case G: case B:

            break;
    }

}


void RotateUpClockwise(int cube[][3][3]) {
    
        // Rotating face
    RotateFaceClockwise(cube[W]);
    
    // Rotating sides
    int tempRow[3];
    for (int i = 0; i < 3; ++i) {tempRow[i] = cube[O][0][i];}           // saving upper orange row       
    
    for (int i = O; i < B; ++i) {                                       // rotating rows of other 3 faces
        for (int j = 0; j < 3; ++j) {
            cube[i][0][j] = cube[i+1][0][j];           
        }
    }

    for (int i = 0; i < 3; ++i) {cube[B][0][i] = tempRow[i];}           // initializing blue row with tempRow
        
    std::cout << std::endl;
}

void RotateUpCounterClockwise(int cube[][3][3]) {
    
        // Rotating face
    RotateFaceCounterClockwise(cube[W]);
    
        // Rotating sides
    int tempRow[3];
    for (int i = 0; i < 3; ++i) {tempRow[i] = cube[B][0][i];}           // saving upper blue row
    
    for (int i = B; i > O; --i) {                                       // rotating rows of other 3 faces
        for (int j = 0; j < 3; ++j) {
            cube[i][0][j] = cube[i-1][0][j];           
        }
    }

    for (int i = 0; i < 3; ++i) {cube[O][0][i] = tempRow[i];}           // initializing orange row with tempRow
        
    std::cout << std::endl;
}

void RotateRightClockwise(int cube[][3][3]) {

        // Rotating face
    RotateFaceClockwise(cube[R]);

        // Rotating sides
    int tempLine[3];
    for (int i = 0; i < 3; ++i) {tempLine[i] = cube[G][i][2];}           // `0 2 6 4 0 2 6` is the order, so we can't use for() 
    for (int i = 0; i < 3; ++i) {cube[G][i][2] = cube[Y][i][2];}        // Y => G
    for (int i = 0; i < 3; ++i) {cube[Y][i][2] = cube[B][2-i][0];}        // B => Y
    for (int i = 0; i < 3; ++i) {cube[B][2-i][0] = cube[W][i][2];}        // W => B
    for (int i = 0; i < 3; ++i) {cube[W][i][2] = tempLine[i];}
    
}

void RotateRightCounterClockwise(int cube[][3][3]) {

        // Rotating face
    RotateFaceCounterClockwise(cube[R]);

        // Rotating sides
    int tempRow[3];
    for (int i = 0; i < 3; ++i) {tempRow[i] = cube[G][i][2];}           // `0 2 6 4 0 2 6` is the order, so we can't use for() 
    for (int i = 0; i < 3; ++i) {cube[G][i][2] = cube[W][i][2];}        // W => G
    for (int i = 0; i < 3; ++i) {cube[W][i][2] = cube[B][2-i][0];}        // B => W
    for (int i = 0; i < 3; ++i) {cube[B][2-i][0] = cube[Y][i][2];}        // Y => B
    for (int i = 0; i < 3; ++i) {cube[Y][i][2] = tempRow[i];}
    
}

void RotateFrontClockwise(int cube[][3][3]) {

        // Rotating face
    RotateFaceClockwise(cube[G]);

        // Rotating sides
    int tempLine[3];
    for (int i = 0; i < 3; ++i) {tempLine[i] = cube[W][2][i];}
    for (int i = 0; i < 3; ++i) {cube[W][2][i] = cube[O][i][2];}
    for (int i = 0; i < 3; ++i) {cube[O][i][2] = cube[Y][0][i];}
    for (int i = 0; i < 3; ++i) {cube[Y][0][i] = cube[R][i][0];}
    for (int i = 0; i < 3; ++i) {cube[R][i][0] = tempLine[i];}
}

void RotateFrontCounterClockwise(int cube[][3][3]) {

        // Rotating face
    RotateFaceCounterClockwise(cube[G]);

        // Rotating sides
    int tempLine[3];
    for (int i = 0; i < 3; ++i) {tempLine[i] = cube[W][2][i];}
    for (int i = 0; i < 3; ++i) {cube[W][2][i] = cube[R][i][0];}
    for (int i = 0; i < 3; ++i) {cube[R][i][0] = cube[Y][0][i];}
    for (int i = 0; i < 3; ++i) {cube[Y][0][i] = cube[O][i][2];}
    for (int i = 0; i < 3; ++i) {cube[O][i][2] = tempLine[i];}
}

void RotateLeftClockwise(int cube[][3][3]) {

        // Rotating face
    RotateFaceClockwise(cube[R]);

        // Rotating sides
    int tempLine[3];
    for (int i = 0; i < 3; ++i) {tempLine[i] = cube[G][i][0];}          // `0 2 6 4 0 2 6` is the order, so we can't use for() 
    for (int i = 0; i < 3; ++i) {cube[G][i][0] = cube[W][i][0];}        // W => G
    for (int i = 0; i < 3; ++i) {cube[W][i][0] = cube[B][2-i][2];}      // B => Y
    for (int i = 0; i < 3; ++i) {cube[B][2-i][2] = cube[Y][i][0];}      // Y => B
    for (int i = 0; i < 3; ++i) {cube[Y][i][0] = tempLine[i];}
    
}

void RotateLeftCounterClockwise(int cube[][3][3]) {

        // Rotating face
    RotateFaceCounterClockwise(cube[R]);

        // Rotating sides
    int tempLine[3];
    for (int i = 0; i < 3; ++i) {tempLine[i] = cube[G][i][0];}          // `0 2 6 4 0 2 6` is the order, so we can't use for() 
    for (int i = 0; i < 3; ++i) {cube[G][i][0] = cube[Y][i][0];}        // Y => G
    for (int i = 0; i < 3; ++i) {cube[Y][i][0] = cube[B][2-i][2];}      // B => Y
    for (int i = 0; i < 3; ++i) {cube[B][2-i][2] = cube[W][i][0];}      // W => B
    for (int i = 0; i < 3; ++i) {cube[W][i][0] = tempLine[i];}
    
}

int main() {

    int cube[6][3][3] = {
        {{ W, W, W }, { W, W, W }, { W, W, W }},                        // white
        {{ O, O, O }, { O, O, O }, { O, O, O }},                        // orange
        {{ G, G, G }, { G, G, G }, { G, G, G }},                        // green
        {{ R, R, R }, { R, R, R }, { R, R, R }},                        // red
        {{ B, B, B }, { B, B, B }, { B, B, B }},                        // blue
        {{ Y, Y, Y }, { Y, Y, Y }, { Y, Y, Y }},                        // yellow
    };

    PrintCube(cube);
    
    //                     // =-=-=-=-=-=* ROTATE *=-=-=-=-=-= //
    

 
    for (int i = 0; i < 1; ++i) {
        RotateRightClockwise(cube);
        RotateUpClockwise(cube);
        RotateRightCounterClockwise(cube);
        RotateUpCounterClockwise(cube);
    }
    
    PrintCube(cube);
    
}