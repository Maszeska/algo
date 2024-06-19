#include <iostream>
#include <string>
#define MAX_SIZE 121 // Maximum size for the array


struct Board {
    int nBlue = 0, nRed = 0;
    char** arr = nullptr;
    int** path = nullptr;
    int nInput = 0;
    int boardSize = 0;
    int emptyPlaces = 0;
};


void game(Board *board);
bool arePawnsOk(Board *board);
void takeInput(char* values, Board *board, char& input);
bool redMovesFirst(Board *board);
bool canTakeToAccount(Board *board);
void countRowsAndColumns(Board *board, bool *bOnePos, bool *rOnePos, bool *bTwoPos, bool *rTwoPos);
bool hasPathDFS(Board *board, unsigned int row, unsigned int col, char pawn, bool visited[MAX_SIZE][MAX_SIZE]);
bool hasPath(Board *board, char pawn);
bool hasOtherPath(Board *board, char pawn);
int boardSize(Board *board);
void isBoardCorrect(Board *board);
void pawnsNumber(Board *board);
void isBoardPossible(Board *board);
void isGameOver(Board *board);
void canWinInOneNaive(Board *board, char pawn, bool *dCanWin);
void canWinWithNaive(Board *board);
void canWinInTwoNaive(Board *board, char pawn, bool *dCanWin);
void checkNaive(Board *board, bool *rInOne, bool *bInOne, bool *rInTwo, bool *bInTwo, const bool *rOnePos, const bool *bOnePos, const bool *rTwoPos, const bool *bTwoPos);
void canWinWithPerfect(Board *board);
void checkPerfect(Board *board, bool *rInOne, bool *bInOne, bool *rInTwo, bool *bInTwo, const bool *rOnePos, const bool *bOnePos, const bool *rTwoPos, const bool *bTwoPos);
void canWinInTwoPerfect2(Board *board, char pawn, bool *dCanWin);
void canWinInTwoPerfect(Board *board, char pawn, bool *dCanWin);
void canWinInOnePerfect(Board *board, char pawn, bool *dCanWin);
void initPath(Board *board);
void clearPath(Board *board);
void createBoard(const char *values, Board *board);
void clearBoard(Board *board);
void cleanup(Board *board, char *values);


int main() {
    Board board;
    game(&board);
}


bool redMovesFirst(Board *board) {  // Checks if it is red's turn
    if (board->nRed == board->nBlue) {
        return true;
    } else {
        return false;
    }
}

bool canTakeToAccount(Board *board){    // There is no path and pawns are ok
    if (arePawnsOk(board) && !hasPath(board, 'r') && !hasPath(board, 'b')) {
        return true;
    } else {
        return false;
    }
}

bool arePawnsOk(Board *board) { // Checks if number of pawns is ok
    return (board->nBlue <= board->nRed && board->nBlue + 1 >= board->nRed);
}


void canWinInOnePerfect(Board *board, char pawn, bool *dCanWin) {   // For perfect->player
    int size = board->boardSize;
    int count = 0;
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            if (board->arr[i][j] == '0') {
                board->arr[i][j] = pawn;
                if (hasPath(board, pawn)) {
                    board->arr[i][j] = '0';
                    ++count;
                    if (count == 2) {
                        *dCanWin = true;
                        return;
                    }
                } else {
                    board->arr[i][j] = '0';
                }
            }
        }
    }
}


void canWinInTwoPerfect(Board *board, char pawn, bool *dCanWin){    // For player->perfect->player
    int size = board->boardSize;
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            if (board->arr[i][j] == '0') {
                board->arr[i][j] = pawn;
                if (!hasPath(board, pawn)) {
                    canWinInOnePerfect(board, pawn, dCanWin);
                }
                board->arr[i][j] = '0';
            }
        }
    }
}

void canWinInTwoPerfect2(Board *board, char pawn, bool *dCanWin){   // For perfect->player->perfect->player
    int size = board->boardSize;
    char other = (pawn == 'r') ? 'b' : 'r';
    *dCanWin = true;

    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            if (board->arr[i][j] == '0') {
                board->arr[i][j] = other;
                bool tempCanWin = false;
                canWinInTwoPerfect(board, pawn, &tempCanWin);
                board->arr[i][j] = '0';
                if (!tempCanWin) {
                    *dCanWin = false; // If there is at least one case when player lose, end
                    return;
                }
            }
        }
    }
}

void checkPerfect(Board *board, bool *rInOne, bool *bInOne, bool *rInTwo, bool *bInTwo, // Check all cases for perfect opponent
                  const bool *rOnePos, const bool *bOnePos, const bool *rTwoPos, const bool *bTwoPos) {

    char pawn = redMovesFirst(board) ? 'r' : 'b';
    if (pawn == 'r') {  // Pawn is red
        if (*rOnePos) {
            canWinInOneNaive(board, 'r', rInOne);       // CAN_RED_WIN_IN_1_MOVE_WITH_PERFECT_OPPONENT
        }
        if (*bOnePos && !*rInOne && board->emptyPlaces >=2) {
            canWinInOnePerfect(board, 'b', bInOne);     // CAN_BLUE_WIN_IN_1_MOVE_WITH_PERFECT_OPPONENT
        }
        if (*rTwoPos && !*bInOne && board->emptyPlaces >=3) {
            canWinInTwoPerfect(board, 'r', rInTwo);     // CAN_RED_WIN_IN_2_MOVES_WITH_PERFECT_OPPONENT
        }
        if (*bTwoPos && !*rInTwo && !*rInOne && board->emptyPlaces >=4) {
            canWinInTwoPerfect2(board, 'b', bInTwo);    // CAN_BLUE_WIN_IN_2_MOVES_WITH_PERFECT_OPPONENT
        }
    } else { // Pawn is blue
        if (*bOnePos) {
            canWinInOneNaive(board, 'b', bInOne);       // CAN_BLUE_WIN_IN_1_MOVE_WITH_PERFECT_OPPONENT
        }
        if (*rOnePos && !*bInOne && board->emptyPlaces >=2) {
            canWinInOnePerfect(board, 'r', rInOne);     // CAN_RED_WIN_IN_1_MOVE_WITH_PERFECT_OPPONENT
        }
        if (*bTwoPos && !*rInOne && board->emptyPlaces >=3) {
            canWinInTwoPerfect(board, 'b', bInTwo);     // CAN_BLUE_WIN_IN_2_MOVES_WITH_PERFECT_OPPONENT
        }
        if (*rTwoPos && !*bInOne && !*bInTwo && board->emptyPlaces >=4) {
            canWinInTwoPerfect2(board, 'r', rInTwo);    // CAN_RED_WIN_IN_2_MOVES_WITH_PERFECT_OPPONENT
        }
    }
}

void canWinWithPerfect(Board *board) {
    if (canTakeToAccount(board)) {
        bool rInOne, bInOne, rInTwo, bInTwo, rOnePos, bOnePos, rTwoPos, bTwoPos;
        rInOne = bInOne = rInTwo = bInTwo = false;
        rOnePos = bOnePos = rTwoPos = bTwoPos = true;

        countRowsAndColumns(board, &bOnePos, &rOnePos, &bTwoPos, &rTwoPos);

        checkPerfect(board, &rInOne, &bInOne, &rInTwo, &bInTwo, &rOnePos, &bOnePos, &rTwoPos, &bTwoPos);

        // CAN_RED_WIN_IN_1_MOVE_WITH_PERFECT_OPPONENT
        if (rInOne) {
            std::cout << "YES" << std::endl;
        } else {
            std::cout << "NO" << std::endl;
        }

        // CAN_BLUE_WIN_IN_1_MOVE_WITH_PERFECT_OPPONENT
        if (bInOne) {
            std::cout << "YES" << std::endl;
        } else {
            std::cout << "NO" << std::endl;
        }

        // CAN_RED_WIN_IN_2_MOVES_WITH_PERFECT_OPPONENT
        if (rInTwo) {
            std::cout << "YES" << std::endl;
        } else {
            std::cout << "NO" << std::endl;
        }

        // CAN_BLUE_WIN_IN_2_MOVES_WITH_PERFECT_OPPONENT
        if (bInTwo) {
            std::cout << "YES" << std::endl;
        } else {
            std::cout << "NO" << std::endl;
        }
    } else {
        for (int i = 0; i < 4; ++i) {
            std::cout << "NO" << std::endl;
        }
    }
    std::cout << std::endl;
}

void checkNaive(Board *board, bool *rInOne, bool *bInOne, bool *rInTwo, bool *bInTwo,   // Check all cases for naive opponent
                const bool *rOnePos, const bool *bOnePos, const bool *rTwoPos, const bool *bTwoPos) {

    char pawn = redMovesFirst(board) ? 'r' : 'b';

    // CAN_RED_WIN_IN_1_MOVE_WITH_NAIVE_OPPONENT
    if ( *rOnePos && (pawn == 'r' || (pawn == 'b' && board->emptyPlaces >=2))) {
        canWinInOneNaive(board, 'r', rInOne);
    }
    // CAN_BLUE_WIN_IN_1_MOVE_WITH_NAIVE_OPPONENT
    if (*bOnePos && (pawn == 'b' || (pawn == 'r' && board->emptyPlaces >=2))) {
        canWinInOneNaive(board, 'b', bInOne);
    }
    // CAN_RED_WIN_IN_2_MOVES_WITH_NAIVE_OPPONENT
    if ( *rTwoPos && ((pawn == 'r' && board->emptyPlaces >=3) || (pawn == 'b' && board->emptyPlaces >=4))) {
        canWinInTwoNaive(board, 'r', rInTwo);
    }
    // CAN_BLUE_WIN_IN_2_MOVES_WITH_NAIVE_OPPONENT
    if (*bTwoPos && ((pawn == 'b' && board->emptyPlaces >=3) || (pawn == 'r' && board->emptyPlaces >=4))) {
        canWinInTwoNaive(board, 'b', bInTwo);
    }
}

void canWinInOneNaive(Board *board, char pawn, bool *dCanWin){
    int size = board->boardSize;
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            if (board->arr[i][j] == '0') {
                board->arr[i][j] = pawn;
                if (hasPath(board, pawn)) {
                    board->arr[i][j] = '0';
                    *dCanWin = true;
                    return;
                }
                board->arr[i][j] = '0';
            }
        }
    }
}

void canWinInTwoNaive(Board *board, char pawn, bool *dCanWin){
    int size = board->boardSize;
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            if (board->arr[i][j] == '0') {
                board->arr[i][j] = pawn;
                if (!hasPath(board, pawn)) {
                    canWinInOneNaive(board, pawn, dCanWin);
                }
                board->arr[i][j] = '0';
            }
        }
    }
}

void countRowsAndColumns(Board *board, bool *bOnePos, bool *rOnePos, bool *bTwoPos, bool *rTwoPos) {
    int size = board->boardSize;
    bool hasBlue = false; bool hasRed = false;
    int rowsWithoutBlue = 0; int colWithoutRed = 0;

    // Count rows without 'b'
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            if (board->arr[i][j] == 'b') {
                hasBlue = true;
                break;
            }
        }
        if (!hasBlue) {
            rowsWithoutBlue++;
        }
    }
    // Count columns without 'r'
    for (int j = 0; j < size; ++j) {
        for (int i = 0; i < size; ++i) {
            if (board->arr[i][j] == 'r') {
                hasRed = true;
                break;
            }
        }
        if (!hasRed) {
            colWithoutRed++;
        }
    }

    if (rowsWithoutBlue > 2) {
        *bOnePos = *bTwoPos = false;
    } else if(rowsWithoutBlue == 2 ) {
        *bOnePos = false;
    }
    if ( colWithoutRed > 2) {
        *rOnePos = *rTwoPos = false;
    } else if(colWithoutRed == 2 ) {
        *rOnePos = false;
    }
}

void canWinWithNaive(Board *board) {
    if (canTakeToAccount(board)) {
        bool rInOne, bInOne, rInTwo, bInTwo, rOnePos, bOnePos, rTwoPos, bTwoPos;
        rInOne = bInOne = rInTwo = bInTwo = false;
        rOnePos = bOnePos = rTwoPos = bTwoPos = true;
        countRowsAndColumns(board, &bOnePos, &rOnePos, &bTwoPos, &rTwoPos);

        checkNaive(board, &rInOne, &bInOne, &rInTwo, &bInTwo, &rOnePos, &bOnePos, &rTwoPos, &bTwoPos);

        // CAN_RED_WIN_IN_1_MOVE_WITH_NAIVE_OPPONENT
        if (rInOne) {
            std::cout << "YES" << std::endl;
        } else {
            std::cout << "NO" << std::endl;
        }

        // CAN_BLUE_WIN_IN_1_MOVE_WITH_NAIVE_OPPONENT
        if (bInOne) {
            std::cout << "YES" << std::endl;
        } else {
            std::cout << "NO" << std::endl;
        }

        // CAN_RED_WIN_IN_2_MOVES_WITH_NAIVE_OPPONENT
        if (rInTwo) {
            std::cout << "YES" << std::endl;
        } else {
            std::cout << "NO" << std::endl;
        }

        // CAN_BLUE_WIN_IN_2_MOVES_WITH_NAIVE_OPPONENT
        if (bInTwo) {
            std::cout << "YES" << std::endl;
        } else {
            std::cout << "NO" << std::endl;
        }
    } else {
        for (int i = 0; i < 4; ++i) {
            std::cout << "NO" << std::endl;
        }
    }
    std::cout << std::endl;

}

bool hasPathDFS(Board *board, unsigned int row, unsigned int col, char pawn,bool visited[MAX_SIZE][MAX_SIZE]) {
    unsigned int size = board->boardSize;

    // Mark the current cell as visited and part of the path
    visited[row][col] = true;
    board->path[row][col] = 1;

    int direction[6][2] = {{-1, 0}, {1, 0}, {0, -1},
                           {0, 1}, {-1, -1}, {1, 1}};

    // If the current cell is in the last row or column based on pawn color, return true
    if ((pawn == 'b' && row == size - 1) || (pawn == 'r' && col == size - 1))
        return true;

    for (auto & d : direction) {
        unsigned int newRow = row + d[0];
        unsigned int newCol = col + d[1];
        if (newRow < size && newCol < size &&
            board->arr[newRow][newCol] == pawn && !visited[newRow][newCol]) {
            if (hasPathDFS(board, newRow, newCol, pawn, visited))
                return true;
        }
    }
    // If no path found, mark the current cell as not part of the path
    board->path[row][col] = 0;
    return false;
}


bool hasPath(Board *board, char pawn) {
    int size = board->boardSize;
    bool visited[MAX_SIZE][MAX_SIZE] = {false};

    if (pawn == 'b') {
        // Check blue pawns connecting first and last rows
        for (int j = 0; j < size; ++j) {
            if (board->arr[0][j] == 'b' && !visited[0][j]) {
                if (hasPathDFS(board, 0, j, 'b', visited)) {
                    return true;
                }
            }
        }
    } else if (pawn == 'r') {
        // Check red pawns connecting first and last columns
        for (int i = 0; i < size; ++i) {
            if (board->arr[i][0] == 'r' && !visited[i][0]) {
                if (hasPathDFS(board,i, 0, 'r', visited)) {
                    return true;
                }
            }
        }
    }
    return false; // No path found
}

bool hasOtherPath(Board *board, char pawn) {
    int size = board->boardSize;
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            if (board->path[i][j] == 1) {
                board->arr[i][j] = '0';
                if (!hasPath(board, pawn)) {
                    return false;
                }
                board->arr[i][j] = pawn;
            }
        }
    }
    return true;
}

void isBoardPossible(Board *board) {
    bool isPossible = false;
    if (arePawnsOk(board)) {
        if (hasPath(board, 'r')) {
            if (board->nBlue < board->nRed) {
                if (!hasOtherPath(board, 'r')) {
                    isPossible = true;
                }
            }
        } else if (hasPath(board, 'b')) {
            if (board->nBlue == board->nRed) {
                if (!hasOtherPath( board, 'b')) {
                    isPossible = true;
                }
            }
        }
        else {  // There is no path and pawns are ok
            isPossible = true;
        }
    }
    if (isPossible) {
        std::cout << "YES" << std::endl;
    } else {
        std::cout << "NO" << std::endl;
    }
}

void isGameOver(Board *board) {
    bool isGameOver = false;
    if (arePawnsOk(board)) {
        int size = board->boardSize;
        if (size <= board->nBlue || size <= board->nRed) {
            if (hasPath(board, 'b')) {
                std::cout << "YES BLUE" << std::endl;
                isGameOver = true;
            } else if (hasPath(board, 'r')) {
                std::cout << "YES RED" << std::endl;
                isGameOver = true;
            }
        }
    }
    if (!isGameOver) {
        std::cout << "NO" << std::endl;
    }
}

void isBoardCorrect(Board *board){
    if (arePawnsOk(board)) {
        std::cout << "YES" << std::endl;
    } else {
        std::cout << "NO" << std::endl;
    }
}

void pawnsNumber(Board *board) {
    std::cout << board->nBlue + board->nRed << std::endl;
}

int boardSize(Board *board) {
    return sqrt(board->nInput);
}

void takeInput(char* values, Board *board, char& input) {
    char value;
    if (input == '<') {      // If input is different from '<' it skips
        std::cin >> value;
        if (value == '>') { // There is nothing (the place is empty)
            value = '0';
            board->emptyPlaces ++;
        } else if (value == 'b' || value == 'r') {  //There is a pawn
            if (value == 'b') {
                board->nBlue += 1;
            } else {
                board->nRed += 1;
            }
            std::cin >> input;  // Getting rid of '>'
        }
        values[board->nInput] = value;
        board->nInput++;
    }
}

void initPath(Board *board) {
    int size = board->boardSize;
    board->path = new int*[size];
    for (int i = 0; i < size; ++i) {
        board->path[i] = new int[size];
        for (int j = 0; j < size; ++j) {
            board->path[i][j] = 0;
        }
    }
}

void clearPath(Board *board) {
    if (board->path != nullptr) {
        int size = board->boardSize;
        for (int i = 0; i < size; ++i) {
            delete[] board->path[i];
        }
        delete[] board->path;
        board->path = nullptr;
    }
}

void createBoard(const char *values, Board *board) {
    int size = board->boardSize;
    board->arr = new char*[size];
    for (int i = 0; i < size; ++i) {
        board->arr[i] = new char[size];
    }
    int index = 0;
    for (int sum = 0; sum < size * 2 - 1; ++sum) {
        for (int i = fmin(sum, size - 1); i >= 0 && sum - i < size; --i) {
            board->arr[i][sum - i] = values[index++];
        }
    }
}

void clearBoard(Board *board) {
    if (board->arr != nullptr) {
        int size = board->boardSize;
        for (int i = 0; i < size; ++i) {
            delete[] board->arr[i];
        }
        delete[] board->arr;
    }
}

void cleanup(Board *board, char *values) {
    board->nBlue = 0;
    board->nRed = 0;
    for (int i = 0; i < board->nInput; ++i) {
        values[i] = '0';
    }
    board->nInput = 0;
    board->boardSize = 0;
    board->emptyPlaces = 0;
}

void game(Board *board) {
    char input;
    char* values = new char[MAX_SIZE];

    while (std::cin >> input) {
        if (input == '-' || input == '<' || input == '>') {   // Board input
            takeInput(values, board, input);
        } else {    // It is a function
            board->boardSize = boardSize(board);
            std::string function;
            std::cin >> function;

            if (function == "OARD_SIZE") {
                std::cout << boardSize(board) << std::endl;
            } else if (function == "AWNS_NUMBER") {
                pawnsNumber(board);
            } else if (function == "S_BOARD_CORRECT") {
                isBoardCorrect(board);
            } else {
                createBoard(values, board);
                initPath(board);
                if (function =="S_GAME_OVER") {
                    isGameOver(board);
                } else if (function == "S_BOARD_POSSIBLE"){
                    isBoardPossible(board);
                } else if (function == "AN_RED_WIN_IN_1_MOVE_WITH_NAIVE_OPPONENT") {
                    for (int i = 0; i < 3; ++i) {
                        std::cin >> function;   // For 3 other functions
                    }
                    canWinWithNaive(board);
                } else if (function == "AN_RED_WIN_IN_1_MOVE_WITH_PERFECT_OPPONENT") {
                    for (int i = 0; i < 3; ++i) {
                        std::cin >> function;   // For 3 other functions
                    }
                    canWinWithPerfect(board);
                }
                clearPath(board);
                clearBoard(board);
            }
            cleanup(board, values);
        }
    }
    delete[] values;
}
