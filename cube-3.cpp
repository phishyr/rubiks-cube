#include <algorithm>
#include <cassert>
#include <cctype>
#include <iostream>
#include <map>
#include <random>
#include <sstream>
#include <vector>
#include <string>
#include <array>

enum Color { W, O, G, R, B, Y };

using CubeType = std::array<std::array<std::array<int, 3>, 3>, 6>;

CubeType cube {
     W, W, W,  W, W, W,  W, W, W,                        // white
     O, O, O,  O, O, O,  O, O, O,                        // orange
     G, G, G,  G, G, G,  G, G, G,                        // green
     R, R, R,  R, R, R,  R, R, R,                        // red
     B, B, B,  B, B, B,  B, B, B,                        // blue
     Y, Y, Y,  Y, Y, Y,  Y, Y, Y,                        // yellow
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

void PrintCube(CubeType cube) {

    for (int i = 0; i < 3; ++i) {                                       // white face rows          
        std::cout << "           "; 
        PrintRow(&cube[W][i][0]);                                    // [W] - face; [i] - row (1 of 3); 
        std::cout << "\n";                                              // [0] - element in this row (function takes 0)
    }
    std::cout << "\n";
    
    for (int i = 0; i < 3; ++i) {                                       // through rows
        for (int j = O; j < 5; ++j) {                                   // through orange, green, red and blue face
            PrintRow(&cube[j][i][0]);
        }
        std::cout << "\n";
    }
    std::cout << "\n";    
   
    for (int i = 0; i < 3; ++i) {                                       // yellow face rows          
        std::cout << "           "; 
        PrintRow(&cube[Y][i][0]);                                    // [Y] - face; [i] - row (1 of 3); 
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

template <typename IteratorType>
void Rotate(IteratorType begin, IteratorType end, int rotation) {
   
    assert(rotation > 0);
    for (int i = 0; i < rotation; ++i) {
        auto left = begin;
        for (auto right = left + 1; right != end; ++right, ++left) {
            std::iter_swap(*left, *right);
        }
    }
}

void Rotate(std::vector<int*> v, int rotation) {

    if (rotation >= 0) {
        for (int i = 0; i < rotation; ++i) {
            int tempInt = *v.back();
            for (int j = static_cast<int>(v.size() - 1); j > 0; --j) {
                *v[j] = *v[j-1];
            }
            *v.front() = tempInt;
        }

    } else {
        for (int i = 0; i < abs(rotation); ++i) {
            int tempInt = *v.front();
            for (int j = 0; j < static_cast<int>(v.size()) - 1; ++j) {
                *v[j] = *v[j+1];
            }
            *v.back() = tempInt;
        }

    }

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
    
    std::vector<CubeType> History;
    History.push_back(cube);
    
    std::cout << " === Welcome! ===" << std::endl;

    PrintCube(cube);

    std::cout << "[Q] - quit; [UNDO X] - undoing last X moves; [SCRAMBLE X] - do X random moves; \n"
                 "[SOLVE] - find solution (up to 4 moves); [CHECK] - check whether cube is solvable; \n"
                 "[RESET] - reset cube and remove history;" << std::endl;

    std::cout << "Type a command: " << std::endl;


    do {        

        std::string input; 
        std::getline(std::cin, input);
        std::stringstream ss(input);
        int n = 1;
        ss >> input;
        ss >> n;


        for (int i = 0; i < static_cast<int>(input.size()); ++i) {
            input[i] = std::toupper(input[i]);
        }

        if (input == "Q") {

            return 0;

        } else if (input == "UNDO") {

            std::cout << "Undoing called" << std::endl;
            
            for (int i = 0; i < n; ++i) {
                if (History.size() <= 1) {break;}
                History.pop_back();
            }

            cube = History.back();

            PrintCube(cube);

        } else if (input == "SCRAMBLE") {
            
            std::cout << "Scrambling called" << std::endl;

            std::random_device rd;
            std::mt19937 gen(rd());  
            std::uniform_int_distribution<int> RandomColor(0, 5);
            std::uniform_int_distribution<int> RandomRepeats(1, 2);
            std::bernoulli_distribution RandomClockwise(0.5);

            for (int i = 0; i < n; ++i) {
                
                int rColor = RandomColor(gen);
                bool rClockwise = RandomClockwise(gen);
                int rRepeats = RandomRepeats(gen);
                
                if (rClockwise) {
                    Rotate(InnerRing[rColor].begin(), InnerRing[rColor].end(), 2*rRepeats);
                    Rotate(OuterRing[rColor].begin(), OuterRing[rColor].end(), 3*rRepeats); 
                } else {
                    Rotate(InnerRing[rColor].rbegin(), InnerRing[rColor].rend(), 2*rRepeats);
                    Rotate(OuterRing[rColor].rbegin(), OuterRing[rColor].rend(), 3*rRepeats); 
                }

                History.push_back(cube);

            }

            PrintCube(cube);

        } else if (input == "SOLVE") {
            std::cout << "Solving called" << std::endl;


        } else if (input == "CHECK") {
            std::cout << "Checking called" << std::endl;

        } else if (input == "RESET") {
            std::cout << "Resetting called" << std::endl;
            
            History.erase(History.begin() + 1, History.end());
            cube = History.back();

            PrintCube(cube);

        } else if (input.size() == 1 || input.size() == 2) {

            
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

            if (Clockwise) {
                Rotate(InnerRing[Color].begin(), InnerRing[Color].end(), 2*Repeats);
                Rotate(OuterRing[Color].begin(), OuterRing[Color].end(), 3*Repeats); 
            } else {
                Rotate(InnerRing[Color].rbegin(), InnerRing[Color].rend(), 2*Repeats);
                Rotate(OuterRing[Color].rbegin(), OuterRing[Color].rend(), 3*Repeats); 
            }
                
            History.push_back(cube);

            PrintCube(cube);

        } else {
            std::cout << "Incorrect input, please try again" << std::endl;
        }

    } while(true);
}