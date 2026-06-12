#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <string>
#include <algorithm>
#include <climits>
#include <sstream>
#include <cmath>
using namespace std;

// ─────────────────────────────────────────
//  COLOUR PALETTE
// ─────────────────────────────────────────
namespace Palette {
    const sf::Color Background(sf::Uint8(15), sf::Uint8(15), sf::Uint8(30));
    const sf::Color Panel(sf::Uint8(25), sf::Uint8(25), sf::Uint8(50));
    const sf::Color PanelBorder(sf::Uint8(60), sf::Uint8(60), sf::Uint8(110));
    const sf::Color DotColor(sf::Uint8(230), sf::Uint8(230), sf::Uint8(255));
    const sf::Color LineIdle(sf::Uint8(50), sf::Uint8(50), sf::Uint8(80));
    const sf::Color LineP1(sf::Uint8(80), sf::Uint8(200), sf::Uint8(255));
    const sf::Color LineP2(sf::Uint8(255), sf::Uint8(100), sf::Uint8(160));
    const sf::Color BoxP1(sf::Uint8(80), sf::Uint8(200), sf::Uint8(255), sf::Uint8(55));
    const sf::Color BoxP2(sf::Uint8(255), sf::Uint8(100), sf::Uint8(160), sf::Uint8(55));
    const sf::Color TextMain(sf::Uint8(220), sf::Uint8(220), sf::Uint8(255));
    const sf::Color TextDim(sf::Uint8(110), sf::Uint8(110), sf::Uint8(160));
    const sf::Color Gold(sf::Uint8(255), sf::Uint8(215), sf::Uint8(80));
    const sf::Color White(sf::Uint8(255), sf::Uint8(255), sf::Uint8(255));
    const sf::Color ButtonNormal(sf::Uint8(50), sf::Uint8(50), sf::Uint8(90));
    const sf::Color ButtonHover(sf::Uint8(90), sf::Uint8(90), sf::Uint8(150));
}

// ─────────────────────────────────────────
//  PLAYER
// ─────────────────────────────────────────
class Player {
public:
    string name; int score; bool isAI;
    Player() : name(""), score(0), isAI(false) {}
    Player(const string& n, bool ai = false) : name(n), score(0), isAI(ai) {}
    void addPoint() { score++; }
};

// ─────────────────────────────────────────
//  BOARD
// ─────────────────────────────────────────
class Board {
public:
    int N;
    vector<vector<bool>> hLines, vLines;
    vector<vector<int>>  boxOwner;

    Board() : N(0) {}
    Board(int n) : N(n),
        hLines(n + 1, vector<bool>(n, false)),
        vLines(n, vector<bool>(n + 1, false)),
        boxOwner(n, vector<int>(n, 0)) {
    }

    int drawLine(char type, int row, int col, int pid) {
        if (type == 'H') hLines[row][col] = true; else vLines[row][col] = true;
        return checkBoxes(pid);
    }
    bool lineExists(char type, int row, int col) const {
        return (type == 'H') ? hLines[row][col] : vLines[row][col];
    }
    int totalLines() const { return 2 * N * (N + 1); }
    int linesDrawn() const {
        int c = 0;
        for (int r = 0;r <= N;r++) for (int col = 0;col < N;col++)  if (hLines[r][col]) c++;
        for (int r = 0;r < N;r++)  for (int col = 0;col <= N;col++) if (vLines[r][col]) c++;
        return c;
    }
    bool isFull() const { return linesDrawn() == totalLines(); }
    int countBoxes(int pid) const {
        int c = 0;
        for (int r = 0;r < N;r++) for (int col = 0;col < N;col++) if (boxOwner[r][col] == pid) c++;
        return c;
    }
private:
    int checkBoxes(int pid) {
        int done = 0;
        for (int r = 0;r < N;r++) for (int c = 0;c < N;c++)
            if (boxOwner[r][c] == 0 && hLines[r][c] && hLines[r + 1][c] && vLines[r][c] && vLines[r][c + 1])
            {
                boxOwner[r][c] = pid; done++;
            }
        return done;
    }
};

// ─────────────────────────────────────────
//  MOVE
// ─────────────────────────────────────────
struct Move { char type; int row, col; };

// ─────────────────────────────────────────
//  AI  (minimax depth 2)
// ─────────────────────────────────────────
class AI {
public:
    int aiID, humID, maxD;
    AI(int a, int h, int d = 2) : aiID(a), humID(h), maxD(d) {}

    Move getBestMove(const Board& b) {
        vector<Move> moves = available(b);
        // grab any immediate box completion
        for (auto& m : moves) {
            Board c = b; if (c.drawLine(m.type, m.row, m.col, aiID) > 0) return m;
        }
        int best = INT_MIN; Move bm = moves[0];
        for (auto& m : moves) {
            Board c = b; int g = c.drawLine(m.type, m.row, m.col, aiID);
            int sc = g > 0 ? g + minimax(c, maxD - 1, true) : minimax(c, maxD - 1, false);
            if (sc > best) { best = sc; bm = m; }
        }
        return bm;
    }
private:
    int eval(const Board& b) const { return b.countBoxes(aiID) - b.countBoxes(humID); }
    int minimax(Board b, int d, bool isMax) {
        if (d == 0 || b.isFull()) return eval(b);
        vector<Move> moves = available(b);
        int cur = isMax ? aiID : humID;
        if (isMax) {
            int best = INT_MIN;
            for (auto& m : moves) {
                Board c = b; int g = c.drawLine(m.type, m.row, m.col, cur);
                best = max(best, g > 0 ? g + minimax(c, d - 1, true) : minimax(c, d - 1, false));
            }
            return best;
        }
        else {
            int best = INT_MAX;
            for (auto& m : moves) {
                Board c = b; int g = c.drawLine(m.type, m.row, m.col, cur);
                best = min(best, g > 0 ? -g + minimax(c, d - 1, false) : minimax(c, d - 1, true));
            }
            return best;
        }
    }
    vector<Move> available(const Board& b) const {
        vector<Move> mv;
        for (int r = 0;r <= b.N;r++) for (int c = 0;c < b.N;c++)  if (!b.hLines[r][c]) mv.push_back({ 'H',r,c });
        for (int r = 0;r < b.N;r++)  for (int c = 0;c <= b.N;c++) if (!b.vLines[r][c]) mv.push_back({ 'V',r,c });
        return mv;
    }
};

// ─────────────────────────────────────────
//  HELPERS
// ─────────────────────────────────────────
sf::RectangleShape mkRect(float x, float y, float w, float h,
    sf::Color fill, sf::Color out = sf::Color::Transparent, float th = 0.f)
{
    sf::RectangleShape r({ w,h }); r.setPosition(x, y);
    r.setFillColor(fill); r.setOutlineColor(out); r.setOutlineThickness(th);
    return r;
}

struct Button {
    sf::RectangleShape shape; sf::Text label;
    void setup(float x, float y, float w, float h, const string& txt, sf::Font& f, unsigned sz = 20) {
        shape = mkRect(x, y, w, h, Palette::ButtonNormal, Palette::PanelBorder, 1.5f);
        label.setFont(f); label.setString(txt); label.setCharacterSize(sz);
        label.setFillColor(Palette::TextMain);
        sf::FloatRect b = label.getLocalBounds();
        label.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
        label.setPosition(x + w / 2.f, y + h / 2.f);
    }
    void update(sf::Vector2i m) {
        bool h = shape.getGlobalBounds().contains((float)m.x, (float)m.y);
        shape.setFillColor(h ? Palette::ButtonHover : Palette::ButtonNormal);
    }
    bool clicked(sf::Event& e) const {
        if (e.type == sf::Event::MouseButtonReleased && e.mouseButton.button == sf::Mouse::Left)
            return shape.getGlobalBounds().contains((float)e.mouseButton.x, (float)e.mouseButton.y);
        return false;
    }
    void draw(sf::RenderWindow& w) { w.draw(shape); w.draw(label); }
};

// ─────────────────────────────────────────
//  SOUND GENERATOR  (no audio files needed)
// ─────────────────────────────────────────
sf::SoundBuffer makeTone(float freq, float dur, float vol = 0.5f, unsigned sr = 44100) {
    unsigned n = (unsigned)(sr * dur);
    vector<sf::Int16> s(n);
    for (unsigned i = 0;i < n;i++) {
        float t = (float)i / sr, env = 1.f - t / dur;
        s[i] = (sf::Int16)(vol * env * sin(2.f * 3.14159265f * freq * t) * 32767.f);
    }
    sf::SoundBuffer buf; buf.loadFromSamples(s.data(), n, 1, sr);
    return buf;
}

// ─────────────────────────────────────────
//  CONFETTI PARTICLE
// ─────────────────────────────────────────
struct Confetti {
    sf::RectangleShape shape; sf::Vector2f vel; float rotSpd, life, maxLife;
    Confetti(float x, float y) {
        float w = 6.f + rand() % 8, h = 3.f + rand() % 5;
        shape.setSize({ w,h }); shape.setPosition(x, y); shape.setOrigin(w / 2.f, h / 2.f);
        shape.setFillColor(sf::Color(sf::Uint8(80 + rand() % 175), sf::Uint8(80 + rand() % 175), sf::Uint8(80 + rand() % 175)));
        float angle = (rand() % 360) * 3.14159f / 180.f, speed = 150.f + rand() % 250;
        vel = { cos(angle) * speed, -fabs(sin(angle) * speed) - 100.f };
        rotSpd = -300.f + rand() % 600; maxLife = 2.5f + (rand() % 100) / 100.f; life = maxLife;
    }
    void update(float dt) {
        vel.y += 400.f * dt; shape.move(vel * dt); shape.rotate(rotSpd * dt); life -= dt;
        sf::Color c = shape.getFillColor();
        c.a = (sf::Uint8)max(0.f, 255.f * (life / maxLife)); shape.setFillColor(c);
    }
    bool dead() const { return life <= 0.f; }
};

// ─────────────────────────────────────────
//  GAME CLASS
// ─────────────────────────────────────────
class Game {
public:
    static const int WIN_W = 1100, WIN_H = 780, PANEL_W = 280;
    int CELL = 0, MARGIN_X = 0, MARGIN_Y = 0, DOT_R = 7;

    enum class Screen { MENU, GRID_SELECT, NAME_INPUT, PLAYING, GAME_OVER };
    Screen screen = Screen::MENU;

    Player player1, player2;
    Board  board;
    bool   isHumanVsAI = false;
    AI* ai = nullptr;
    int    currentTurn = 1, gridSize = 3, gameMode = 1, nameStep = 0;
    string inputBuffer, statusMsg, flashMsg;
    float  flashTimer = 0.f;
    bool   aiPending = false;
    sf::Clock aiClock;

    sf::RenderWindow window;
    sf::Font         font;
    Button btnHvH, btnHvAI, btn3, btn5, btn7, btnConfirm, btnRestart;
    bool hoverValid = false; char hoverType = 'H'; int hoverRow = 0, hoverCol = 0;

    sf::SoundBuffer bufLine, bufScore, bufWin, bufTie;
    sf::Sound       sound;
    vector<Confetti> confetti;

    // ── Constructor ───────────────────────
    Game() : window(sf::VideoMode(WIN_W, WIN_H), "Dots and Boxes",
        sf::Style::Titlebar | sf::Style::Close)
    {
        window.setFramerateLimit(60);
        if (!font.loadFromFile("arial.ttf"))
            if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf"))
                font.loadFromFile("C:/Windows/Fonts/calibri.ttf");

        bufLine = makeTone(440.f, 0.08f, 0.3f);
        bufScore = makeTone(880.f, 0.35f, 0.5f);
        bufWin = makeTone(523.f, 0.60f, 0.6f);
        bufTie = makeTone(330.f, 0.50f, 0.4f);

        setupMenuBtns();
    }
    ~Game() { delete ai; }

    // ─────────────────────────────────────
    //  MAIN LOOP
    // ─────────────────────────────────────
    void run() {
        sf::Clock dt;
        while (window.isOpen()) {
            float d = dt.restart().asSeconds();
            flashTimer = max(0.f, flashTimer - d);

            // update confetti
            for (auto& c : confetti) c.update(d);
            confetti.erase(remove_if(confetti.begin(), confetti.end(),
                [](const Confetti& c) {return c.dead();}), confetti.end());

            // AI turn — reset BEFORE executing so extra turns reschedule cleanly
            if (screen == Screen::PLAYING && aiPending &&
                aiClock.getElapsedTime().asSeconds() > 0.55f) {
                aiPending = false;
                executeAIMove();
            }

            sf::Event e;
            while (window.pollEvent(e)) {
                if (e.type == sf::Event::Closed) window.close();
                handleEvent(e);
            }

            window.clear(Palette::Background);
            drawBg();
            switch (screen) {
            case Screen::MENU:        drawMenu();      break;
            case Screen::GRID_SELECT: drawGridSel();   break;
            case Screen::NAME_INPUT:  drawNameInput(); break;
            case Screen::PLAYING:     drawGame();      break;
            case Screen::GAME_OVER:   drawGameOver();  break;
            }
            window.display();
        }
    }

private:
    // ─────────────────────────────────────
    //  EVENTS
    // ─────────────────────────────────────
    void handleEvent(sf::Event& e) {
        sf::Vector2i m = sf::Mouse::getPosition(window);
        switch (screen) {
        case Screen::MENU:        handleMenu(e, m);      break;
        case Screen::GRID_SELECT: handleGridSel(e, m);   break;
        case Screen::NAME_INPUT:  handleNameIn(e, m);    break;
        case Screen::PLAYING:     handlePlaying(e, m);   break;
        case Screen::GAME_OVER:   handleGameOver(e, m);  break;
        }
    }

    // ─────────────────────────────────────
    //  STARFIELD
    // ─────────────────────────────────────
    void drawBg() {
        static vector<sf::CircleShape> stars;
        if (stars.empty()) {
            srand(42);
            for (int i = 0;i < 120;i++) {
                sf::CircleShape s(rand() % 2 == 0 ? 0.7f : 1.2f);
                s.setPosition((float)(rand() % WIN_W), (float)(rand() % WIN_H));
                s.setFillColor(sf::Color(sf::Uint8(100), sf::Uint8(100), sf::Uint8(160),
                    (sf::Uint8)(60 + rand() % 80)));
                stars.push_back(s);
            }
        }
        for (auto& s : stars) window.draw(s);
    }

    // ─────────────────────────────────────
    //  MENU
    // ─────────────────────────────────────
    void setupMenuBtns() {
        float cx = WIN_W / 2.f;
        btnHvH.setup(cx - 150, 420, 300, 55, "Human  vs  Human", font, 22);
        btnHvAI.setup(cx - 150, 495, 300, 55, "Human  vs  DotMaster (AI)", font, 20);
    }
    void handleMenu(sf::Event& e, sf::Vector2i m) {
        btnHvH.update(m); btnHvAI.update(m);
        if (btnHvH.clicked(e)) { gameMode = 1; screen = Screen::GRID_SELECT; setupGridBtns(); }
        if (btnHvAI.clicked(e)) { gameMode = 2; screen = Screen::GRID_SELECT; setupGridBtns(); }
    }
    void drawMenu() {
        drawTC("DOTS  &  BOXES", WIN_W / 2.f, 210, 64, Palette::Gold);
        drawTC("Select Game Mode", WIN_W / 2.f, 370, 26, Palette::TextMain);
        btnHvH.draw(window); btnHvAI.draw(window);
        drawTC("Hover near a line to preview it.", WIN_W / 2.f, 600, 16, Palette::TextDim);
    }

    // ─────────────────────────────────────
    //  GRID SELECT
    // ─────────────────────────────────────
    void setupGridBtns() {
        float cx = WIN_W / 2.f;
        btn3.setup(cx - 220, 420, 130, 55, "3 x 3", font, 22);
        btn5.setup(cx - 65, 420, 130, 55, "5 x 5", font, 22);
        btn7.setup(cx + 90, 420, 130, 55, "7 x 7", font, 22);
    }
    void handleGridSel(sf::Event& e, sf::Vector2i m) {
        btn3.update(m); btn5.update(m); btn7.update(m);
        if (btn3.clicked(e)) { gridSize = 3; goNameInput(); }
        if (btn5.clicked(e)) { gridSize = 5; goNameInput(); }
        if (btn7.clicked(e)) { gridSize = 7; goNameInput(); }
    }
    void drawGridSel() {
        drawTC("DOTS  &  BOXES", WIN_W / 2.f, 200, 56, Palette::Gold);
        drawTC("Choose Grid Size", WIN_W / 2.f, 350, 28, Palette::TextMain);
        btn3.draw(window); btn5.draw(window); btn7.draw(window);
    }

    // ─────────────────────────────────────
    //  NAME INPUT
    // ─────────────────────────────────────
    void goNameInput() {
        nameStep = 0; inputBuffer = ""; player1 = Player(); player2 = Player();
        btnConfirm.setup(WIN_W / 2.f - 80, 500, 160, 50, "Confirm", font, 22);
        screen = Screen::NAME_INPUT;
    }
    void handleNameIn(sf::Event& e, sf::Vector2i m) {
        btnConfirm.update(m);
        if (e.type == sf::Event::TextEntered) {
            sf::Uint32 c = e.text.unicode;
            if (c == 8 && !inputBuffer.empty()) inputBuffer.pop_back();
            else if (c == 13) confirmName();
            else if (c >= 32 && c < 127 && inputBuffer.size() < 14) inputBuffer += (char)c;
        }
        if (btnConfirm.clicked(e)) confirmName();
    }
    void confirmName() {
        string t = inputBuffer;
        while (!t.empty() && t.back() == ' ') t.pop_back();
        if (t.empty()) return;
        if (nameStep == 0) {
            player1.name = t; player1.isAI = false; inputBuffer = "";
            if (gameMode == 2) { player2 = Player("DotMaster", true); startGame(); }
            else nameStep = 1;
        }
        else {
            player2.name = t; player2.isAI = false; inputBuffer = ""; startGame();
        }
    }
    void drawNameInput() {
        float cx = WIN_W / 2.f;
        drawTC("DOTS  &  BOXES", cx, 160, 52, Palette::Gold);
        drawTC(nameStep == 0 ? "Enter name for Player 1:" : "Enter name for Player 2:",
            cx, 340, 26, Palette::TextMain);
        window.draw(mkRect(cx - 160, 385, 320, 52, Palette::Panel, Palette::PanelBorder, 2.f));
        drawTC(inputBuffer + "|", cx, 410, 24, Palette::White);
        btnConfirm.draw(window);
        if (gameMode == 2 && nameStep == 0)
            drawTC("Player 2 will be: DotMaster (AI)", cx, 575, 17, Palette::TextDim);
    }

    // ─────────────────────────────────────
    //  START GAME
    // ─────────────────────────────────────
    void startGame() {
        board = Board(gridSize); isHumanVsAI = (gameMode == 2);
        currentTurn = 1; aiPending = false; confetti.clear();
        delete ai; ai = nullptr;
        if (isHumanVsAI) ai = new AI(2, 1, 2);
        int pw = WIN_W - PANEL_W, ph = WIN_H;
        int mc = min((pw - 120) / gridSize, (ph - 120) / gridSize);
        CELL = min(mc, 110);
        MARGIN_X = (pw - CELL * gridSize) / 2;
        MARGIN_Y = (ph - CELL * gridSize) / 2;
        btnRestart.setup(WIN_W - PANEL_W + 20, WIN_H - 70, PANEL_W - 40, 46, "Restart", font, 20);
        statusMsg = player1.name + "'s turn";
        screen = Screen::PLAYING;
    }

    // ─────────────────────────────────────
    //  PLAYING
    // ─────────────────────────────────────
    void handlePlaying(sf::Event& e, sf::Vector2i m) {
        btnRestart.update(m);
        if (btnRestart.clicked(e)) {
            confetti.clear(); screen = Screen::MENU; setupMenuBtns(); return;
        }
        hoverValid = false;
        if (!board.isFull()) detectHover(m.x, m.y);
        if (e.type == sf::Event::MouseButtonReleased &&
            e.mouseButton.button == sf::Mouse::Left && !aiPending) {
            Player& cur = (currentTurn == 1) ? player1 : player2;
            if (!cur.isAI && hoverValid)
                applyMove(hoverType, hoverRow, hoverCol, currentTurn);
        }
    }

    void detectHover(int mx, int my) {
        float th = CELL * 0.25f;
        for (int r = 0;r <= board.N;r++) for (int c = 0;c < board.N;c++) {
            if (board.hLines[r][c]) continue;
            float x1 = MARGIN_X + c * CELL, x2 = x1 + CELL, y = MARGIN_Y + r * CELL;
            if (mx >= x1 && mx <= x2 && fabs(my - y) < th) {
                hoverValid = true; hoverType = 'H'; hoverRow = r; hoverCol = c; return;
            }
        }
        for (int r = 0;r < board.N;r++) for (int c = 0;c <= board.N;c++) {
            if (board.vLines[r][c]) continue;
            float x = MARGIN_X + c * CELL, y1 = MARGIN_Y + r * CELL, y2 = y1 + CELL;
            if (my >= y1 && my <= y2 && fabs(mx - x) < th) {
                hoverValid = true; hoverType = 'V'; hoverRow = r; hoverCol = c; return;
            }
        }
    }

    // ─────────────────────────────────────
    //  APPLY MOVE  (AI freeze fix here)
    // ─────────────────────────────────────
    void applyMove(char type, int row, int col, int pid) {
        int boxes = board.drawLine(type, row, col, pid);
        Player& p = (pid == 1) ? player1 : player2;
        for (int i = 0;i < boxes;i++) p.addPoint();

        if (board.isFull()) {
            sound.setBuffer(player1.score != player2.score ? bufWin : bufTie);
            sound.play(); spawnConfetti(); screen = Screen::GAME_OVER; return;
        }

        if (boxes > 0) {
            // box scored — same player gets extra turn
            sound.setBuffer(bufScore); sound.play();
            flashMsg = p.name + " scored " + to_string(boxes) + "! Extra turn!";
            flashTimer = 2.f;
            statusMsg = p.name + "'s turn (extra!)";
            // FIX: always reschedule AI properly on extra turn
            if (currentTurn == 2 && isHumanVsAI) {
                aiPending = false;   // reset first so clock restarts cleanly
                schedAI();
            }
        }
        else {
            // no box — switch turns
            sound.setBuffer(bufLine); sound.play();
            currentTurn = (currentTurn == 1) ? 2 : 1;
            Player& nx = (currentTurn == 1) ? player1 : player2;
            statusMsg = nx.name + "'s turn";
            if (nx.isAI) schedAI();
        }
    }

    // FIX: only schedule if not already pending
    void schedAI() {
        aiPending = true;
        aiClock.restart();
        statusMsg = "DotMaster is thinking...";
    }

    void executeAIMove() {
        Move m = ai->getBestMove(board);
        applyMove(m.type, m.row, m.col, 2);
    }

    void spawnConfetti() {
        confetti.clear();
        float pw = (float)(WIN_W - PANEL_W), ph = (float)WIN_H;
        for (int b = 0;b < 5;b++) {
            float bx = 80.f + (float)(rand() % (int)(pw - 160));
            float by = 100.f + (float)(rand() % (int)(ph - 200));
            for (int i = 0;i < 40;i++) confetti.emplace_back(bx, by);
        }
    }

    // ─────────────────────────────────────
    //  DRAW GAME
    // ─────────────────────────────────────
    void drawGame() { drawHUD(); drawGrid(); drawStatusBar(); if (flashTimer > 0.f) drawFlash(); }

    void drawHUD() {
        float px = (float)(WIN_W - PANEL_W);
        window.draw(mkRect(px, 0, PANEL_W, WIN_H, Palette::Panel, Palette::PanelBorder, 1.5f));

        drawT("SCOREBOARD", px + 20, 28, 22, Palette::Gold);
        drawLine(px + 14, 60, px + PANEL_W - 14, 60, Palette::PanelBorder);

        sf::CircleShape d1(8); d1.setFillColor(Palette::LineP1); d1.setPosition(px + 20, 80); window.draw(d1);
        drawT(player1.name, px + 42, 78, 18, Palette::LineP1);
        drawT(to_string(player1.score), px + PANEL_W - 50, 78, 26, Palette::White);

        drawLine(px + 14, 118, px + PANEL_W - 14, 118, Palette::PanelBorder);

        sf::CircleShape d2(8); d2.setFillColor(Palette::LineP2); d2.setPosition(px + 20, 132); window.draw(d2);
        drawT(player2.name, px + 42, 130, 18, Palette::LineP2);
        drawT(to_string(player2.score), px + PANEL_W - 50, 130, 26, Palette::White);

        drawLine(px + 14, 170, px + PANEL_W - 14, 170, Palette::PanelBorder);
        drawT("Current Turn:", px + 20, 184, 16, Palette::TextDim);
        Player& cur = (currentTurn == 1) ? player1 : player2;
        drawT(cur.name, px + 20, 208, 20, (currentTurn == 1) ? Palette::LineP1 : Palette::LineP2);

        drawLine(px + 14, 250, px + PANEL_W - 14, 250, Palette::PanelBorder);
        drawT("Progress:", px + 20, 260, 16, Palette::TextDim);
        float prog = (float)board.linesDrawn() / (float)board.totalLines();
        window.draw(mkRect(px + 20, 286, PANEL_W - 40, 14,
            sf::Color(sf::Uint8(40), sf::Uint8(40), sf::Uint8(70))));
        if (prog > 0.f)
            window.draw(mkRect(px + 20, 286, (PANEL_W - 40) * prog, 14, Palette::Gold));
        ostringstream os; os << (int)(prog * 100) << "%";
        drawT(os.str(), px + 20, 308, 15, Palette::TextDim);

        drawLine(px + 14, 340, px + PANEL_W - 14, 340, Palette::PanelBorder);
        drawT("Grid: " + to_string(gridSize) + " x " + to_string(gridSize), px + 20, 350, 16, Palette::TextDim);
        drawT("Mode: " + string(isHumanVsAI ? "vs AI" : "vs Human"), px + 20, 374, 16, Palette::TextDim);

        drawLine(px + 14, 410, px + PANEL_W - 14, 410, Palette::PanelBorder);
        drawT("Legend:", px + 20, 420, 16, Palette::TextDim);
        drawThick(px + 20, 448, px + 60, 448, Palette::LineP1, 4.f);
        drawT(player1.name, px + 68, 440, 15, Palette::TextMain);
        drawThick(px + 20, 470, px + 60, 470, Palette::LineP2, 4.f);
        drawT(player2.name, px + 68, 462, 15, Palette::TextMain);

        btnRestart.draw(window);
    }

    void drawGrid() {
        // box fills
        for (int r = 0;r < board.N;r++) for (int c = 0;c < board.N;c++) if (board.boxOwner[r][c] != 0) {
            float x = MARGIN_X + c * CELL, y = MARGIN_Y + r * CELL;
            window.draw(mkRect(x, y, CELL, CELL,
                board.boxOwner[r][c] == 1 ? Palette::BoxP1 : Palette::BoxP2));
            sf::Text t; t.setFont(font);
            t.setString(string(1, board.boxOwner[r][c] == 1 ? player1.name[0] : player2.name[0]));
            t.setCharacterSize((unsigned)(CELL / 3));
            t.setFillColor(board.boxOwner[r][c] == 1 ? Palette::LineP1 : Palette::LineP2);
            sf::FloatRect tb = t.getLocalBounds();
            t.setOrigin(tb.left + tb.width / 2.f, tb.top + tb.height / 2.f);
            t.setPosition(x + CELL / 2.f, y + CELL / 2.f); window.draw(t);
        }
        // hover preview
        if (hoverValid) {
            sf::Color hc = (currentTurn == 1) ? Palette::LineP1 : Palette::LineP2; hc.a = 140;
            if (hoverType == 'H')
                drawThick(MARGIN_X + hoverCol * CELL, MARGIN_Y + hoverRow * CELL,
                    MARGIN_X + (hoverCol + 1) * CELL, MARGIN_Y + hoverRow * CELL, hc, 5.f);
            else
                drawThick(MARGIN_X + hoverCol * CELL, MARGIN_Y + hoverRow * CELL,
                    MARGIN_X + hoverCol * CELL, MARGIN_Y + (hoverRow + 1) * CELL, hc, 5.f);
        }
        // drawn H lines
        for (int r = 0;r <= board.N;r++) for (int c = 0;c < board.N;c++) if (board.hLines[r][c])
            drawThick(MARGIN_X + c * CELL, MARGIN_Y + r * CELL,
                MARGIN_X + (c + 1) * CELL, MARGIN_Y + r * CELL, ownerCol('H', r, c), 4.f);
        // drawn V lines
        for (int r = 0;r < board.N;r++) for (int c = 0;c <= board.N;c++) if (board.vLines[r][c])
            drawThick(MARGIN_X + c * CELL, MARGIN_Y + r * CELL,
                MARGIN_X + c * CELL, MARGIN_Y + (r + 1) * CELL, ownerCol('V', r, c), 4.f);
        // ghost H
        for (int r = 0;r <= board.N;r++) for (int c = 0;c < board.N;c++) if (!board.hLines[r][c])
            drawThick(MARGIN_X + c * CELL + DOT_R, MARGIN_Y + r * CELL,
                MARGIN_X + (c + 1) * CELL - DOT_R, MARGIN_Y + r * CELL, Palette::LineIdle, 1.5f);
        // ghost V
        for (int r = 0;r < board.N;r++) for (int c = 0;c <= board.N;c++) if (!board.vLines[r][c])
            drawThick(MARGIN_X + c * CELL, MARGIN_Y + r * CELL + DOT_R,
                MARGIN_X + c * CELL, MARGIN_Y + (r + 1) * CELL - DOT_R, Palette::LineIdle, 1.5f);
        // dots
        for (int r = 0;r <= board.N;r++) for (int c = 0;c <= board.N;c++) {
            sf::CircleShape gl(DOT_R + 4.f);
            gl.setFillColor(sf::Color(sf::Uint8(200), sf::Uint8(200), sf::Uint8(255), sf::Uint8(30)));
            gl.setOrigin(DOT_R + 4.f, DOT_R + 4.f);
            gl.setPosition((float)(MARGIN_X + c * CELL), (float)(MARGIN_Y + r * CELL));
            window.draw(gl);
            sf::CircleShape d((float)DOT_R);
            d.setFillColor(Palette::DotColor); d.setOrigin((float)DOT_R, (float)DOT_R);
            d.setPosition((float)(MARGIN_X + c * CELL), (float)(MARGIN_Y + r * CELL));
            window.draw(d);
        }
    }

    sf::Color ownerCol(char type, int r, int c) const {
        if (type == 'H') {
            if (r > 0 && board.boxOwner[r - 1][c] != 0) return board.boxOwner[r - 1][c] == 1 ? Palette::LineP1 : Palette::LineP2;
            if (r < board.N && board.boxOwner[r][c] != 0) return board.boxOwner[r][c] == 1 ? Palette::LineP1 : Palette::LineP2;
        }
        else {
            if (c > 0 && board.boxOwner[r][c - 1] != 0) return board.boxOwner[r][c - 1] == 1 ? Palette::LineP1 : Palette::LineP2;
            if (c < board.N && board.boxOwner[r][c] != 0) return board.boxOwner[r][c] == 1 ? Palette::LineP1 : Palette::LineP2;
        }
        return sf::Color(sf::Uint8(170), sf::Uint8(170), sf::Uint8(220));
    }

    void drawStatusBar() {
        drawTC(statusMsg, (WIN_W - PANEL_W) / 2.f, (float)(WIN_H - 36), 18, Palette::TextDim);
    }
    void drawFlash() {
        float a = min(1.f, flashTimer) * 220.f;
        window.draw(mkRect((WIN_W - PANEL_W) / 2.f - 200.f, WIN_H / 2.f - 30.f, 400.f, 60.f,
            sf::Color(sf::Uint8(30), sf::Uint8(30), sf::Uint8(60), (sf::Uint8)a), Palette::Gold, 2.f));
        sf::Color tc = Palette::Gold; tc.a = (sf::Uint8)a;
        drawTC(flashMsg, (WIN_W - PANEL_W) / 2.f, (float)(WIN_H / 2), 22, tc);
    }

    // ─────────────────────────────────────
    //  GAME OVER
    // ─────────────────────────────────────
    void handleGameOver(sf::Event& e, sf::Vector2i m) {
        btnRestart.update(m);
        if (btnRestart.clicked(e)) {
            confetti.clear(); screen = Screen::MENU; setupMenuBtns();
        }
    }
    void drawGameOver() {
        drawHUD();
        float cx = (WIN_W - PANEL_W) / 2.f;
        window.draw(mkRect(0, 0, WIN_W - PANEL_W, WIN_H,
            sf::Color(sf::Uint8(10), sf::Uint8(10), sf::Uint8(25), sf::Uint8(180))));
        for (auto& c : confetti) window.draw(c.shape);
        drawTC("GAME OVER", cx, 240, 64, Palette::Gold);
        string winner; sf::Color wc = Palette::TextMain;
        if (player1.score > player2.score) { winner = player1.name + " WINS!"; wc = Palette::LineP1; }
        else if (player2.score > player1.score) { winner = player2.name + " WINS!"; wc = Palette::LineP2; }
        else { winner = "It's a TIE!";          wc = Palette::Gold; }
        drawTC(winner, cx, 330, 42, wc);
        drawTC(player1.name + ": " + to_string(player1.score) +
            "   |   " + player2.name + ": " + to_string(player2.score), cx, 395, 22, Palette::TextMain);
        float bw = 200.f, bh = 52.f;
        btnRestart.shape.setSize({ bw,bh });
        btnRestart.shape.setPosition(cx - bw / 2.f, 460.f);
        sf::FloatRect tb = btnRestart.label.getLocalBounds();
        btnRestart.label.setOrigin(tb.left + tb.width / 2.f, tb.top + tb.height / 2.f);
        btnRestart.label.setPosition(cx, 460.f + bh / 2.f);
        btnRestart.label.setString("Main Menu");
        btnRestart.draw(window);
    }

    // ─────────────────────────────────────
    //  DRAW HELPERS
    // ─────────────────────────────────────
    void drawT(const string& s, float x, float y, unsigned sz, sf::Color c) {
        sf::Text t; t.setFont(font); t.setString(s);
        t.setCharacterSize(sz); t.setFillColor(c); t.setPosition(x, y); window.draw(t);
    }
    void drawTC(const string& s, float cx, float cy, unsigned sz, sf::Color c) {
        sf::Text t; t.setFont(font); t.setString(s);
        t.setCharacterSize(sz); t.setFillColor(c);
        sf::FloatRect b = t.getLocalBounds();
        t.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
        t.setPosition(cx, cy); window.draw(t);
    }
    void drawLine(float x1, float y1, float x2, float y2, sf::Color c, float th = 1.f) {
        drawThick(x1, y1, x2, y2, c, th);
    }
    void drawThick(float x1, float y1, float x2, float y2, sf::Color c, float th) {
        float dx = x2 - x1, dy = y2 - y1, len = sqrt(dx * dx + dy * dy);
        if (len < 0.001f) return;
        sf::RectangleShape r({ len,th }); r.setFillColor(c);
        r.setOrigin(0, th / 2.f); r.setPosition(x1, y1);
        r.setRotation(atan2(dy, dx) * 180.f / 3.14159265f);
        window.draw(r);
    }
};

// ─────────────────────────────────────────
//  MAIN
// ─────────────────────────────────────────
int main() {
    Game game;
    game.run();
    return 0;
}