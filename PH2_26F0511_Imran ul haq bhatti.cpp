// PH2_26F0511_Imran_ul_haq_bhatti.cpp
// Name: Imran-ul-haq Bhatti        Roll No: 26F-0511
// Circuit Cascade - Phase 2: the whole game inside main().
// Rules followed: only main(), no global variables (constants only), no files.
#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<cstring>
#include<iomanip>
#include<cstdlib>
#include<ctime>
using namespace std;

// ============================================================================
//  CIRCUIT CASCADE  -  STARTER DATA (constants and tables only, no logic)
//  Paste this above main(). Do not change the values.
// ============================================================================

// ---------- Board ----------
const int ROWS = 8;
const int COLS = 8;
const int CELLS = ROWS * COLS;          // 64

// ---------- Tile types ----------
const int STRAIGHT = 0;
const int CORNER = 1;
const int TEE = 2;                 // T-junction
const int CROSS = 3;
const int SOURCE = 4;                 // fixed
const int BATTERY = 5;                 // fixed
const int TILE_TYPES = 6;
const char TILE_CODE[TILE_TYPES] = { 'I', 'L', 'T', 'X', 'S', 'B' };

// ---------- Directions ----------
const int DIRS = 4;
const int UP = 0, RIGHT = 1, DOWN = 2, LEFT = 3;
const int ROW_STEP[DIRS] = { -1, 0, 1, 0 };
const int COL_STEP[DIRS] = { 0, 1, 0, -1 };
const char DIR_LETTER[DIRS] = { 'U', 'R', 'D', 'L' };

// Open sides of each tile at rotation 0, in the order UP, RIGHT, DOWN, LEFT.
// A tile with rotation rot is open toward dir when BASE_OPEN[type][(dir - rot + 4) % 4] is true.
const bool BASE_OPEN[TILE_TYPES][DIRS] = {
    { true,  false, true,  false },   // STRAIGHT (rotation 0 = vertical)
    { true,  true,  false, false },   // CORNER   (rotation 0 = up and right)
    { true,  true,  true,  false },   // TEE      (rotation 0 = closed on the left)
    { true,  true,  true,  true },   // CROSS
    { true,  true,  true,  true },   // SOURCE
    { true,  true,  true,  true }    // BATTERY
};

// ---------- Random tiles: chance out of 100 for STRAIGHT, CORNER, TEE, CROSS ----------
const int GEN_WEIGHT[4] = { 30, 35, 25, 10 };

// ---------- Rules ----------
const int MAX_STAGES = 10;         // at most 10 cascade stages after one move
const int MAX_MULTIPLIER = 3;          // stage multiplier: 1, 2, then 3 at most
const int POINTS_PER_TILE = 10;
const int POINTS_BATTERY = 100;
const int BONUS_PER_MOVE = 10;         // victory bonus for each move left
const int START_TRIES = 500;        // attempts to build a start board with no circuit

// ---------- Levels ----------
const int LEVELS = 3;
const char LEVEL_NAME[LEVELS][20] = { "First Spark", "Twin Cells", "Power Grid" };
const int LEVEL_MOVES[LEVELS] = { 25, 22, 20 };
const int LEVEL_TARGET[LEVELS] = { 400, 1000, 1800 };
const int LEVEL_HINTS[LEVELS] = { 3, 3, 2 };
// '?' = random tile, 'S' = source, 'B' = battery
const char LEVEL_LAYOUT[LEVELS][ROWS][COLS + 1] = {
    { "????????", "????????", "????????", "S??????B", "????????", "????????", "????????", "????????" },
    { "???????B", "????????", "????????", "????????", "S???????", "????????", "????????", "???????B" },
    { "B??????B", "????????", "????????", "???S????", "????????", "????????", "????????", "???B????" }
};

// ---------- High scores ----------
const int MAX_SCORES = 5;
const int NAME_SIZE = 21;              // 20 characters + '\0'

// ---------- Text input ----------
const int LINE_SIZE = 200;
const int MAX_TOKENS = 6;
const int TOKEN_SIZE = 20;

// ---------- Test boards (for testing only) ----------
// Set DEV_TEST to 1, 2, 3 or 4 to start every level with test board V1 to V4
// instead of random tiles. Set it back to 0 before you submit.
// Each cell is 2 characters: the tile code, then its rotation (0 to 3).
const int DEV_TEST = 0;
const char TEST_BOARD[4][ROWS][2 * COLS + 1] = {
    { // V1
        "I0I2I2L1T0T1L3X2",
        "T3L2I0L3L3L1T1L1",
        "I1L1I2T1L3X2T2L3",
        "S0I1I1I0I1I1I1B0",
        "L1L1T2X3L2X3L1L2",
        "T0L0I0I0L1T0X1L1",
        "I0L0I2L1L0I0I0I0",
        "L2I1X1T0L0L1I0L0" },
    { // V2
        "I0I2I2L1T0T1L3X2",
        "T3L2I0L3L3L1T1L1",
        "I1L1I2I1L3X2T2L3",
        "S0I1I1I0I1I1I1B0",
        "L1L1T2X3L2X3L1L2",
        "T0L0I0I0L1T0X1L1",
        "I0L0I2L1L0I0I0I0",
        "L2I1X1T0L0L1I0L0" },
    { // V3
        "L3T3L3L3I1L3B0L1",
        "I3X3T1X3L1I2I0X3",
        "I3X3L0I1L3I1I0L3",
        "S0I1I1I0I1I1T2T3",
        "I3T1T3L0L1T2I0X1",
        "I1L0T3L2T0I1I0I0",
        "I1L2L1T0I2I3I0X1",
        "T1T1I0T3L2I0B0L1" },
    { // V4
        "T0L3T0I3L2T1I3B0",
        "L2I3I2L3L2L1T2T2",
        "I3X1L3I0L1I2T2X1",
        "L3L3I2L1I3L0I3L0",
        "S0I1L1T1I0L1I2L3",
        "L1T2I0I2L2I1X1L2",
        "L3I1L3L2L0L3L1L3",
        "T1X2T3T3I1L3L1L2" }
};


int main() {
    srand((unsigned)time(0));

    // ---------- all variables live inside main ----------
    int type[ROWS][COLS] = {};          // tile type of every cell
    int rot[ROWS][COLS] = {};           // rotation 0..3
    bool lit[ROWS][COLS] = {};          // true = tile is connected to a source

    char line[LINE_SIZE] = "";          // one line of keyboard input
    char tokens[MAX_TOKENS][TOKEN_SIZE] = {};
    char cmd[TOKEN_SIZE] = "";

    char name[LINE_SIZE] = "";
    bool validName;

    char inputMenu[LINE_SIZE] = "";
    int menuChoice;
    bool validMenu, isNumber;

    char inputGame[LINE_SIZE] = "";
    int gameChoice;
    bool validGame, aNumber;

    // scores of this session (kept in memory only)
    char scoreName[MAX_SCORES][NAME_SIZE] = {};
    int scoreVal[MAX_SCORES] = {}, scoreLvl[MAX_SCORES] = {};
    int scoreCount = 0;

    const int CH = ROWS * 3, CW = 8 + COLS * 7 + 4;     // drawing canvas size
    char canvas[CH][CW + 1] = {};

    cout << "==============================================================" << endl;
    cout << "    \033[93mC I R C U I T   C A S C A D E\033[0m" << endl;
    cout << "    Connect the source to the batteries.Trigger cascades." << endl;
    cout << "==============================================================" << endl;

    // ---------- player name (D1) ----------
    do {
        validName = true;
        bool hasLetter = false;
        cout << "Enter your name: ";
        cin.getline(name, LINE_SIZE);
        // DUPLICATE 4 of 5: end of input check (quiet end)
        if (cin.eof() && name[0] == '\0') {
            return 0;
        }
        if (cin.fail() && !cin.eof()) {          // line too long: throw the rest away
            cin.clear();
            cin.ignore(10000, '\n');
        }
        // DUPLICATE 5 of 5: remove the spaces at both ends
        {
            int st = 0, en = (int)strlen(name);
            while (name[st] == ' ') {
                st++;
            }
            while (en > st && name[en - 1] == ' ') {
                en--;
            }
            for (int i = 0; i < en - st; i++) {
                name[i] = name[st + i];
            }
            name[en - st] = '\0';
        }
        if (strlen(name) < 1 || strlen(name) > 20) {
            validName = false;
        }
        for (int i = 0; i < (int)strlen(name); i++) {
            if ((name[i] >= 'A' && name[i] <= 'Z') || (name[i] >= 'a' && name[i] <= 'z')) {
                hasLetter = true;
            }
            else if (!((name[i] >= '0' && name[i] <= '9') || name[i] == ' ')) {
                validName = false;
            }
        }
        if (!hasLetter) {
            validName = false;
        }
        if (!validName) {
            cout << "Invalid name. Use 1 to 20 letters, digits or spaces, with at least one letter." << endl;
        }
    } while (!validName);
    cout << "Welcome, " << name << "!" << endl << endl;

    // ---------- main menu (D1) ----------
    do {
        cout << "MAIN MENU" << endl;
        cout << "  1  Play a level" << endl;
        cout << "  2  How to play" << endl;
        cout << "  3  High scores" << endl;
        cout << "  0  Exit" << endl;
        // DUPLICATE 3 of 5: read and check a menu choice (main menu copy)
        do {
            validMenu = false;
            isNumber = false;
            cout << "Choice: ";
            cin.getline(inputMenu, LINE_SIZE);
            // DUPLICATE 4 of 5: end of input check (quiet end)
            if (cin.eof() && inputMenu[0] == '\0') {
                return 0;
            }
            if (cin.fail() && !cin.eof()) {          // line too long: throw the rest away
                cin.clear();
                cin.ignore(10000, '\n');
            }
            // DUPLICATE 5 of 5: remove the spaces at both ends
            int len = (int)strlen(inputMenu);
            int st = 0;
            while (st < len && inputMenu[st] == ' ') {
                st++;
            }
            while (len > st && inputMenu[len - 1] == ' ') {
                len--;
            }
            for (int i = 0; i < len - st; i++) {
                inputMenu[i] = inputMenu[st + i];
            }
            len = len - st;
            inputMenu[len] = '\0';
            if (len == 0) {
                cout << "Please type a number." << endl;
                continue;
            }
            isNumber = true;                         // are all characters digits?
            for (int i = 0; i < len; i++) {
                if (!(inputMenu[i] >= '0' && inputMenu[i] <= '9')) {
                    isNumber = false;
                    break;
                }
            }
            if (!isNumber) {
                cout << "  Please type a number." << endl;
                continue;
            }
            if (len == 1 && inputMenu[0] >= '0' && inputMenu[0] <= '3') {
                validMenu = true;
            }
            else {
                cout << "  Please choose a number from 0 to 3." << endl;
            }
        } while (!validMenu);
        menuChoice = (inputMenu[0] - '0');
        // ---------- menu choice (D1) ----------
        switch (menuChoice) {
        case 1: {
            cout << "\nCHOOSE A LEVEL" << endl;
            cout << "  1  First Spark   moves 25   target  400   hints 3" << endl;
            cout << "  2  Twin Cells    moves 22   target 1000   hints 3" << endl;
            cout << "  3  Power Grid    moves 20   target 1800   hints 2" << endl;
            cout << "  0  Back" << endl;

            // DUPLICATE 3 of 5: read and check a menu choice (level menu copy)
            do {
                validGame = false;
                aNumber = false;
                cout << "Choice: ";
                cin.getline(inputGame, LINE_SIZE);
                // DUPLICATE 4 of 5: end of input check (quiet end)
                if (cin.eof() && inputGame[0] == '\0') {
                    return 0;
                }
                if (cin.fail() && !cin.eof()) {          // line too long: throw the rest away
                    cin.clear();
                    cin.ignore(10000, '\n');
                }
                // DUPLICATE 5 of 5: remove the spaces at both ends
                int len = (int)strlen(inputGame);
                int st = 0;
                while (st < len && inputGame[st] == ' ') {
                    st++;
                }
                while (len > st && inputGame[len - 1] == ' ') {
                    len--;
                }
                for (int i = 0; i < len - st; i++) {
                    inputGame[i] = inputGame[st + i];
                }
                len = len - st;
                inputGame[len] = '\0';
                if (len == 0) {
                    cout << "Please type a number." << endl;
                    continue;
                }
                aNumber = true;
                for (int i = 0; i < len; i++) {
                    if (!(inputGame[i] >= '0' && inputGame[i] <= '9')) {
                        aNumber = false;
                        break;
                    }
                }
                if (!aNumber) {
                    cout << "  Please type a number." << endl;
                    continue;
                }
                if (len == 1 && inputGame[0] >= '0' && inputGame[0] <= '3') {
                    validGame = true;
                }
                else {
                    cout << "  Please choose a number from 0 to 3." << endl;
                }
            } while (!validGame);
            gameChoice = (int)(inputGame[0] - '0');
            if (gameChoice == 0) {
                break;                                // Back to the main menu
            }

            // ---------- level set-up (D2) ----------
            int level = gameChoice - 1;
            int movesLeft = LEVEL_MOVES[level];
            int hintsLeft = LEVEL_HINTS[level];
            int score = 0;
            int attempts = 0;                // attempts to build the start board
            bool boardReady = false;
            bool moved = false;              // true right after the player used a move
            bool quitLevel = false;
            bool won = false;
            bool inTable = false;            // did the score enter the high-score table?
            int bonus = 0, scoreBeforeBonus = 0;
            int bestStage = 0;               // most points scored by one cascade stage
            int cascades = 0;                // stages after the first one in a move
            int batteries = 0;
            int msgKind = 0, m1 = 0, m2 = 0, m3 = 0, m4 = 0;   // message line (numbers only)
            bool noCircuit = false;          // the last move made no circuit

            // ---------- game loop (D2 to D7) ----------
            while (true) {
                // ---- build the start board (D2): random tiles, no circuit ----
                if (!boardReady) {
                    attempts++;
                    for (int r = 0; r < ROWS; r++) {
                        for (int c = 0; c < COLS; c++) {
                            char ch = LEVEL_LAYOUT[level][r][c];
                            if (DEV_TEST >= 1 && DEV_TEST <= 4) {
                                int tb = DEV_TEST - 1;
                                if (tb < 0 || tb > 3) {                  // keeps the index provably inside 0..3
                                    tb = 0;
                                }
                                char code = TEST_BOARD[tb][r][c * 2];
                                type[r][c] = STRAIGHT;
                                for (int t = 0; t < TILE_TYPES; t++) {
                                    if (TILE_CODE[t] == code) {
                                        type[r][c] = t;
                                    }
                                }
                                rot[r][c] = TEST_BOARD[tb][r][c * 2 + 1] - '0';
                            }
                            else if (ch == 'S') {
                                type[r][c] = SOURCE;
                                rot[r][c] = 0;
                            }
                            else if (ch == 'B') {
                                type[r][c] = BATTERY;
                                rot[r][c] = 0;
                            }
                            else {
                                // DUPLICATE 2 of 5: choose a random tile
                                int pick = rand() % 100;
                                if (pick < GEN_WEIGHT[0]) {
                                    type[r][c] = STRAIGHT;
                                }
                                else if (pick < GEN_WEIGHT[0] + GEN_WEIGHT[1]) {
                                    type[r][c] = CORNER;
                                }
                                else if (pick < GEN_WEIGHT[0] + GEN_WEIGHT[1] + GEN_WEIGHT[2]) {
                                    type[r][c] = TEE;
                                }
                                else {
                                    type[r][c] = CROSS;
                                }
                                rot[r][c] = rand() % 4;
                            }
                        }
                    }
                }

                // ---- find the network (D5) and the cascade stages after a move (D6) ----
                // DUPLICATE 1 of 5: find the powered network (game loop copy)
                int stages = 0, gained = 0;
                while (true) {
                    for (int r = 0; r < ROWS; r++) {
                        for (int c = 0; c < COLS; c++) {
                            lit[r][c] = (type[r][c] == SOURCE);
                        }
                    }
                    bool changed = true;
                    while (changed) {
                        changed = false;
                        for (int r = 0; r < ROWS; r++) {
                            for (int c = 0; c < COLS; c++) {
                                if (!lit[r][c]) continue;
                                for (int d = 0; d < DIRS; d++) {
                                    int nr = r + ROW_STEP[d], nc = c + COL_STEP[d];
                                    if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS && !lit[nr][nc] && BASE_OPEN[type[r][c]][(d - rot[r][c] + 4) % DIRS] && BASE_OPEN[type[nr][nc]][((d + 2) % DIRS - rot[nr][nc] + 4) % DIRS]) {
                                        lit[nr][nc] = true;
                                        changed = true;
                                    }
                                }
                            }
                        }
                    }
                    batteries = 0;
                    for (int r = 0; r < ROWS; r++) {
                        for (int c = 0; c < COLS; c++) {
                            if (lit[r][c] && type[r][c] == BATTERY) {
                                batteries++;
                            }
                        }
                    }
                    // only a move can start a cascade
                    if (!boardReady || !moved || batteries == 0 || stages >= MAX_STAGES) {
                        break;
                    }
                    // score this stage, then replace the powered tiles with new random tiles
                    stages++;
                    int multiplier = (stages < MAX_MULTIPLIER) ? stages : MAX_MULTIPLIER;
                    int tiles = 0;
                    for (int r = 0; r < ROWS; r++) {
                        for (int c = 0; c < COLS; c++) {
                            if (lit[r][c] && type[r][c] != SOURCE && type[r][c] != BATTERY) {
                                tiles++;
                                // DUPLICATE 2 of 5: choose a random tile
                                int pick = rand() % 100;
                                if (pick < GEN_WEIGHT[0]) type[r][c] = STRAIGHT;
                                else if (pick < GEN_WEIGHT[0] + GEN_WEIGHT[1]) 
                                    type[r][c] = CORNER;
                                else if (pick < GEN_WEIGHT[0] + GEN_WEIGHT[1] + GEN_WEIGHT[2])
                                    type[r][c] = TEE;
                                else 
                                    type[r][c] = CROSS;
                                rot[r][c] = rand() % 4;
                            }
                        }
                    }
                    int stagePoints = tiles * POINTS_PER_TILE * multiplier + batteries * POINTS_BATTERY;
                    gained += stagePoints;
                    cout << (stages == 1 ? "CIRCUIT!" : "CASCADE!") << " Stage " << stages << ": " << tiles << (tiles == 1 ? " tile" : " tiles") << " x " << POINTS_PER_TILE << " x" << multiplier << " + " << batteries << (batteries == 1 ? " battery" : " batteries") << " x " << POINTS_BATTERY << " = " << stagePoints << " points" << endl;
                    if (stagePoints > bestStage) {
                        bestStage = stagePoints;
                    }
                    if (stages > 1) {
                        cascades++;
                    }
                }
                // the start board must have no circuit: build again (up to START_TRIES attempts)
                if (!boardReady) {
                    if (batteries > 0 && attempts < START_TRIES && DEV_TEST == 0) {
                        continue;
                    }
                    boardReady = true;
                }
                if (moved && stages > 0) {
                    score += gained;
                }
                noCircuit = (moved && stages == 0);
                moved = false;

                // ---------- draw the screen (D3) ----------
                cout << "\n\n============================================================\n";
                cout << " LEVEL " << gameChoice << ": " << LEVEL_NAME[level] << "        Player: " << name << "\n";
                cout << " Moves left: " << movesLeft << "/" << LEVEL_MOVES[level] << "    Score: \033[93m" << score << " / " << LEVEL_TARGET[level] << "\033[0m    Hints: " << hintsLeft << "\n";
                cout << "============================================================\n";

                for (int y = 0; y < CH; y++) {
                    for (int x = 0; x < CW; x++) {
                        canvas[y][x] = ' ';
                    }
                    canvas[y][CW] = '\0';
                }
                for (int r = 0; r < ROWS; r++) {
                    for (int c = 0; c < COLS; c++) {
                        int y = r * 3 + 1, x = 8 + c * 7;
                        for (int d = 0; d < DIRS; d++) {
                            if (!BASE_OPEN[type[r][c]][(d - rot[r][c] + 4) % DIRS]) {
                                continue;
                            }
                            if (d == RIGHT) for (int i = 1; i <= 3; i++) {
                                canvas[y][x + i] = '-';
                            }
                            if (d == LEFT) {
                                for (int i = 1; i <= 3; i++) {
                                    canvas[y][x - i] = '-';
                                }
                            }
                            if (d == UP) {
                                canvas[y - 1][x] = '|';
                            }
                            if (d == DOWN) {
                                canvas[y + 1][x] = '|';
                            }
                        }
                        if (type[r][c] == SOURCE) {
                            canvas[y][x] = 'S';
                        }
                        else if (type[r][c] == BATTERY) {
                            canvas[y][x] = 'B';
                        }
                        else {
                            canvas[y][x] = lit[r][c] ? '*' : '+';
                        }
                    }
                }
                cout << "\n            ";
                for (int c = 1; c <= COLS; c++) {
                    cout << c << "      ";
                }
                cout << endl;
                for (int r = 0; r < ROWS; r++) {
                    for (int k = 0; k < 3; k++) {
                        if (k == 1) {
                            cout << "   " << (r + 1) << canvas[r * 3 + k] << "   " << (r + 1) << "\n";
                        }
                        else {
                            cout << "    " << canvas[r * 3 + k] << "\n";
                        }
                    }
                }
                cout << "       ";
                for (int c = 1; c <= COLS; c++) {
                    cout << c << "      ";
                }
                cout << "\n\n";

                // ---------- end of level? (D6): win check first, then loss check ----------
                if (score >= LEVEL_TARGET[level]) {
                    scoreBeforeBonus = score;
                    bonus = movesLeft * BONUS_PER_MOVE;
                    score += bonus;
                    won = true;
                    break;
                }
                if (movesLeft == 0) {
                    cout << "\033[31mOUT OF MOVES. Game over. Final score: " << score << "\033[0m\n";
                    break;
                }

                // ---------- message line ----------
                switch (msgKind) {
                case 0:
                    cout << "OK. Build a path from S to a battery B.";
                    break;
                case 1:
                    cout << "OK. Rotated the tile at row " << m1 << ", column " << m2 << ".";
                    if (noCircuit) {
                        cout << " No circuit yet.";
                    }
                    break;
                case 2:
                    cout << "OK. Swapped the tile at row " << m1 << ", column " << m2 << " with the tile " << (m3 == UP ? "above" : (m3 == RIGHT ? "on the right" : (m3 == DOWN ? "below" : "on the left"))) << ".";
                    if (noCircuit) {
                        cout << " No circuit yet.";
                    }
                    break;
                case 4:
                    cout << "\033[40m\033[96mHint: " << (m3 == 0 ? "R " : "S ") << m1 << " " << m2 << (m3 == 1 ? " R" : (m3 == 2 ? " D" : "")) << " completes a circuit.\033[0m";
                    break;
                case 5:
                    cout << "\033[40m\033[96mHint: no single move helps. Try to build a path toward a battery.\033[0m";
                    break;
                case 6:
                    cout << "\033[40m\033[96mNo hints left in this level.\033[0m";
                    break;
                case 7:
                    cout << "\033[40m\033[91mFixed tiles (S and B) cannot be swapped.\033[0m";
                    break;
                case 8:
                    cout << "\033[40m\033[91mRow and column must be 1 to " << ROWS << ".\033[0m";
                    break;
                case 9:
                    cout << "\033[40m\033[91mBoth tiles must be on the board.\033[0m";
                    break;
                case 10:
                    cout << "\033[40m\033[91mUnknown command. Type HELP for the list.\033[0m";
                    break;
                case 11:
                    cout << "R row col          rotate a tile 90 degrees clockwise (1 move)\n"
                        << "S row col U/D/L/R  swap a tile with its neighbour (1 move)\n"
                        << "H                  hint (uses 1 hint, no move)\n"
                        << "Q                  quit the level";
                    break;
                case 12:
                    cout << "OK. Back to the game.";
                    break;
                case 13:
                    cout << "\033[40m\033[91mA cross looks the same in every direction, so rotating it does nothing.\033[0m";
                    break;
                case 14:
                    cout << "\033[40m\033[91mUsage: R row col\033[0m";
                    break;
                case 15:
                    cout << "\033[40m\033[91mUsage: S row col U/D/L/R\033[0m";
                    break;
                case 16:
                    cout << "\033[40m\033[91mType a command. HELP shows the list.\033[0m";
                    break;
                case 17:
                    cout << "\033[40m\033[91mThat tile is fixed and cannot be rotated.\033[0m";
                    break;
                case 18:
                    cout << "\033[40m\033[91mThe two tiles are identical, so swapping them changes nothing.\033[0m";
                    break;
                case 19:
                    cout << "\033[40m\033[91mHint: " << (m3 == 0 ? "R " : "S ") << m1 << " " << m2 << (m3 == 1 ? " R" : (m3 == 2 ? " D" : "")) << " grows the powered network to " << m4 << " tiles.\033[0m";
                    break;
                }
                cout << "\n";
                cout << "\nCommands: R row col | S row col U/D/L/R | H = hint | HELP | Q = quit\n> ";

                // ---------- read and split the command (D4) ----------
                cin.getline(line, LINE_SIZE);
                // DUPLICATE 4 of 5: end of input check (quiet end)
                if (cin.eof() && line[0] == '\0') {
                    return 0;
                }
                if (cin.fail() && !cin.eof()) {          // line too long: throw the rest away
                    cin.clear();
                    cin.ignore(10000, '\n');
                }
                int n = 0;
                bool bad = false;
                {
                    int i = 0;
                    while (line[i] != '\0' && !bad) {
                        while (line[i] == ' ') {
                            i++;
                        }
                        if (line[i] == '\0') {
                            break;
                        }
                        if (n == MAX_TOKENS) {
                            bad = true;
                            break;
                        }
                        int len = 0;
                        while (line[i] != '\0' && line[i] != ' ') {
                            if (len == TOKEN_SIZE - 1) {
                                bad = true;
                                break;
                            }
                            tokens[n][len++] = line[i++];
                        }
                        if (bad) break;
                        tokens[n][len] = '\0';
                        n++;
                    }
                }
                if (n == 0 && !bad) {
                    msgKind = 16;
                    continue;
                }
                if (bad || n == 0) {
                    msgKind = 10;
                    continue;
                }

                strcpy(cmd, tokens[0]);
                for (int i = 0; cmd[i] != '\0'; i++) {
                    if (cmd[i] >= 'a' && cmd[i] <= 'z') {
                        cmd[i] = cmd[i] - 'a' + 'A';
                    }
                }
                // ---------- Q: quit the level (asks to confirm) ----------
                if (n == 1 && (strcmp(cmd, "Q") == 0 || strcmp(cmd, "QUIT") == 0)) {
                    cout << "Quit this level? Your score will not be saved. (Y/N): ";
                    cin.getline(line, LINE_SIZE);
                    // DUPLICATE 4 of 5: end of input check (quiet end)
                    if (cin.eof() && line[0] == '\0') {
                        return 0;
                    }
                    if (cin.fail() && !cin.eof()) {          // line too long: throw the rest away
                        cin.clear();
                        cin.ignore(10000, '\n');
                    }
                    // DUPLICATE 5 of 5: remove the spaces at both ends
                    int len = (int)strlen(line);
                    int st = 0;
                    while (st < len && line[st] == ' ') {
                        st++;
                    }
                    while (len > st && line[len - 1] == ' ') {
                        len--;
                    }
                    for (int i = 0; i < len - st; i++) {
                        line[i] = line[st + i];
                        if (line[i] >= 'a' && line[i] <= 'z') {
                            line[i] = line[i] - 'a' + 'A';
                        }
                    }
                    line[len - st] = '\0';
                    if (strcmp(line, "Y") == 0 || strcmp(line, "YES") == 0) {
                        quitLevel = true;
                        break;
                    }
                    msgKind = 12;
                }
                // ---------- HELP ----------
                else if (n == 1 && strcmp(cmd, "HELP") == 0) {
                    msgKind = 11;
                }
                // ---------- H: hint (D7) - uses one hint, no move ----------
                else if (n == 1 && (strcmp(cmd, "H") == 0 || strcmp(cmd, "HINT") == 0)) {
                    if (hintsLeft == 0) {
                        msgKind = 6;
                        continue;
                    }
                    hintsLeft--;
                    // try rotate, swap right and swap down of every cell in order; trial -1 = the board as it is
                    int hintState = 0;              // 0 = nothing helps, 1 = grows the network, 2 = completes a circuit
                    int bestTiles = 0;
                    for (int trial = -1; trial < CELLS * 3 && hintState < 2; trial++) {
                        int tr = 0, tc = 0, kind = 0, nr = 0, nc = 0;
                        if (trial >= 0) {
                            tr = (trial / 3) / COLS;
                            tc = (trial / 3) % COLS;
                            kind = trial % 3;                       // 0 = rotate, 1 = swap right, 2 = swap down
                            nr = tr + (kind == 2 ? 1 : 0);
                            nc = tc + (kind == 1 ? 1 : 0);
                            if (kind == 0) {
                                if (type[tr][tc] == SOURCE || type[tr][tc] == BATTERY || type[tr][tc] == CROSS) {
                                    continue;
                                }
                                rot[tr][tc] = (rot[tr][tc] + 1) % 4;
                            }
                            else {
                                if (nr >= ROWS || nc >= COLS) {
                                    continue;
                                }
                                if (type[tr][tc] == SOURCE || type[tr][tc] == BATTERY || type[nr][nc] == SOURCE || type[nr][nc] == BATTERY) {
                                    continue;
                                }
                                bool same = true;
                                for (int k = 0; k < DIRS; k++) {
                                    if (BASE_OPEN[type[tr][tc]][(k - rot[tr][tc] + 4) % DIRS] != BASE_OPEN[type[nr][nc]][(k - rot[nr][nc] + 4) % DIRS]) {
                                        same = false;
                                    }
                                }
                                if (same) {
                                    continue;
                                }
                                int t = type[tr][tc]; type[tr][tc] = type[nr][nc]; type[nr][nc] = t;
                                t = rot[tr][tc]; rot[tr][tc] = rot[nr][nc]; rot[nr][nc] = t;
                            }
                        }
                        // DUPLICATE 1 of 5: find the powered network (hint copy)
                        for (int r = 0; r < ROWS; r++) {
                            for (int c = 0; c < COLS; c++) {
                                lit[r][c] = (type[r][c] == SOURCE);
                            }
                        }
                        bool changed = true;
                        while (changed) {
                            changed = false;
                            for (int r = 0; r < ROWS; r++) {
                                for (int c = 0; c < COLS; c++) {
                                    if (!lit[r][c]) continue;
                                    for (int d = 0; d < DIRS; d++) {
                                        int ar = r + ROW_STEP[d], ac = c + COL_STEP[d];
                                        if (ar >= 0 && ar < ROWS && ac >= 0 && ac < COLS && !lit[ar][ac] && BASE_OPEN[type[r][c]][(d - rot[r][c] + 4) % DIRS] && BASE_OPEN[type[ar][ac]][((d + 2) % DIRS - rot[ar][ac] + 4) % DIRS]) {
                                            lit[ar][ac] = true;
                                            changed = true;
                                        }
                                    }
                                }
                            }
                        }
                        int b = 0, cnt = 0;                          // powered batteries, powered wire tiles
                        for (int r = 0; r < ROWS; r++) {
                            for (int c = 0; c < COLS; c++) {
                                if (lit[r][c] && type[r][c] == BATTERY) {
                                    b++;
                                }
                                else if (lit[r][c] && type[r][c] != SOURCE) {
                                    cnt++;
                                }
                            }
                        }
                        if (trial >= 0) {                            // undo the trial move
                            if (kind == 0) {
                                rot[tr][tc] = (rot[tr][tc] + 3) % 4;
                            }
                            else {
                                int t = type[tr][tc]; type[tr][tc] = type[nr][nc]; type[nr][nc] = t;
                                t = rot[tr][tc]; rot[tr][tc] = rot[nr][nc]; rot[nr][nc] = t;
                            }
                        }
                        if (trial == -1) {
                            bestTiles = cnt;
                        }
                        else if (b > 0) {
                            hintState = 2;
                            m1 = tr + 1; m2 = tc + 1; m3 = kind;
                        }
                        else if (cnt > bestTiles) {
                            bestTiles = cnt;
                            hintState = 1;
                            m1 = tr + 1; m2 = tc + 1; m3 = kind; m4 = cnt;
                        }
                    }
                    msgKind = (hintState == 2) ? 4 : ((hintState == 1) ? 19 : 5);
                }
                // ---------- R / S: rotate or swap (D4) - costs one move ----------
                else if (strcmp(cmd, "R") == 0 || strcmp(cmd, "ROTATE") == 0 || strcmp(cmd, "S") == 0 || strcmp(cmd, "SWAP") == 0) {
                    bool isRotate = (cmd[0] == 'R');
                    int need = isRotate ? 3 : 4;             // words needed: R row col  /  S row col dir
                    int num[2] = { 0, 0 };
                    bool numOk = (n == need);
                    for (int t = 0; t < 2 && numOk; t++) {
                        int len = (int)strlen(tokens[t + 1]);
                        if (len == 0 || len > 9) {
                            numOk = false;
                        }
                        for (int i = 0; i < len && numOk; i++) {
                            if (tokens[t + 1][i] < '0' || tokens[t + 1][i] > '9') {
                                numOk = false;
                            }
                            else {
                                num[t] = num[t] * 10 + (tokens[t + 1][i] - '0');
                            }
                        }
                    }
                    int d = -1;                              // direction of a swap: U/R/D/L or UP/RIGHT/DOWN/LEFT
                    if (numOk && !isRotate) {
                        const char dirWord[DIRS][6] = { "UP", "RIGHT", "DOWN", "LEFT" };
                        for (int i = 0; tokens[3][i] != '\0'; i++) {
                            if (tokens[3][i] >= 'a' && tokens[3][i] <= 'z') {
                                tokens[3][i] = tokens[3][i] - 'a' + 'A';
                            }
                        }
                        for (int i = 0; i < DIRS; i++) {
                            if ((tokens[3][0] == DIR_LETTER[i] && tokens[3][1] == '\0') || strcmp(tokens[3], dirWord[i]) == 0) {
                                d = i;
                            }
                        }
                    }
                    if (!numOk || (!isRotate && d < 0)) {
                        msgKind = isRotate ? 14 : 15;
                        continue;
                    }
                    int r = num[0] - 1, c = num[1] - 1;      // typed 1 to 8, stored 0 to 7
                    if (isRotate) {
                        if (r < 0 || r >= ROWS || c < 0 || c >= COLS) {
                            msgKind = 8;
                            continue;
                        }
                        if (type[r][c] == SOURCE || type[r][c] == BATTERY) {
                            msgKind = 17;
                            continue;
                        }
                        if (type[r][c] == CROSS) {
                            msgKind = 13;
                            continue;
                        }
                        rot[r][c] = (rot[r][c] + 1) % 4;
                        msgKind = 1;
                        m1 = r + 1;
                        m2 = c + 1;
                    }
                    else {
                        int nr = r + ROW_STEP[d], nc = c + COL_STEP[d];
                        if (r < 0 || r >= ROWS || c < 0 || c >= COLS || nr < 0 || nr >= ROWS || nc < 0 || nc >= COLS) {
                            msgKind = 9;
                            continue;
                        }
                        if (type[r][c] == SOURCE || type[r][c] == BATTERY || type[nr][nc] == SOURCE || type[nr][nc] == BATTERY) {
                            msgKind = 7;
                            continue;
                        }
                        bool same = true;                    // identical = the same open sides
                        for (int k = 0; k < DIRS; k++) {
                            if (BASE_OPEN[type[r][c]][(k - rot[r][c] + 4) % DIRS] != BASE_OPEN[type[nr][nc]][(k - rot[nr][nc] + 4) % DIRS]) {
                                same = false;
                            }
                        }
                        if (same) {
                            msgKind = 18;
                            continue;
                        }
                        int t = type[r][c];
                        type[r][c] = type[nr][nc];
                        type[nr][nc] = t;
                        t = rot[r][c];
                        rot[r][c] = rot[nr][nc];
                        rot[nr][nc] = t;
                        msgKind = 2;
                        m1 = r + 1;
                        m2 = c + 1;
                        m3 = d;
                    }
                    movesLeft--;
                    moved = true;       // the cascade is handled at the top of the loop
                }
                else msgKind = 10;
            }
            // ---------- remember the score of a finished level ----------
            if (quitLevel) {
                cout << "Level abandoned." << endl << endl;
            }
            else if (won) {                 // only a won level enters the table (D7)
                int pos = scoreCount;
                for (int i = 0; i < scoreCount; i++) {
                    if (score > scoreVal[i]) {
                        pos = i;
                        break;
                    }
                }
                if (pos < MAX_SCORES) {
                    int last = (scoreCount < MAX_SCORES) ? scoreCount : MAX_SCORES - 1;
                    for (int i = last; i > pos; i--) {
                        strcpy(scoreName[i], scoreName[i - 1]);
                        scoreVal[i] = scoreVal[i - 1];
                        scoreLvl[i] = scoreLvl[i - 1];
                    }
                    strcpy(scoreName[pos], name);
                    scoreVal[pos] = score;
                    scoreLvl[pos] = gameChoice;
                    if (scoreCount < MAX_SCORES) {
                        scoreCount++;
                    }
                    inTable = true;
                }
            }
            if (won) {
                cout << "\n\033[32m*** LEVEL COMPLETE! ***\033[0m" << endl;
                cout << " Score " << scoreBeforeBonus << " + bonus " << bonus << " (" << movesLeft << " moves left x " << BONUS_PER_MOVE << ") = " << score << endl;
                cout << " Moves used: " << (LEVEL_MOVES[level] - movesLeft) << "   Best stage: " << bestStage << " points   Cascades: " << cascades << endl;
                if (inTable) {
                    cout << " Your score is in the high-score table!" << endl;
                }
            }
            cout << endl;
            break;
        }
        case 2:
            cout << "\nHOW TO PLAY" << endl;
            cout << "  The board is an 8 x 8 grid of wire tiles. Energy leaves the source S and flows along wires. Two tiles connect only when both have an arm on the shared side." << endl;
            cout << "  Rotate or swap tiles to build a path from S to a battery B." << endl;
            cout << "\n  When a battery is powered you complete a CIRCUIT:" << endl;
            cout << "    - every powered wire tile is removed and replaced by a new random tile;" << endl;
            cout << "    - points = tiles x 10 x stage multiplier + 100 for each powered battery;" << endl;
            cout << "    - if the new tiles form another circuit, it is a CASCADE: the next stage" << endl;
            cout << "      scores again with a bigger multiplier (x2, then x3 at most), up to 10 stages." << endl;
            cout << "\n  Each rotate or swap uses one move. Hints and help are free." << endl;
            cout << "  Reach the target score before your moves run out to win the level." << endl;
            cout << "  Moves you have left give a bonus of 10 points each." << endl;
            cout << "\nCOMMANDS (capital or small letters both work)" << endl;
            cout << "  R row col          Rotate a tile a quarter turn clockwise.   Example: R 4 2" << endl;
            cout << "  S row col dir      Swap a tile with its neighbour U, D, L or R. Example: S 4 2 R" << endl;
            cout << "  H                  Hint: suggests a good move (limited, does not use a move)" << endl;
            cout << "  HELP               Show this list" << endl;
            cout << "  Q                  Quit the level (asks to confirm)" << endl;
            cout << "\nSYMBOLS" << endl;
            cout << "  S = source (energy starts here)     B = battery (connect it to score)" << endl;
            cout << "  | and - = straight wire   + = corner, T-junction or cross   * = powered wire" << endl;
            cout << "  Yellow = powered.  White = connected, no power.  Red arm = powered but leads nowhere." << endl;
            cout << "  Two tiles connect only when BOTH have an arm on the side they share." << endl;
            break;
        case 3:
            cout << "\nHIGH SCORES" << endl;
            if (scoreCount == 0) {
                cout << "  No levels completed yet." << endl;
            }
            for (int i = 0; i < scoreCount; i++) {
                cout << "  " << (i + 1) << ". " << left << setw(20) << scoreName[i] << right << setw(6) << scoreVal[i] << "   level " << scoreLvl[i] << endl;
            }
            break;
        default:
            cout << "Good Bye!" << name << '!' << endl;
        }
    } while (menuChoice != 0);

    system("pause>0");
    return 0;
}