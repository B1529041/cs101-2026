#include <iostream>
#include <limits>
#include <string>

class TicTacToe {
private:
    char board[3][3];
    int currentPlayer; // 1 -> 'X', 2 -> 'O'

    char getSymbol(int player) const {
        return (player == 1) ? 'X' : 'O';
    }

    bool posToIndex(int pos, int& row, int& col) const {
        if (pos < 1 || pos > 9) {
            return false;
        }
        row = (pos - 1) / 3;
        col = (pos - 1) % 3;
        return true;
    }

public:
    TicTacToe() {
        reset();
    }

    void reset() {
        char ch = '1';
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                board[r][c] = ch++;
            }
        }
        currentPlayer = 1;
    }

    void displayBoard() const {
        std::cout << "-- Tic Tac Toe -- CSIE@CGU\n";
        std::cout << "Player 1 (X) - Player 2 (O)\n\n";

        for (int r = 0; r < 3; ++r) {
            std::cout << " " << board[r][0]
                      << "  |  " << board[r][1]
                      << "  |  " << board[r][2] << "\n";
            if (r < 2) {
                std::cout << "----+-----+----\n";
            }
        }
        std::cout << "\n";
    }

    bool isValidMove(int pos) const {
        int r, c;
        if (!posToIndex(pos, r, c)) {
            return false;
        }
        return (board[r][c] != 'X' && board[r][c] != 'O');
    }

    bool makeMove(int pos) {
        if (!isValidMove(pos)) {
            return false;
        }
        int r, c;
        posToIndex(pos, r, c);
        board[r][c] = getSymbol(currentPlayer);
        return true;
    }

    // 回傳值：1 = Player 1 勝，2 = Player 2 勝，0 = 平手，-1 = 遊戲尚未結束
    int checkGameState() const {
        // 檢查橫列與直行
        for (int i = 0; i < 3; ++i) {
            if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
                return (board[i][0] == 'X') ? 1 : 2;
            }
            if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
                return (board[0][i] == 'X') ? 1 : 2;
            }
        }

        // 檢查兩條對角線
        if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
            return (board[0][0] == 'X') ? 1 : 2;
        }
        if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
            return (board[0][2] == 'X') ? 1 : 2;
        }

        // 檢查是否還有空位
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                if (board[r][c] != 'X' && board[r][c] != 'O') {
                    return -1;
                }
            }
        }

        return 0; // 平手
    }

    void switchPlayer() {
        currentPlayer = (currentPlayer == 1) ? 2 : 1;
    }

    void play() {
        while (true) {
            displayBoard();

            int pos = 0;
            bool validInput = false;

            while (!validInput) {
                std::cout << "Player " << currentPlayer << ", 請輸入『1-9』的數字：";
                if (!(std::cin >> pos)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "請重新輸入下一步\n";
                    continue;
                }

                if (!makeMove(pos)) {
                    std::cout << "請重新輸入下一步\n";
                } else {
                    validInput = true;
                }
            }

            int state = checkGameState();
            if (state == 1 || state == 2) {
                displayBoard();
                std::cout << "==>Player " << state << " win\n";
                break;
            } else if (state == 0) {
                displayBoard();
                std::cout << "==>Game draw\n";
                break;
            }

            switchPlayer();
        }
    }
};

int main() {
    TicTacToe game;
    game.play();
    return 0;
}
