// PH_ 3_26F0511_Imran ul haq bhatti.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

// PH3_26F0511_Imran ul haq bhatti.cpp
// Circuit Cascade - Phase 3: functions and files.
// Same game as Phase 2, rebuilt with functions; high scores are kept in highscores.txt.
// Rules followed: no global variables (constants only), main() is short, no string/vector/classes.
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <fstream>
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
const int DEV_TEST = 2;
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

// ============================================================================
//  PHASE 3 CONSTANTS (constants are allowed above main)
// ============================================================================
const char HIGHSCORE_FILE[] = "highscores.txt";
const int MESSAGE_SIZE = 120;           // size of every message text
const int LEVEL_WON = 1, LEVEL_LOST = 2, LEVEL_QUIT = 3;   // result of playLevel
const int CMD_FREE = 0, CMD_MOVE = 1, CMD_QUIT = 2;        // result of runCommand
const int LEVEL_PLAYING = 0;                               // result of checkLevelEnd

// ============================================================================
//  FUNCTION PROTOTYPES
// ============================================================================
// ---- input (D1, D4) ----
void readLine(char line[]);
void trimSpaces(char text[]);
int splitTokens(const char line[], char tokens[][TOKEN_SIZE]);
void toUpperText(char text[]);
bool parseInt(const char text[], int& value);
bool isValidName(const char name[]);
void readPlayerName(char name[]);
int readMenuChoice(int low, int high);
int parseDirection(const char token[]);
void appendNumber(char text[], int value);
// ---- board and network (D2, D5) ----
bool isInside(int r, int c);
bool isFixedTile(int type);
bool opensToward(int type, int rot, int dir);
bool isConnected(const int type[][COLS], const int rot[][COLS], int r, int c, int dir);
void randomTile(int& type, int& rot);
void copyBoard(const int fromType[][COLS], const int fromRot[][COLS], int toType[][COLS], int toRot[][COLS]);
void fillBoard(int level, int type[][COLS], int rot[][COLS]);
void startLevel(int level, int type[][COLS], int rot[][COLS]);
int findNetwork(const int type[][COLS], const int rot[][COLS], bool powered[][COLS], int& batteries);
// ---- moves, cascades, hints (D4, D6, D7) ----
bool sameOpenSides(int typeA, int rotA, int typeB, int rotB);
bool checkRotate(const int type[][COLS], int row, int col, char message[]);
bool checkSwap(const int type[][COLS], const int rot[][COLS], int row, int col, int dir, char message[]);
void doRotate(int rot[][COLS], int r, int c);
void doSwap(int type[][COLS], int rot[][COLS], int r, int c, int dir);
void printStageLine(int stage, int tiles, int multiplier, int batteries, int points);
void replacePoweredTiles(int type[][COLS], int rot[][COLS], const bool powered[][COLS]);
int resolveCascades(int type[][COLS], int rot[][COLS], int& score, int& bestStage);
bool tryHintMove(const int type[][COLS], const int rot[][COLS], int r, int c, int moveKind, int& tiles, int& batteries);
void makeMoveText(char text[], int moveKind, int r, int c);
bool findHint(const int type[][COLS], const int rot[][COLS], char message[]);
// ---- screens (D3) ----
void showBanner();
char cellSymbol(int type, int rot, bool isPowered, int line, int column);
void displayHeader(int level, const char name[], int movesLeft, int score, int hintsLeft);
void displayBoard(const int type[][COLS], const int rot[][COLS], const bool powered[][COLS]);
void showBoard(const int type[][COLS], const int rot[][COLS]);
void displayScreen(int level, const char name[], int movesLeft, int score, int hintsLeft,
    const int type[][COLS], const int rot[][COLS], const char message[]);
void showHelp();
void showHowToPlay();
// ---- high scores (D7) and the file ----
bool addHighScore(char names[][NAME_SIZE], int scores[], int levels[], int& count,
    const char name[], int score, int level);
void showHighScores(const char names[][NAME_SIZE], const int scores[], const int levels[], int count);
bool readCountLine(ifstream& in, int& total);
bool readEntryLines(ifstream& in, char name[], int& score, int& level);
bool loadHighScores(const char fileName[], char names[][NAME_SIZE], int scores[], int levels[], int& count);
bool saveHighScores(const char fileName[], const char names[][NAME_SIZE], const int scores[], const int levels[], int count);
// ---- commands and the level (D4, D6, D0) ----
bool runRotateCommand(const char tokens[][TOKEN_SIZE], int count, int type[][COLS], int rot[][COLS], char message[]);
bool runSwapCommand(const char tokens[][TOKEN_SIZE], int count, int type[][COLS], int rot[][COLS], char message[]);
void runHintCommand(const int type[][COLS], const int rot[][COLS], int& hintsLeft, char message[]);
bool confirmQuit();
int runCommand(int type[][COLS], int rot[][COLS], int& hintsLeft, char message[]);
int checkLevelEnd(int level, int score, int movesLeft);
void showWin(int scoreBeforeBonus, int bonus, int movesLeft, int movesUsed, int bestStage, int cascades);
void showLoss(int score, int target);
int playLevel(int level, const char name[], int& finalScore);
void playFromMenu(const char name[], char hsNames[][NAME_SIZE], int hsScores[], int hsLevels[], int& hsCount);
void runMainMenu(const char name[], char hsNames[][NAME_SIZE], int hsScores[], int hsLevels[], int& hsCount);

// ============================================================================
//  MAIN (no game logic here)
// ============================================================================
int main() {
    char name[NAME_SIZE];
    char hsNames[MAX_SCORES][NAME_SIZE];
    int hsScores[MAX_SCORES];
    int hsLevels[MAX_SCORES];
    int hsCount = 0;

    srand((unsigned)time(0));
    showBanner();
    if (!loadHighScores(HIGHSCORE_FILE, hsNames, hsScores, hsLevels, hsCount)) {
        cout << "Warning: highscores.txt is damaged. Starting with an empty high-score table." << endl;
    }
    readPlayerName(name);
    runMainMenu(name, hsNames, hsScores, hsLevels, hsCount);
    system("pause");
    return 0;
}

// ============================================================================
//  INPUT FUNCTIONS
// ============================================================================

// Reads one line from the keyboard into line (at most LINE_SIZE - 1 characters).
// If the input has ended (no more lines) the program ends quietly.
void readLine(char line[]) {
    cin.getline(line, LINE_SIZE);
    if (cin.eof() && line[0] == '\0') {
        exit(0);                        // no more input: end quietly
    }
    if (cin.fail() && !cin.eof()) {     // the line was too long for the array:
        cin.clear();                    //   clear the error flag
        cin.ignore(10000, '\n');        //   and throw away the rest of the line
    }
}

// Removes the spaces at the beginning and at the end of text.
void trimSpaces(char text[]) {
    int start = 0;
    while (text[start] == ' ') {
        start++;
    }
    int end = (int)strlen(text);
    while (end > start && text[end - 1] == ' ') {
        end--;
    }
    int length = end - start;
    for (int i = 0; i < length; i++) {
        text[i] = text[start + i];
    }
    text[length] = '\0';
}

// Splits line into words separated by spaces. Returns the number of words.
// Only the first MAX_TOKENS words are stored (each cut to TOKEN_SIZE - 1 characters),
// but the returned number counts every word, so "too many words" can be detected.
int splitTokens(const char line[], char tokens[][TOKEN_SIZE]) {
    int count = 0;
    int i = 0;
    while (line[i] != '\0') {
        while (line[i] == ' ') {
            i++;
        }
        if (line[i] == '\0') {
            break;
        }
        int length = 0;
        while (line[i] != '\0' && line[i] != ' ') {
            if (count < MAX_TOKENS && length < TOKEN_SIZE - 1) {
                tokens[count][length] = line[i];
                length++;
            }
            i++;
        }
        if (count < MAX_TOKENS) {
            tokens[count][length] = '\0';
        }
        count++;
    }
    return count;
}

// Changes every small letter of text to a capital letter.
void toUpperText(char text[]) {
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 'a' + 'A');
        }
    }
}

// Converts digits to a number. Returns false if text is empty, too long or not all digits.
bool parseInt(const char text[], int& value) {
    int length = (int)strlen(text);
    if (length == 0 || length > 9) {
        return false;
    }
    int result = 0;
    for (int i = 0; i < length; i++) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        result = result * 10 + (text[i] - '0');
    }
    value = result;
    return true;
}

// Name rules: 1 to 20 characters, only letters, digits and spaces, at least one letter.
bool isValidName(const char name[]) {
    int length = (int)strlen(name);
    if (length < 1 || length > NAME_SIZE - 1) {
        return false;
    }
    bool hasLetter = false;
    for (int i = 0; i < length; i++) {
        bool isLetter = (name[i] >= 'A' && name[i] <= 'Z') || (name[i] >= 'a' && name[i] <= 'z');
        bool isDigit = (name[i] >= '0' && name[i] <= '9');
        if (isLetter) {
            hasLetter = true;
        }
        else if (!isDigit && name[i] != ' ') {
            return false;
        }
    }
    return hasLetter;
}

// Asks for the player name until it is valid, then greets the player.
void readPlayerName(char name[]) {
    char line[LINE_SIZE];
    while (true) {
        cout << "Enter your name: ";
        readLine(line);
        trimSpaces(line);
        if (isValidName(line)) {
            break;
        }
        cout << "Invalid name. Use 1 to 20 letters, digits or spaces, with at least one letter." << endl;
    }
    strcpy(name, line);
    cout << "Welcome, " << name << "!" << endl << endl;
}

// Asks "Choice:" until the player types one number from low to high. Returns it.
int readMenuChoice(int low, int high) {
    char line[LINE_SIZE];
    char tokens[MAX_TOKENS][TOKEN_SIZE];
    while (true) {
        cout << "Choice: ";
        readLine(line);
        int count = splitTokens(line, tokens);
        int value = 0;
        if (count != 1 || !parseInt(tokens[0], value)) {
            cout << "Please type a number." << endl;
        }
        else if (value < low || value > high) {
            cout << "Please choose a number from " << low << " to " << high << "." << endl;
        }
        else {
            return value;
        }
    }
}

// Converts an upper-case word (U, UP, R, RIGHT, D, DOWN, L, LEFT) to a direction.
// Returns -1 if the word is not a direction.
int parseDirection(const char token[]) {
    const char words[DIRS][6] = { "UP", "RIGHT", "DOWN", "LEFT" };
    for (int d = 0; d < DIRS; d++) {
        if ((token[0] == DIR_LETTER[d] && token[1] == '\0') || strcmp(token, words[d]) == 0) {
            return d;
        }
    }
    return -1;
}

// Adds the digits of value (0 or more) to the end of text.
void appendNumber(char text[], int value) {
    char digits[12];
    int length = 0;
    if (value == 0) {
        digits[length++] = '0';
    }
    while (value > 0) {
        digits[length++] = (char)('0' + value % 10);
        value = value / 10;
    }
    int end = (int)strlen(text);
    while (length > 0) {
        text[end++] = digits[--length];
    }
    text[end] = '\0';
}

// ============================================================================
//  BOARD AND NETWORK FUNCTIONS
// ============================================================================

// Is the cell (r, c) on the board? (0-based)
bool isInside(int r, int c) {
    return r >= 0 && r < ROWS && c >= 0 && c < COLS;
}

// Is this tile type the source or a battery?
bool isFixedTile(int type) {
    return type == SOURCE || type == BATTERY;
}

// Does a tile of this type and rotation have an arm toward direction dir?
bool opensToward(int type, int rot, int dir) {
    return BASE_OPEN[type][(dir - rot + 4) % 4];
}

// Is the tile at (r, c) connected to its neighbour in direction dir?
// Both tiles must have an arm on the side they share, and the neighbour must be on the board.
bool isConnected(const int type[][COLS], const int rot[][COLS], int r, int c, int dir) {
    int nr = r + ROW_STEP[dir];
    int nc = c + COL_STEP[dir];
    if (!isInside(nr, nc)) {
        return false;
    }
    return opensToward(type[r][c], rot[r][c], dir) &&
        opensToward(type[nr][nc], rot[nr][nc], (dir + 2) % DIRS);
}

// Picks a random wire tile (straight, corner, T or cross) and a random rotation.
void randomTile(int& type, int& rot) {
    int pick = rand() % 100;
    int limit = 0;
    type = CROSS;
    for (int t = 0; t < 4; t++) {
        limit = limit + GEN_WEIGHT[t];
        if (pick < limit) {
            type = t;
            break;
        }
    }
    rot = rand() % 4;
}

// Copies the type and rotation arrays of one board into another.
void copyBoard(const int fromType[][COLS], const int fromRot[][COLS], int toType[][COLS], int toRot[][COLS]) {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            toType[r][c] = fromType[r][c];
            toRot[r][c] = fromRot[r][c];
        }
    }
}

// Fills the board once: from the layout of the level (random tiles at '?')
// or from a test board when DEV_TEST is 1 to 4.
void fillBoard(int level, int type[][COLS], int rot[][COLS]) {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            char ch = LEVEL_LAYOUT[level - 1][r][c];
            if (DEV_TEST >= 1 && DEV_TEST <= 4) {
                char code = TEST_BOARD[DEV_TEST - 1][r][2 * c];
                type[r][c] = STRAIGHT;
                for (int t = 0; t < TILE_TYPES; t++) {
                    if (TILE_CODE[t] == code) {
                        type[r][c] = t;
                    }
                }
                rot[r][c] = TEST_BOARD[DEV_TEST - 1][r][2 * c + 1] - '0';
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
                randomTile(type[r][c], rot[r][c]);
            }
        }
    }
}

// Builds the start board of a level. It is filled again while a battery is powered
// (at most START_TRIES times), so the player never starts with a circuit.
void startLevel(int level, int type[][COLS], int rot[][COLS]) {
    bool powered[ROWS][COLS];
    int batteries = 0;
    int attempts = 0;
    do {
        attempts++;
        fillBoard(level, type, rot);
        findNetwork(type, rot, powered, batteries);
    } while (batteries > 0 && attempts < START_TRIES);
}

// THE network search (the only one in this program). Marks in powered every cell reached
// from the source. Returns the number of powered wire tiles (not S, not B);
// batteries gets the number of powered batteries.
int findNetwork(const int type[][COLS], const int rot[][COLS], bool powered[][COLS], int& batteries) {
    int queueRow[CELLS];
    int queueCol[CELLS];
    int head = 0;
    int tail = 0;
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            powered[r][c] = false;
            if (type[r][c] == SOURCE) {
                powered[r][c] = true;
                queueRow[tail] = r;
                queueCol[tail] = c;
                tail++;
            }
        }
    }
    while (head < tail) {
        int r = queueRow[head];
        int c = queueCol[head];
        head++;
        for (int d = 0; d < DIRS; d++) {
            int nr = r + ROW_STEP[d];
            int nc = c + COL_STEP[d];
            if (isConnected(type, rot, r, c, d) && !powered[nr][nc]) {
                powered[nr][nc] = true;
                queueRow[tail] = nr;
                queueCol[tail] = nc;
                tail++;
            }
        }
    }
    int tiles = 0;
    batteries = 0;
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (powered[r][c] && type[r][c] == BATTERY) {
                batteries++;
            }
            else if (powered[r][c] && type[r][c] != SOURCE) {
                tiles++;
            }
        }
    }
    return tiles;
}

// ============================================================================
//  MOVES, CASCADES AND HINTS
// ============================================================================

// Do two tiles have exactly the same open sides?
bool sameOpenSides(int typeA, int rotA, int typeB, int rotB) {
    for (int d = 0; d < DIRS; d++) {
        if (opensToward(typeA, rotA, d) != opensToward(typeB, rotB, d)) {
            return false;
        }
    }
    return true;
}

// Rules for a rotate. row and col are as typed (1 to 8).
// Returns true if allowed; otherwise false and message says why.
bool checkRotate(const int type[][COLS], int row, int col, char message[]) {
    if (!isInside(row - 1, col - 1)) {
        strcpy(message, "Row and column must be 1 to ");
        appendNumber(message, ROWS);
        strcat(message, ".");
        return false;
    }
    if (isFixedTile(type[row - 1][col - 1])) {
        strcpy(message, "That tile is fixed and cannot be rotated.");
        return false;
    }
    if (type[row - 1][col - 1] == CROSS) {
        strcpy(message, "A cross looks the same in every direction, so rotating it does nothing.");
        return false;
    }
    return true;
}

// Rules for a swap of the tile at (row, col) with its neighbour in direction dir.
// row and col are as typed (1 to 8). Returns true if allowed; otherwise false and a message.
bool checkSwap(const int type[][COLS], const int rot[][COLS], int row, int col, int dir, char message[]) {
    int r = row - 1;
    int c = col - 1;
    int nr = r + ROW_STEP[dir];
    int nc = c + COL_STEP[dir];
    if (!isInside(r, c) || !isInside(nr, nc)) {
        strcpy(message, "Both tiles must be on the board.");
        return false;
    }
    if (isFixedTile(type[r][c]) || isFixedTile(type[nr][nc])) {
        strcpy(message, "Fixed tiles (S and B) cannot be swapped.");
        return false;
    }
    if (sameOpenSides(type[r][c], rot[r][c], type[nr][nc], rot[nr][nc])) {
        strcpy(message, "The two tiles are identical, so swapping them changes nothing.");
        return false;
    }
    return true;
}

// Turns the tile at (r, c) (0-based) a quarter turn clockwise.
void doRotate(int rot[][COLS], int r, int c) {
    rot[r][c] = (rot[r][c] + 1) % 4;
}

// Exchanges the tile at (r, c) (0-based) with its neighbour in direction dir (type and rotation).
void doSwap(int type[][COLS], int rot[][COLS], int r, int c, int dir) {
    int nr = r + ROW_STEP[dir];
    int nc = c + COL_STEP[dir];
    int tempType = type[r][c];
    int tempRot = rot[r][c];
    type[r][c] = type[nr][nc];
    rot[r][c] = rot[nr][nc];
    type[nr][nc] = tempType;
    rot[nr][nc] = tempRot;
}

// Prints the line of one cascade stage.
void printStageLine(int stage, int tiles, int multiplier, int batteries, int points) {
    cout << (stage == 1 ? "CIRCUIT!" : "CASCADE!") << " Stage " << stage << ": " << tiles << (tiles == 1 ? " tile" : " tiles") << " x " << POINTS_PER_TILE << " x" << multiplier << " + " << batteries << (batteries == 1 ? " battery" : " batteries") << " x " << POINTS_BATTERY << " = " << points << " points" << endl;
}

// Replaces every powered wire tile (not S, not B) by a new random tile.
void replacePoweredTiles(int type[][COLS], int rot[][COLS], const bool powered[][COLS]) {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (powered[r][c] && !isFixedTile(type[r][c])) {
                randomTile(type[r][c], rot[r][c]);
            }
        }
    }
}

// The stage loop after a move. While a battery is powered (at most MAX_STAGES times):
// score the stage, replace the powered tiles and look again.
// score and bestStage are updated; returns the number of stages.
int resolveCascades(int type[][COLS], int rot[][COLS], int& score, int& bestStage) {
    bool powered[ROWS][COLS];
    int batteries = 0;
    int stage = 0;
    int tiles = findNetwork(type, rot, powered, batteries);
    while (batteries > 0 && stage < MAX_STAGES) {
        stage++;
        int multiplier = (stage < MAX_MULTIPLIER) ? stage : MAX_MULTIPLIER;
        int points = tiles * POINTS_PER_TILE * multiplier + batteries * POINTS_BATTERY;
        score = score + points;
        if (points > bestStage) {
            bestStage = points;
        }
        printStageLine(stage, tiles, multiplier, batteries, points);
        replacePoweredTiles(type, rot, powered);
        tiles = findNetwork(type, rot, powered, batteries);
    }
    return stage;
}

// Tries one move on a COPY of the board. moveKind: 0 = rotate, 1 = swap right, 2 = swap down.
// (r, c) is 0-based. Returns false if the move is not allowed; otherwise tiles and batteries
// get the powered wire tiles and powered batteries after the move.
bool tryHintMove(const int type[][COLS], const int rot[][COLS], int r, int c, int moveKind, int& tiles, int& batteries) {
    int tType[ROWS][COLS];
    int tRot[ROWS][COLS];
    bool powered[ROWS][COLS];
    char scratch[MESSAGE_SIZE];
    copyBoard(type, rot, tType, tRot);
    if (moveKind == 0) {
        if (!checkRotate(tType, r + 1, c + 1, scratch)) {
            return false;
        }
        doRotate(tRot, r, c);
    }
    else {
        int dir = (moveKind == 1) ? RIGHT : DOWN;
        if (!checkSwap(tType, tRot, r + 1, c + 1, dir, scratch)) {
            return false;
        }
        doSwap(tType, tRot, r, c, dir);
    }
    tiles = findNetwork(tType, tRot, powered, batteries);
    return true;
}

// Writes the move as text, for example "R 3 4" or "S 2 5 R". (r, c) is 0-based.
void makeMoveText(char text[], int moveKind, int r, int c) {
    strcat(text, (moveKind == 0) ? "R " : "S ");
    appendNumber(text, r + 1);
    strcat(text, " ");
    appendNumber(text, c + 1);
    if (moveKind != 0) {
        char letter[3] = { DIR_LETTER[(moveKind == 1) ? RIGHT : DOWN], '\0', '\0' };
        strcat(text, " ");
        strcat(text, letter);
    }
}

// Searches for a hint, trying the moves in this order: rows 1 to 8, columns 1 to 8,
// and for each cell rotate, swap right, swap down.
// The first move that powers a battery wins; otherwise the first move that gives the most
// powered tiles (more than now). The hint text goes into message.
// Returns true if a useful move was found.
bool findHint(const int type[][COLS], const int rot[][COLS], char message[]) {
    bool powered[ROWS][COLS];
    int batteries = 0;
    int bestTiles = findNetwork(type, rot, powered, batteries);
    int bestRow = -1, bestCol = -1, bestKind = 0;
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            for (int kind = 0; kind < 3; kind++) {
                int tiles = 0;
                int newBatteries = 0;
                if (!tryHintMove(type, rot, r, c, kind, tiles, newBatteries)) {
                    continue;
                }
                if (newBatteries > 0) {
                    strcpy(message, "Hint: ");
                    makeMoveText(message, kind, r, c);
                    strcat(message, " completes a circuit.");
                    return true;
                }
                if (tiles > bestTiles) {
                    bestTiles = tiles;
                    bestRow = r;
                    bestCol = c;
                    bestKind = kind;
                }
            }
        }
    }
    if (bestRow < 0) {
        strcpy(message, "Hint: no single move helps. Try to build a path toward a battery.");
        return false;
    }
    strcpy(message, "Hint: ");
    makeMoveText(message, bestKind, bestRow, bestCol);
    strcat(message, " grows the powered network to ");
    appendNumber(message, bestTiles);
    strcat(message, " tiles.");
    return true;
}

// ============================================================================
//  SCREENS
// ============================================================================

// Prints the title banner.
void showBanner() {
    cout << "==============================================================" << endl;
    cout << "   C I R C U I T   C A S C A D E" << endl;
    cout << "   Connect the source to the batteries. Trigger cascades." << endl;
    cout << "==============================================================" << endl;
}

// Returns the character at position (line 0 to 2, column 0 to 4) of a cell that is
// 3 lines high and 5 characters wide: arms, centre symbol and spaces.
char cellSymbol(int type, int rot, bool isPowered, int line, int column) {
    if (column == 2 && line == 0) {
        return opensToward(type, rot, UP) ? '|' : ' ';
    }
    if (column == 2 && line == 2) {
        return opensToward(type, rot, DOWN) ? '|' : ' ';
    }
    if (line == 1 && column < 2) {
        return opensToward(type, rot, LEFT) ? '-' : ' ';
    }
    if (line == 1 && column > 2) {
        return opensToward(type, rot, RIGHT) ? '-' : ' ';
    }
    if (line == 1 && column == 2) {
        if (type == SOURCE) {
            return 'S';
        }
        if (type == BATTERY) {
            return 'B';
        }
        if (isPowered) {
            return '*';
        }
        if (type == STRAIGHT) {
            return (rot % 2 == 0) ? '|' : '-';
        }
        return '+';
    }
    return ' ';
}

// Prints the header of the level screen.
void displayHeader(int level, const char name[], int movesLeft, int score, int hintsLeft) {
    cout << "\n\n============================================================\n";
    cout << " LEVEL " << level << ": " << LEVEL_NAME[level - 1] << "        Player: " << name << "\n";
    cout << " Moves left: " << movesLeft << "/" << LEVEL_MOVES[level - 1]
        << "    Score: " << score << " / " << LEVEL_TARGET[level - 1]
        << "    Hints: " << hintsLeft << "\n";
    cout << "============================================================\n";
}

// Draws the board: 3 text lines per row, 5 characters per cell, numbers on all sides.
void displayBoard(const int type[][COLS], const int rot[][COLS], const bool powered[][COLS]) {
    cout << "\n     ";
    for (int c = 1; c <= COLS; c++) {
        cout << "  " << c << "  ";
    }
    cout << "\n";
    for (int r = 0; r < ROWS; r++) {
        for (int line = 0; line < 3; line++) {
            if (line == 1) {
                cout << "  " << (r + 1) << "  ";
            }
            else {
                cout << "     ";
            }
            for (int c = 0; c < COLS; c++) {
                for (int column = 0; column < 5; column++) {
                    cout << cellSymbol(type[r][c], rot[r][c], powered[r][c], line, column);
                }
            }
            if (line == 1) {
                cout << "  " << (r + 1);
            }
            cout << "\n";
        }
    }
    cout << "     ";
    for (int c = 1; c <= COLS; c++) {
        cout << "  " << c << "  ";
    }
    cout << "\n\n";
}

// Finds the powered cells and draws the board.
void showBoard(const int type[][COLS], const int rot[][COLS]) {
    bool powered[ROWS][COLS];
    int batteries = 0;
    findNetwork(type, rot, powered, batteries);
    displayBoard(type, rot, powered);
}

// The level screen: header, board and the message line.
void displayScreen(int level, const char name[], int movesLeft, int score, int hintsLeft,
    const int type[][COLS], const int rot[][COLS], const char message[]) {
    displayHeader(level, name, movesLeft, score, hintsLeft);
    showBoard(type, rot);
    cout << message << endl;
}

// Prints the command list (the HELP command).
void showHelp() {
    cout << "\nCOMMANDS (capital or small letters both work)" << endl;
    cout << "  R row col          Rotate a tile a quarter turn clockwise.   Example: R 4 2" << endl;
    cout << "  S row col dir      Swap a tile with its neighbour U, D, L or R. Example: S 4 2 R" << endl;
    cout << "  H                  Hint: suggests a good move (limited, does not use a move)" << endl;
    cout << "  HELP               Show this list" << endl;
    cout << "  Q                  Quit the level (asks to confirm)" << endl;
}

// Prints the "How to play" screen.
void showHowToPlay() {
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
    showHelp();
    cout << "\nSYMBOLS" << endl;
    cout << "  S = source (energy starts here)     B = battery (connect it to score)" << endl;
    cout << "  | and - = straight wire   + = corner, T-junction or cross   * = powered wire" << endl;
    cout << "  Two tiles connect only when BOTH have an arm on the side they share." << endl;
}

// ============================================================================
//  HIGH SCORES AND THE FILE
// ============================================================================

// Inserts a score into the table (best first). A new score goes AFTER equal scores.
// Returns false (table unchanged) if the table is full and the score is not better than the last one.
bool addHighScore(char names[][NAME_SIZE], int scores[], int levels[], int& count,
    const char name[], int score, int level) {
    int position = count;
    for (int i = 0; i < count; i++) {
        if (score > scores[i]) {
            position = i;
            break;
        }
    }
    if (position >= MAX_SCORES) {
        return false;
    }
    int last = (count < MAX_SCORES) ? count : MAX_SCORES - 1;
    for (int i = last; i > position; i--) {
        strcpy(names[i], names[i - 1]);
        scores[i] = scores[i - 1];
        levels[i] = levels[i - 1];
    }
    strcpy(names[position], name);
    scores[position] = score;
    levels[position] = level;
    if (count < MAX_SCORES) {
        count++;
    }
    return true;
}

// Prints the high-score table.
void showHighScores(const char names[][NAME_SIZE], const int scores[], const int levels[], int count) {
    cout << "\nHIGH SCORES" << endl;
    if (count == 0) {
        cout << "  No levels completed yet." << endl;
    }
    for (int i = 0; i < count; i++) {
        cout << "  " << (i + 1) << ". " << left << setw(20) << names[i] << right
            << setw(6) << scores[i] << "   level " << levels[i] << endl;
    }
    cout << endl;
}

// Reads the first line of the file: the number of entries (0 to MAX_SCORES).
// Returns false if the line is missing or not a good number.
bool readCountLine(ifstream& in, int& total) {
    char line[LINE_SIZE];
    in.getline(line, LINE_SIZE);
    if (in.fail()) {                     // the file ended early (or the line is too long)
        return false;
    }
    trimSpaces(line);
    return parseInt(line, total) && total <= MAX_SCORES;
}

// Reads one entry: a line with the name, then a line "score level".
// Returns false if anything is missing or wrong.
bool readEntryLines(ifstream& in, char name[], int& score, int& level) {
    char line[LINE_SIZE];
    char tokens[MAX_TOKENS][TOKEN_SIZE];
    in.getline(line, LINE_SIZE);
    if (in.fail()) {
        return false;
    }
    trimSpaces(line);
    if (!isValidName(line)) {
        return false;
    }
    strcpy(name, line);
    in.getline(line, LINE_SIZE);
    if (in.fail()) {
        return false;
    }
    if (splitTokens(line, tokens) != 2 || !parseInt(tokens[0], score) || !parseInt(tokens[1], level)) {
        return false;
    }
    return level >= 1 && level <= LEVELS;
}

// Loads the table from the file. A missing file gives an empty table (returns true).
// A damaged file gives an EMPTY table and returns false: everything is read into temporary
// arrays first, and only a completely good file is copied into the real table.
bool loadHighScores(const char fileName[], char names[][NAME_SIZE], int scores[], int levels[], int& count) {
    count = 0;
    ifstream in(fileName);
    if (!in) {
        return true;
    }
    char tempNames[MAX_SCORES][NAME_SIZE];
    int tempScores[MAX_SCORES];
    int tempLevels[MAX_SCORES];
    int total = 0;
    if (!readCountLine(in, total)) {
        return false;
    }
    for (int i = 0; i < total; i++) {
        if (!readEntryLines(in, tempNames[i], tempScores[i], tempLevels[i])) {
            return false;
        }
    }
    for (int i = 0; i < total; i++) {
        addHighScore(names, scores, levels, count, tempNames[i], tempScores[i], tempLevels[i]);
    }
    return true;
}

// Saves the whole table to the file. Returns false (with a warning) if the file cannot be written.
bool saveHighScores(const char fileName[], const char names[][NAME_SIZE], const int scores[], const int levels[], int count) {
    ofstream out(fileName);
    if (!out) {
        cout << "Warning: could not save the high scores." << endl;
        return false;
    }
    out << count << "\n";
    for (int i = 0; i < count; i++) {
        out << names[i] << "\n" << scores[i] << " " << levels[i] << "\n";
    }
    return true;
}

// ============================================================================
//  COMMANDS AND THE LEVEL
// ============================================================================

// R / ROTATE. Returns true if the move was accepted (a move is used).
bool runRotateCommand(const char tokens[][TOKEN_SIZE], int count, int type[][COLS], int rot[][COLS], char message[]) {
    int row = 0;
    int col = 0;
    if (count != 3 || !parseInt(tokens[1], row) || !parseInt(tokens[2], col)) {
        strcpy(message, "Usage: R row col");
        return false;
    }
    if (!checkRotate(type, row, col, message)) {
        return false;
    }
    doRotate(rot, row - 1, col - 1);
    strcpy(message, "OK. Rotated the tile at row ");
    appendNumber(message, row);
    strcat(message, ", column ");
    appendNumber(message, col);
    strcat(message, ".");
    return true;
}

// S / SWAP. Returns true if the move was accepted (a move is used).
bool runSwapCommand(const char tokens[][TOKEN_SIZE], int count, int type[][COLS], int rot[][COLS], char message[]) {
    const char where[DIRS][14] = { "above", "on the right", "below", "on the left" };
    int row = 0;
    int col = 0;
    int dir = -1;
    if (count == 4) {
        dir = parseDirection(tokens[3]);
    }
    if (count != 4 || !parseInt(tokens[1], row) || !parseInt(tokens[2], col) || dir < 0) {
        strcpy(message, "Usage: S row col U/D/L/R");
        return false;
    }
    if (!checkSwap(type, rot, row, col, dir, message)) {
        return false;
    }
    doSwap(type, rot, row - 1, col - 1, dir);
    strcpy(message, "OK. Swapped the tile at row ");
    appendNumber(message, row);
    strcat(message, ", column ");
    appendNumber(message, col);
    strcat(message, " with the tile ");
    strcat(message, where[dir]);
    strcat(message, ".");
    return true;
}

// H / HINT. Uses one hint (no move). The hint text goes into message.
void runHintCommand(const int type[][COLS], const int rot[][COLS], int& hintsLeft, char message[]) {
    if (hintsLeft == 0) {
        strcpy(message, "No hints left in this level.");
        return;
    }
    hintsLeft--;
    findHint(type, rot, message);
}

// Asks "Quit this level?" Returns true for Y or YES.
bool confirmQuit() {
    char line[LINE_SIZE];
    cout << "Quit this level? Your score will not be saved. (Y/N): ";
    readLine(line);
    trimSpaces(line);
    toUpperText(line);
    return strcmp(line, "Y") == 0 || strcmp(line, "YES") == 0;
}

// Shows the prompt, reads one command and carries it out.
// Returns CMD_MOVE (a move was used), CMD_QUIT (the player quit) or CMD_FREE (nothing used).
// message gets the text to show on the next screen.
int runCommand(int type[][COLS], int rot[][COLS], int& hintsLeft, char message[]) {
    char line[LINE_SIZE];
    char tokens[MAX_TOKENS][TOKEN_SIZE];
    cout << "\nCommands: R row col | S row col U/D/L/R | H = hint | HELP | Q = quit\n> ";
    readLine(line);
    int count = splitTokens(line, tokens);
    if (count == 0) {
        strcpy(message, "Type a command. HELP shows the list.");
        return CMD_FREE;
    }
    for (int i = 0; i < count && i < MAX_TOKENS; i++) {
        toUpperText(tokens[i]);
    }
    const char* word = tokens[0];
    if (strcmp(word, "R") == 0 || strcmp(word, "ROTATE") == 0) {
        return runRotateCommand(tokens, count, type, rot, message) ? CMD_MOVE : CMD_FREE;
    }
    if (strcmp(word, "S") == 0 || strcmp(word, "SWAP") == 0) {
        return runSwapCommand(tokens, count, type, rot, message) ? CMD_MOVE : CMD_FREE;
    }
    if (count == 1 && (strcmp(word, "H") == 0 || strcmp(word, "HINT") == 0)) {
        runHintCommand(type, rot, hintsLeft, message);
    }
    else if (count == 1 && strcmp(word, "HELP") == 0) {
        showHelp();
        strcpy(message, "OK. Those are the commands.");
    }
    else if (count == 1 && (strcmp(word, "Q") == 0 || strcmp(word, "QUIT") == 0)) {
        if (confirmQuit()) {
            return CMD_QUIT;
        }
        strcpy(message, "OK. Back to the game.");
    }
    else {
        strcpy(message, "Unknown command. Type HELP for the list.");
    }
    return CMD_FREE;
}

// After a move: LEVEL_WON if the score reached the target (checked first),
// else LEVEL_LOST if no moves are left, else LEVEL_PLAYING.
int checkLevelEnd(int level, int score, int movesLeft) {
    if (score >= LEVEL_TARGET[level - 1]) {
        return LEVEL_WON;
    }
    if (movesLeft == 0) {
        return LEVEL_LOST;
    }
    return LEVEL_PLAYING;
}

// Prints the summary of a won level.
void showWin(int scoreBeforeBonus, int bonus, int movesLeft, int movesUsed, int bestStage, int cascades) {
    cout << "*** LEVEL COMPLETE! ***" << endl;
    cout << "Score " << scoreBeforeBonus << " + bonus " << bonus << " (" << movesLeft
        << " moves left x " << BONUS_PER_MOVE << ") = " << (scoreBeforeBonus + bonus) << endl;
    cout << "Moves used: " << movesUsed << "   Best stage: " << bestStage
        << " points   Cascades: " << cascades << endl;
}

// Prints the message of a lost level.
void showLoss(int score, int target) {
    cout << "*** OUT OF MOVES ***" << endl;
    cout << "Your score: " << score << "   Target: " << target << endl;
    cout << "No score is saved for a lost level." << endl;
}

// Plays one level. Returns LEVEL_WON, LEVEL_LOST or LEVEL_QUIT.
// finalScore gets the score (including the bonus for a win).
int playLevel(int level, const char name[], int& finalScore) {
    int type[ROWS][COLS];
    int rot[ROWS][COLS];
    int movesLeft = LEVEL_MOVES[level - 1];
    int hintsLeft = LEVEL_HINTS[level - 1];
    int score = 0, bestStage = 0, cascades = 0;
    char message[MESSAGE_SIZE];
    startLevel(level, type, rot);
    strcpy(message, "OK. Build a path from S to a battery B.");
    while (true) {
        displayScreen(level, name, movesLeft, score, hintsLeft, type, rot, message);
        int action = runCommand(type, rot, hintsLeft, message);
        if (action == CMD_QUIT) {
            finalScore = score;
            return LEVEL_QUIT;
        }
        if (action == CMD_FREE) {
            continue;
        }
        movesLeft--;
        int stages = resolveCascades(type, rot, score, bestStage);
        if (stages >= 2) {
            cascades++;
        }
        if (stages == 0) {
            strcat(message, " No circuit yet.");
        }
        int state = checkLevelEnd(level, score, movesLeft);
        if (state != LEVEL_PLAYING) {
            showBoard(type, rot);
        }
        if (state == LEVEL_WON) {
            showWin(score, movesLeft * BONUS_PER_MOVE, movesLeft, LEVEL_MOVES[level - 1] - movesLeft, bestStage, cascades);
            finalScore = score + movesLeft * BONUS_PER_MOVE;
            return LEVEL_WON;
        }
        if (state == LEVEL_LOST) {
            showLoss(score, LEVEL_TARGET[level - 1]);
            finalScore = score;
            return LEVEL_LOST;
        }
    }
}

// Menu option 1: choose a level, play it, and save the score if it is a won level
// that is good enough for the table.
void playFromMenu(const char name[], char hsNames[][NAME_SIZE], int hsScores[], int hsLevels[], int& hsCount) {
    cout << "\nCHOOSE A LEVEL" << endl;
    for (int i = 0; i < LEVELS; i++) {
        cout << "  " << (i + 1) << "  " << left << setw(14) << LEVEL_NAME[i] << right
            << "moves " << LEVEL_MOVES[i] << "   target " << setw(4) << LEVEL_TARGET[i]
            << "   hints " << LEVEL_HINTS[i] << endl;
    }
    cout << "  0  Back" << endl;
    int level = readMenuChoice(0, LEVELS);
    if (level == 0) {
        return;
    }
    int finalScore = 0;
    int result = playLevel(level, name, finalScore);
    if (result == LEVEL_QUIT) {
        cout << "Level abandoned." << endl;
    }
    else if (result == LEVEL_WON && addHighScore(hsNames, hsScores, hsLevels, hsCount, name, finalScore, level)) {
        saveHighScores(HIGHSCORE_FILE, hsNames, hsScores, hsLevels, hsCount);
        cout << "Your score is in the high-score table!" << endl;
    }
}

// The main menu loop. Returns when the player chooses 0 (Exit).
void runMainMenu(const char name[], char hsNames[][NAME_SIZE], int hsScores[], int hsLevels[], int& hsCount) {
    int choice = -1;
    while (choice != 0) {
        cout << "MAIN MENU" << endl;
        cout << "  1  Play a level" << endl;
        cout << "  2  How to play" << endl;
        cout << "  3  High scores" << endl;
        cout << "  0  Exit" << endl;
        choice = readMenuChoice(0, 3);
        if (choice == 1) {
            playFromMenu(name, hsNames, hsScores, hsLevels, hsCount);
        }
        else if (choice == 2) {
            showHowToPlay();
        }
        else if (choice == 3) {
            showHighScores(hsNames, hsScores, hsLevels, hsCount);
        }
    }
    cout << "Good Bye!" << endl;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
