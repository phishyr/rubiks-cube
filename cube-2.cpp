#include <cctype>
#include <iostream>
#include <map>
#include <vector>
#include <string>

enum Color { W, O, G, R, B, Y };

int cube[6][3][3] = {
    {{ W, W, W }, { W, W, W }, { W, W, W }},                        // white
    {{ O, O, O }, { O, O, O }, { O, O, O }},                        // orange
    {{ G, G, G }, { G, G, G }, { G, G, G }},                        // green
    {{ R, R, R }, { R, R, R }, { R, R, R }},                        // red
    {{ B, B, B }, { B, B, B }, { B, B, B }},                        // blue
    {{ Y, Y, Y }, { Y, Y, Y }, { Y, Y, Y }},                        // yellow
};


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

std::map<int, std::vector<int*>> OuterRing = {
    
    {W, { &cube[B][0][2], &cube[B][0][1], &cube[B][0][0],
          &cube[R][0][2], &cube[R][0][1], &cube[R][0][0],
          &cube[G][0][2], &cube[G][0][1], &cube[G][0][0],
          &cube[O][0][2], &cube[O][0][1], &cube[O][0][0] }},

    {O, { &cube[W][0][0], &cube[W][1][0], &cube[W][2][0],
          &cube[G][0][0], &cube[G][1][0], &cube[G][2][0],
          &cube[Y][0][0], &cube[Y][1][0], &cube[Y][2][0],
          &cube[B][2][2], &cube[B][1][2], &cube[B][0][2] }},

    {G, { &cube[O][2][2], &cube[O][1][2], &cube[O][0][2],
          &cube[W][2][0], &cube[W][2][1], &cube[W][2][2],
          &cube[R][0][0], &cube[R][1][0], &cube[R][2][0],
          &cube[Y][0][2], &cube[Y][0][1], &cube[Y][0][0] }},

    {R, { &cube[B][0][0], &cube[B][1][0], &cube[B][2][0],
          &cube[Y][2][2], &cube[Y][1][2], &cube[Y][0][2],
          &cube[G][2][2], &cube[G][1][2], &cube[G][0][2],
          &cube[W][2][2], &cube[W][1][2], &cube[W][0][2] }},

    {B, { &cube[R][2][2], &cube[R][1][2], &cube[R][0][2],
          &cube[W][0][2], &cube[W][0][1], &cube[W][0][0],
          &cube[O][0][0], &cube[O][1][0], &cube[O][2][0],
          &cube[Y][2][0], &cube[Y][2][1], &cube[Y][2][2] }},

    {Y, { &cube[O][2][0], &cube[O][2][1], &cube[O][2][2],
          &cube[G][2][0], &cube[G][2][1], &cube[G][2][2],
          &cube[R][2][0], &cube[R][2][1], &cube[R][2][2],
          &cube[B][2][0], &cube[B][2][1], &cube[B][2][2] }}
};

std::map<int, std::vector<int*>> InnerRing = {
    { W, { &cube[W][0][0], &cube[W][0][1], &cube[W][0][2], &cube[W][1][2],
           &cube[W][2][2], &cube[W][2][1], &cube[W][2][0], &cube[W][1][0] } },
    { O, { &cube[O][0][0], &cube[O][0][1], &cube[O][0][2], &cube[O][1][2],
           &cube[O][2][2], &cube[O][2][1], &cube[O][2][0], &cube[O][1][0] } },
    { G, { &cube[G][0][0], &cube[G][0][1], &cube[G][0][2], &cube[G][1][2],
           &cube[G][2][2], &cube[G][2][1], &cube[G][2][0], &cube[G][1][0] } },
    { R, { &cube[R][0][0], &cube[R][0][1], &cube[R][0][2], &cube[R][1][2],
           &cube[R][2][2], &cube[R][2][1], &cube[R][2][0], &cube[R][1][0] } },
    { B, { &cube[B][0][0], &cube[B][0][1], &cube[B][0][2], &cube[B][1][2],
           &cube[B][2][2], &cube[B][2][1], &cube[B][2][0], &cube[B][1][0] } },
    { Y, { &cube[Y][0][0], &cube[Y][0][1], &cube[Y][0][2], &cube[Y][1][2],
           &cube[Y][2][2], &cube[Y][2][1], &cube[Y][2][0], &cube[Y][1][0] } }
};

std::vector<int*> Rotate(std::vector<int*> v, int rotation) {
    if (rotation >= 0) {
        for (int i = 0; i < rotation; ++i) {
            int tempInt = *v.back();
            for (int j = static_cast<int>(v.size() - 1); j > 0; --j) {
                *v[j] = *v[j-1];
            }
            *v.front() = tempInt;
        }
        return v;

    } else {
        for (int i = 0; i < abs(rotation); ++i) {
            int tempInt = *v.front();
            for (int j = 0; j < static_cast<int>(v.size()) - 1; ++j) {
                *v[j] = *v[j+1];
            }
            *v.back() = tempInt;
        }
        return v;

    }

    return {};
}

int InputToColor(char input) {
    switch (input) {
        case 'U':
            return W;
        case 'L':
            return O;
        case 'F':
            return G;
        case 'R':
            return R;
        case 'B':
            return B;
        case 'D':
            return Y;
    }
    return {};
}


int main() {

    std::cout << " === Welcome! ===" << std::endl;

    PrintCube(cube);

    do {        

        std::cout << "Type a command: " << std::endl;
        std::cout << "[Q] - quit; [UNDO X] - undoing last X moves; [SCRUMBLE X] - do X random moves; \n"
                     "[SOLVE] - find solution (up to 4 moves); [CHECK] - check whether cube is solvable; \n"
                     "[RESET] - reset cube and remove history;" << std::endl;

        std::string input;     
        std::cin >> input;

        for (int i = 0; i < static_cast<int>(input.size()); ++i) {
            input[i] = std::toupper(input[i]);
        }

        if (input == "Q") {
            return 0;

        } else if (input == "UNDO") {
            std::cout << "Undoing called" << std::endl;


        } else if (input == "SCRAMBLE") {
            std::cout << "Scrambling called" << std::endl;

        } else if (input == "SOLVE") {
            std::cout << "Solving called" << std::endl;

        } else if (input == "CHECK") {
            std::cout << "Checking called" << std::endl;

        } else if (input == "RESET") {
            std::cout << "Resetting called" << std::endl;

        } else {
            
            int Color = -1;        
            bool Clockwise = true;
            int Repeats = 1;

            switch (input[0]) {
                case 'U': case 'L': case 'F': case 'R': case 'B': case 'D':
                    Color = InputToColor(input[0]);
                    break;
                default:
                    std::cout << "Invalid first character!" << std::endl;
                    continue;
            }

            if (input.size() == 2) {
                switch (input[1]) {
                    case '\'':
                        Clockwise = false;
                        break;
                    case '2':
                        Repeats = 2;
                        break;
                    default:
                        std::cout << "Invalid second character!" << std::endl;
                        continue;
                }
            }

            Rotate(InnerRing[Color], Clockwise ? 2*Repeats : -2*Repeats);
            Rotate(OuterRing[Color], Clockwise ? 3*Repeats : -3*Repeats);   
            PrintCube(cube);

        }

    } while(true);
}