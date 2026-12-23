#include <algorithm>
#include <array>
#include <cassert>
#include <cctype>
#include <iostream>
#include <map>
#include <random>
#include <sstream>
#include <string>
#include <vector>

const int MaxSolutionDepth = 4;

enum Color { W, O, G, R, B, Y };
enum Direction : bool { CCW, CW };

using CubeType = std::array<std::array<std::array<int, 3>, 3>, 6>;

const CubeType SolvedCube {
    W, W, W,  W, W, W,  W, W, W,                        // white
    O, O, O,  O, O, O,  O, O, O,                        // orange
    G, G, G,  G, G, G,  G, G, G,                        // green
    R, R, R,  R, R, R,  R, R, R,                        // red
    B, B, B,  B, B, B,  B, B, B,                        // blue
    Y, Y, Y,  Y, Y, Y,  Y, Y, Y,                        // yellow
};

CubeType cube = SolvedCube;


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

void PrintRow(std::array<int, 3> Row) {
    std::cout << "  ";
    for (int i = 0; i < 3; ++i) {
        PrintSquare(Row[i]);
    }
}

void PrintCube(CubeType cube) {

    for (int i = 0; i < 3; ++i) {                                       // white face rows
        std::cout << "           ";
        PrintRow(cube[W][i]);                                           // [W] - face; [i] - row (1 of 3);                                                                        
        std::cout << "\n";                                              
    }
    std::cout << "\n";

    for (int i = 0; i < 3; ++i) {                                       // through rows
        for (int j = O; j < 5; ++j) {                                   // through orange, green, red and blue face
            PrintRow(cube[j][i]);
        }
        std::cout << "\n";
    }
    std::cout << "\n";

    for (int i = 0; i < 3; ++i) {                                       // yellow face rows
        std::cout << "           ";
        PrintRow(cube[Y][i]);                                           // [Y] - face; [i] - row (1 of 3);
        std::cout << "\n";
    }
    std::cout << "\n";

}

std::map<int, std::vector<int*>> OuterRings = { 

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

std::map<int, std::vector<int*>> InnerRings = {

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
void Rotate(IteratorType begin, IteratorType end, int repeats) {

    assert(repeats > 0);
    for (int i = 0; i < repeats; ++i) {
        auto left = begin;
        for (auto right = std::next(left); right != end; ++right, ++left) {
            std::iter_swap(*left, *right);
        }
    }
}

struct Rotation {
    bool Clockwise = true;
    Color Color = static_cast<enum Color>(-1);
    int Repeats = 1;
};

void Rotate(Rotation r) {
    if (r.Clockwise) { 
        Rotate(InnerRings[r.Color].begin(), InnerRings[r.Color].end(), 2*r.Repeats);
        Rotate(OuterRings[r.Color].begin(), OuterRings[r.Color].end(), 3*r.Repeats);
    } else {
        Rotate(InnerRings[r.Color].rbegin(), InnerRings[r.Color].rend(), 2*r.Repeats);
        Rotate(OuterRings[r.Color].rbegin(), OuterRings[r.Color].rend(), 3*r.Repeats);
    }
}

char ColorToOutput(Color color) {
    switch (color) {
        case W:
            return 'U';
        case O:
            return 'L';
        case G:
            return 'F';
        case R:
            return 'R';
        case B:
            return 'B';
        case Y:
            return 'D';
    }
    return {};
}

Color InputToColor(char input) { 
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
    assert(false);
    return {};
}

void StructToOutput(Rotation s) {
    std::cout << ColorToOutput(s.Color);
    if (s.Clockwise == CCW) {
        std::cout << '\'';
    } else if (s.Repeats == 2) {
        std::cout << '2';
    }
    std::cout << ' ';
}

bool Solve(std::vector<Rotation> PossibleRotations, std::vector<Rotation>* Solution, int Depth) {

    if (Depth == 0) { return false; }

    CubeType BackUp = cube;

    for (int i = 0; i < 18; ++i) {

        Rotate(PossibleRotations[i]);

        if (cube == SolvedCube) {
            Solution->push_back(PossibleRotations[i]);
            cube = BackUp;
            return true;           
        }
                
        if (Solve(PossibleRotations, Solution, Depth-1)) {
            Solution->push_back(PossibleRotations[i]);
            cube = BackUp;
            return true;
        }

        cube = BackUp;
    }

    return false;

}



int main() {

    std::vector<CubeType> History;
    History.push_back(cube);

    std::cout << " === Welcome! ===" << std::endl;

    PrintCube(cube);

    std::cout << "[Q] - quit; [UNDO X] - undo last X moves;"
                 "[SCRAMBLE X] - do X random moves; \n"
                 "[SOLVE] - find solution (up to 4 moves);"
                 "[RESET] - reset cube and remove history; \n";

    std::cout << "Type a command: " << std::endl;


    while(true) {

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

            for (int i = 0; i < n; ++i) {
                if (History.size() <= 1) {break;}
                History.pop_back();
            }

            cube = History.back();

        } else if (input == "SCRAMBLE") {

            static std::random_device rd;
            static std::mt19937 gen(rd());
            static std::uniform_int_distribution<int> RandomColor(0, 5);
            static std::uniform_int_distribution<int> RandomRepeats(1, 2);
            static std::bernoulli_distribution RandomClockwise(0.5);

            for (int i = 0; i < n; ++i) {

                Rotation const Scramble = {
                    RandomClockwise(gen),
                    static_cast<enum Color>(RandomColor(gen)),
                    RandomRepeats(gen)
                };
                
                Rotate(Scramble);

                History.push_back(cube);

            }

        } else if (input == "SOLVE") {
            std::cout << "Solving called" << std::endl;

            static const std::vector<Rotation> PossibleRotations = {
                { CW, W, 2 }, { CW, W, 1 }, { CCW, W, 1 },
                { CW, O, 2 }, { CW, O, 1 }, { CCW, O, 1 },
                { CW, G, 2 }, { CW, G, 1 }, { CCW, G, 1 },
                { CW, R, 2 }, { CW, R, 1 }, { CCW, R, 1 },
                { CW, B, 2 }, { CW, B, 1 }, { CCW, B, 1 },
                { CW, Y, 2 }, { CW, Y, 1 }, { CCW, Y, 1 }
            };


            std::vector<Rotation> Solution;

            bool notFound = true;

            for (int i = 1; i <= MaxSolutionDepth; ++i) {
                if (Solve(PossibleRotations, &Solution, i)) {
                    notFound = false;
                    std::cout << "Cube can be solved using: ";
                    for (auto it = Solution.rbegin(); it != Solution.rend(); ++it) {
                        StructToOutput(*it);
                    }
                    std::cout << '\n';
                    break;
                }
            }
            if (notFound) { std::cout << "Solution was not found :(" << std::endl; }

        } else if (input == "RESET") {
            std::cout << "Resetting called" << std::endl;

            History.erase(History.begin() + 1, History.end());
            cube = History.back();

        } else if (input.size() == 1 || input.size() == 2) {

            Rotation Formula = {
                .Clockwise = true,
                .Color = static_cast<enum Color>(-1),
                .Repeats = 1
            };

            switch (input[0]) {
                case 'U': 
                case 'L': 
                case 'F': 
                case 'R': 
                case 'B': 
                case 'D':
                    Formula.Color = InputToColor(input[0]);
                    break;
                default:
                    std::cout << "Invalid first character!" << std::endl;
                    continue;
            }

            if (input.size() == 2) {
                switch (input[1]) {
                    case '\'':
                        Formula.Clockwise = false; break;
                    case '2':
                        Formula.Repeats = 2; break;
                    default:
                        std::cout << "Invalid second character!" << std::endl;
                        continue;
                }
            }

            Rotate(Formula);

            History.push_back(cube);

        } else {
            std::cout << "Incorrect input, please try again" << std::endl;
            continue;
        }

        PrintCube(cube);

    }
}