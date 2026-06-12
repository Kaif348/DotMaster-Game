#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <climits>
#include <iomanip>

using namespace std;

//  PLAYER CLASS..........
class Player {
public:
    string name;
    int    score;
    bool   isAI;

    Player() : name(""), score(0), isAI(false) {}
    Player(const string& n, bool ai = false) : name(n), score(0), isAI(ai) {}

    void addPoint() { score++; }
    void reset() { score = 0; }
};

//  SCOREBOARD CLASS..........
class ScoreBoard {
public:
    void display(const Player& p1, const Player& p2) const {
        cout << "\n";
        cout << "+==============================+\n";
        cout << "|      GLOBAL SCOREBOARD       |\n";
        cout << "+==============================+\n";
        cout << "|  " << left << setw(15) << p1.name
            << "  :  " << setw(4) << p1.score << "       |\n";
        cout << "|  " << left << setw(15) << p2.name
            << "  :  " << setw(4) << p2.score << "       |\n";
        cout << "+==============================+\n";
    }
};

//  BOARD CLASS............
class Board {
public:
    int N;
    vector<vector<bool>> hLines;   
    vector<vector<bool>> vLines;   
    vector<vector<int>>  boxOwner; 

    Board() : N(0) {}

    Board(int n) : N(n),
        hLines(n + 1, vector<bool>(n, false)),
        vLines(n, vector<bool>(n + 1, false)),
        boxOwner(n, vector<int>(n, 0))
    {
    }

    // Draw a line; returns number of boxes completed
    int drawLine(char type, int row, int col, int playerID) {
        if (type == 'H') hLines[row][col] = true;
        else             vLines[row][col] = true;
        return checkAndClaimBoxes(playerID);
    }

    bool lineExists(char type, int row, int col) const {
        if (type == 'H') return hLines[row][col];
        return vLines[row][col];
    }

    bool isValidMove(char type, int row, int col) const {
        if (type == 'H')
            return (row >= 0 && row <= N && col >= 0 && col < N);
        return (row >= 0 && row < N && col >= 0 && col <= N);
    }

    int totalLines() const { return 2 * N * (N + 1); }

    int linesDrawn() const {
        int cnt = 0;
        for (int r = 0; r <= N; r++)
            for (int c = 0; c < N; c++)
                if (hLines[r][c]) cnt++;
        for (int r = 0; r < N; r++)
            for (int c = 0; c <= N; c++)
                if (vLines[r][c]) cnt++;
        return cnt;
    }

    bool isFull() const { return linesDrawn() == totalLines(); }

    // Display the board using plain ASCII
    void display() const {
        cout << "\n";
        for (int r = 0; r <= N; r++) {
            // Row of dots and horizontal lines
            for (int c = 0; c < N; c++) {
                cout << "*";
                cout << (hLines[r][c] ? "---" : "   ");
            }
            cout << "*\n";

            // Row of vertical lines and box contents
            if (r < N) {
                for (int c = 0; c <= N; c++) {
                    cout << (vLines[r][c] ? "|" : " ");
                    if (c < N) {
                        int owner = boxOwner[r][c];
                        if (owner == 1) cout << " 1 ";
                        else if (owner == 2) cout << " 2 ";
                        else                 cout << "   ";
                    }
                }
                cout << "\n";
            }
        }
        cout << "\n";
    }

    int countBoxes(int playerID) const {
        int cnt = 0;
        for (int r = 0; r < N; r++)
            for (int c = 0; c < N; c++)
                if (boxOwner[r][c] == playerID) cnt++;
        return cnt;
    }

private:
    int checkAndClaimBoxes(int playerID) {
        int completed = 0;
        for (int r = 0; r < N; r++)
            for (int c = 0; c < N; c++)
                if (boxOwner[r][c] == 0 && isBoxComplete(r, c)) {
                    boxOwner[r][c] = playerID;
                    completed++;
                }
        return completed;
    }

    bool isBoxComplete(int r, int c) const {
        return hLines[r][c] &&
            hLines[r + 1][c] &&
            vLines[r][c] &&
            vLines[r][c + 1];
    }
};

//  MOVE STRUCT............
struct Move {
    char type;   // 'H' or 'V'
    int  row, col;
};

//  AI CLASS  (Player: DotMaster using Minimax algorithm with depth 2)
class AI
{
public:
    int aiPlayerID;        // Three public Data Members
    int humanPlayerID;
    int maxDepth;

    AI(int aiID, int humanID, int depth = 2) : aiPlayerID(aiID), humanPlayerID(humanID), maxDepth(depth)
    {    // Constructor using initializer list and maxDepth has a default parameter
    }

    Move getBestMove(const Board& board)
    {
        vector<Move> moves = getAvailableMoves(board);     // storing all available moves inside a vector of Move type

        // Greedy: loops through every available move in moves vector and check if any box can be completed
        for (auto& m : moves)   // loop varible is m, & because we aren't copying
        {
            Board copy = board;
            int gained = copy.drawLine(m.type, m.row, m.col, aiPlayerID);
            if (gained > 0) return m;   // returns m if it can complete any box
        }

        // Minimax for strategic play
        int  bestScore = INT_MIN;
        Move bestMove = moves[0];

        for (auto& m : moves)
        {
            Board copy = board;
            int gained = copy.drawLine(m.type, m.row, m.col, aiPlayerID);
            int score = (gained > 0)
                ? gained + minimax(copy, maxDepth - 1, true)
                : minimax(copy, maxDepth - 1, false);
            if (score > bestScore) {
                bestScore = score;
                bestMove = m;
            }
        }
        return bestMove;
    }

private:
    vector<Move> getAvailableMoves(const Board& b) const
    {
        vector<Move> moves;
        for (int r = 0; r <= b.N; r++)
            for (int c = 0; c < b.N; c++)
                if (!b.hLines[r][c])
                    moves.push_back({ 'H', r, c });     // pushing back all empty lines
        for (int r = 0; r < b.N; r++)
            for (int c = 0; c <= b.N; c++)
                if (!b.vLines[r][c])
                    moves.push_back({ 'V', r, c });
        return moves;
    }

    int evaluate(const Board& b) const
    {
        return b.countBoxes(aiPlayerID) - b.countBoxes(humanPlayerID);
    }

    int minimax(Board board, int depth, bool isMaximising)  // A recursive function that simulates a gametree.
    {
        if (depth == 0 || board.isFull())   // if we've reached max depth OR board is full.
            return evaluate(board);

        vector<Move> moves = getAvailableMoves(board);  // gets all empty spots on the board where someone can play.
        int currentID = isMaximising ? aiPlayerID : humanPlayerID;

        if (isMaximising)    // isMaximizing is a flag to know whether AI Player is playing or not
        {
            int best = INT_MIN;
            for (auto& m : moves)
            {
                Board copy = board;
                int gained = copy.drawLine(m.type, m.row, m.col, currentID);

                // If move earned points: Add those points to whatever happens next, and it's still AI's turn.
                // If move earned 0 points: No points added, and now it's Human's turn.
                int score = (gained > 0)
                    ? gained + minimax(copy, depth - 1, true)   // recursive call
                    : minimax(copy, depth - 1, false);
                best = max(best, score);
            }
            return best;
        }
        else
        {
            int best = INT_MAX;
            for (auto& m : moves)
            {
                Board copy = board;
                int gained = copy.drawLine(m.type, m.row, m.col, currentID);
                int score = (gained > 0)
                    ? -gained + minimax(copy, depth - 1, false)
                    : minimax(copy, depth - 1, true);
                best = min(best, score);
            }
            return best;
        }
    }

   
};

//  GAME CLASS............
class Game {
private:
    Player     player1, player2;
    Board      board;
    ScoreBoard scoreboard;
    bool       isHumanVsAI;
    AI* ai;
    int        currentTurn;   // 1 or 2

public:
    Game() : isHumanVsAI(false), ai(nullptr), currentTurn(1) {}
    ~Game() { delete ai; }

    void setup() {
        printBanner();
        int gridSize = chooseGrid();
        board = Board(gridSize);

        int mode = chooseMode();
        isHumanVsAI = (mode == 2);

        getPlayerNames();

        if (isHumanVsAI)
            ai = new AI(2, 1, 2);

        currentTurn = 1;
    }

    void run() {
        cout << "\n*** Game Start! Good luck! ***\n";
        printMoveGuide();

        while (!board.isFull()) {
            scoreboard.display(player1, player2);
            board.display();

            Player& current = (currentTurn == 1) ? player1 : player2;
            cout << "--- " << current.name << "'s turn ---\n";

            int boxesMade = 0;

            if (current.isAI)
                boxesMade = doAITurn();
            else
                boxesMade = doHumanTurn(currentTurn);

            if (boxesMade > 0) {
                cout << "*** " << current.name << " completed "
                    << boxesMade << " box(es)! Extra turn! ***\n";
                // currentTurn stays the same (extra turn)
            }
            else {
                currentTurn = (currentTurn == 1) ? 2 : 1;
            }
        }

        announceWinner();
    }

private:
    int doHumanTurn(int playerID) {
        char type;
        int  row, col;

        while (true) {
            cout << "Enter move (H/V row col): ";
            cin >> type >> row >> col;
            type = toupper(type);

            if (type != 'H' && type != 'V') {
                cout << "  Invalid type! Use H or V.\n";
                continue;
            }
            if (!board.isValidMove(type, row, col)) {
                cout << "  Out of range! Check the guide above.\n";
                continue;
            }
            if (board.lineExists(type, row, col)) {
                cout << "  Line already drawn! Choose another.\n";
                continue;
            }
            break;
        }

        int boxes = board.drawLine(type, row, col, playerID);
        Player& p = (playerID == 1) ? player1 : player2;
        for (int i = 0; i < boxes; i++) p.addPoint();
        return boxes;
    }

    int doAITurn() {
        cout << "  DotMaster is thinking...\n";
        Move m = ai->getBestMove(board);
        cout << "  DotMaster plays: " << m.type
            << " " << m.row << " " << m.col << "\n";
        int boxes = board.drawLine(m.type, m.row, m.col, 2);
        for (int i = 0; i < boxes; i++) player2.addPoint();
        return boxes;
    }

    void announceWinner() {
        scoreboard.display(player1, player2);
        board.display();
        cout << "\n============================\n";
        cout << "         GAME OVER!         \n";
        cout << "============================\n";
        if (player1.score > player2.score)
            cout << "WINNER: " << player1.name << "!\n";
        else if (player2.score > player1.score)
            cout << "WINNER: " << player2.name << "!\n";
        else
            cout << "It's a TIE!\n";
        cout << "============================\n\n";
    }

    void printBanner() const {
        cout << "\n";
        cout << "+=======================================+\n";
        cout << "|          DOTS AND BOXES               |\n";
        cout << "|          CS-112 OOP Project           |\n";
        cout << "+=======================================+\n\n";
    }

    int chooseGrid() {
        cout << "Select Grid Size:\n";
        cout << "  1. 3x3\n";
        cout << "  2. 5x5\n";
        cout << "  3. 7x7\n";
        cout << "Choice (1-3): ";
        int c; cin >> c;
        switch (c) {
        case 1: return 3;
        case 2: return 5;
        case 3: return 7;
        default:
            cout << "Invalid choice, defaulting to 3x3.\n";
            return 3;
        }
    }

    int chooseMode() {
        cout << "\nSelect Game Mode:\n";
        cout << "  1. Human VS Human\n";
        cout << "  2. Human VS AI (DotMaster)\n";
        cout << "Choice (1-2): ";
        int c; cin >> c;
        if (c != 1 && c != 2) {
            cout << "Invalid choice, defaulting to Human VS Human.\n";
            return 1;
        }
        return c;
    }

    void getPlayerNames() {
        cout << "\nEnter name for Player 1: ";
        cin >> player1.name;
        player1.isAI = false;

        if (isHumanVsAI) {
            player2.name = "DotMaster";
            player2.isAI = true;
            cout << "Player 2 is set to: DotMaster (AI)\n";
        }
        else {
            cout << "Enter name for Player 2: ";
            cin >> player2.name;
            player2.isAI = false;
        }
    }

    void printMoveGuide() const {
        cout << "\nHOW TO INPUT A MOVE:\n";
        cout << "  H = Horizontal line,  V = Vertical line\n";
        cout << "  Horizontal (H): row 0.." << board.N
            << ",  col 0.." << board.N - 1 << "\n";
        cout << "  Vertical   (V): row 0.." << board.N - 1
            << ",  col 0.." << board.N << "\n";
        cout << "  Example:  H 0 0  -> top-left horizontal line\n";
        cout << "            V 0 0  -> leftmost vertical line\n\n";
    }
};

//  MAIN FUNCTION...........
int main() {
    char again = 'y';
    while (tolower(again) == 'y') {
        Game game;
        game.setup();
        game.run();
        cout << "Play again? (y/n): ";
        cin >> again;
    }
    cout << "Thanks for playing Dots and Boxes!\n";
    return 0;
}