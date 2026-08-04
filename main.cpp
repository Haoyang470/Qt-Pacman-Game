#include <QApplication>
#include <QWidget>
#include <QPainter>
#include <QKeyEvent>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>
#include "BoardH.h"

// Use a structure to record the coordinates (r: row, c: column).
struct Point {
    int r;
    int c;
};

class GameBoardWidget : public QWidget
{
private:
    Board gameBoard;
    const int CELL_SIZE = 25;

    // 1. Pink Bean Coordinates
    Point cookieLoc = {-1, -1};

    // 2. List of bomb coordinates (3)
    std::vector<Point> bombs;

    // 3. Monster coordinates list (2 items)
    std::vector<Point> monsters;

    // Determine if a certain location is a wall
    bool isWall(int r, int c)
    {
        p_VectorBoardObjects cell = gameBoard.getCell(r, c);
        return (cell != nullptr && cell->isThereAWall());
    }

    // Randomly generate pink beans
    void spawnRandomCookie()
    {
        int playerX = gameBoard.getPlayerX();
        int playerY = gameBoard.getPlayerY();

        while (true) {
            int r = rand() % 20;
            int c = rand() % 20;

            if (!isWall(r, c) && !(r == playerX && c == playerY)) {
                cookieLoc = {r, c};
                break;
            }
        }
    }

    // Initialize bombs (3)
    void initBombs()
    {
        bombs.clear();
        while (bombs.size() < 3) {
            int r = rand() % 20;
            int c = rand() % 20;

            if (!isWall(r, c) && !(r == gameBoard.getPlayerX() && c == gameBoard.getPlayerY())) {
                bombs.push_back({r, c});
            }
        }
    }

    // Initialize monsters (2)
    void initMonsters()
    {
        monsters.clear();
        while (monsters.size() < 2) {
            int r = rand() % 20;
            int c = rand() % 20;

            if (!isWall(r, c) && !(r == gameBoard.getPlayerX() && c == gameBoard.getPlayerY())) {
                monsters.push_back({r, c});
            }
        }
    }

    // Monster Random Walk
    void moveMonsters()
    {
        int dr[] = {-1, 1, 0, 0}; // 上, 下, 左, 右
        int dc[] = {0, 0, -1, 1};

        for (auto &m : monsters) {
            int dir = rand() % 4;
            int nextR = m.r + dr[dir];
            int nextC = m.c + dc[dir];

            if (nextR >= 0 && nextR < 20 && nextC >= 0 && nextC < 20 && !isWall(nextR, nextC)) {
                m.r = nextR;
                m.c = nextC;
            }
        }
    }

    // 🌟 Stepping on a bomb or colliding with a monster resets the game and player position (back to 10,10).
    void resetPlayerPosition()
    {
        gameBoard = Board(20, 20); // Reconstruct the board, and the player will automatically return to the center.
        initBombs();               // Refresh the bomb
        initMonsters();            // Refresh the moster
        spawnRandomCookie();       // Refresh the beans
    }

    // 🌟 Collision detection logic
    void checkCollisions()
    {
        int px = gameBoard.getPlayerX(); // 行
        int py = gameBoard.getPlayerY(); // 列

        // 1. Checking the beans
        if (px == cookieLoc.r && py == cookieLoc.c) {
            std::cout << "[Event] Ate a cookie at (" << cookieLoc.r << ", " << cookieLoc.c << ")!" << std::endl;
            spawnRandomCookie();
        }

        // 2. Check for bombs -> Reset
        for (const auto &b : bombs) {
            if (px == b.r && py == b.c) {
                std::cout << "[BOOM!] You stepped on a BOMB! Resetting position..." << std::endl;
                resetPlayerPosition();
                return; // Reset, exit now
            }
        }

        // 3. Check for monsters -> Reset！
        for (const auto &m : monsters) {
            if (px == m.r && py == m.c) {
                std::cout << "[DANGER!] A MONSTER caught you! Resetting position..." << std::endl;
                resetPlayerPosition();
                return; // Reset, exit now
            }
        }
    }

public:
    GameBoardWidget(QWidget *parent = nullptr) : QWidget(parent), gameBoard(20, 20)
    {
        srand(time(nullptr));

        setFixedSize(20 * CELL_SIZE, 20 * CELL_SIZE);
        setWindowTitle("PacMan Game - MVC View & Controller");
        setFocusPolicy(Qt::StrongFocus);

        // Initialize game elements
        spawnRandomCookie();
        initBombs();
        initMonsters();
    }

protected:
    void paintEvent(QPaintEvent *event) override
    {
        Q_UNUSED(event);
        QPainter painter(this);
        painter.fillRect(rect(), Qt::black);

        // 1. Draw grids and walls
        for (int r = 0; r < 20; ++r) {
            for (int c = 0; c < 20; ++c) {
                int x = c * CELL_SIZE;
                int y = r * CELL_SIZE;

                painter.setPen(QColor(30, 30, 30));
                painter.drawRect(x, y, CELL_SIZE, CELL_SIZE);

                if (isWall(r, c)) {
                    painter.fillRect(x + 1, y + 1, CELL_SIZE - 2, CELL_SIZE - 2, QColor(0, 50, 200));
                }
            }
        }

        // 2. Drawing Pink Beans
        if (cookieLoc.r != -1) {
            int cx = cookieLoc.c * CELL_SIZE;
            int cy = cookieLoc.r * CELL_SIZE;
            painter.setBrush(QColor(255, 183, 178));
            painter.setPen(Qt::NoPen);
            painter.drawEllipse(cx + CELL_SIZE / 2 - 4, cy + CELL_SIZE / 2 - 4, 8, 8);
        }

        // 3. Drawing bombs
        for (const auto &b : bombs) {
            int bx = b.c * CELL_SIZE;
            int by = b.r * CELL_SIZE;

            painter.setBrush(Qt::darkGray);
            painter.setPen(Qt::NoPen);
            painter.drawEllipse(bx + 4, by + 6, CELL_SIZE - 8, CELL_SIZE - 8);

            painter.setBrush(Qt::red);
            painter.drawRect(bx + CELL_SIZE / 2 - 1, by + 2, 3, 4);
        }

        // 4. Drawing monsters
        for (const auto &m : monsters) {
            int mx = m.c * CELL_SIZE;
            int my = m.r * CELL_SIZE;

            painter.setBrush(QColor(230, 50, 50));
            painter.setPen(Qt::NoPen);
            painter.drawEllipse(mx + 3, my + 3, CELL_SIZE - 6, CELL_SIZE - 6);
        }

        // 5. Drawing packman
        int px = gameBoard.getPlayerX();
        int py = gameBoard.getPlayerY();

        painter.setBrush(Qt::yellow);
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(py * CELL_SIZE + 2, px * CELL_SIZE + 2, CELL_SIZE - 4, CELL_SIZE - 4);
    }

    void keyPressEvent(QKeyEvent *event) override
    {
        switch (event->key()) {
        case Qt::Key_W:
        case Qt::Key_Up:
            gameBoard.move('e');
            break;
        case Qt::Key_S:
        case Qt::Key_Down:
            gameBoard.move('x');
            break;
        case Qt::Key_A:
        case Qt::Key_Left:
            gameBoard.move('s');
            break;
        case Qt::Key_D:
        case Qt::Key_Right:
            gameBoard.move('d');
            break;
        default:
            QWidget::keyPressEvent(event);
            return;
        }

        // Moving monsters
        moveMonsters();

        // Collision check
        checkCollisions();

        // Refresh screen
        update();
    }
};

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    GameBoardWidget w;
    w.show();
    return a.exec();
}
