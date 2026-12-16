#include "diamond_game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== XOBoard ====================

DiamondBoard::DiamondBoard()
    : Board<char>(7, 7, BLANK) {
}

bool DiamondBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    if ((x == 0 && y != 3) ||
        (x == 1 && (y < 2 || y > 4)) ||
        (x == 2 && (y < 1 || y > 5)) ||
        (x == 4 && (y < 1 || y > 5)) ||
        (x == 5 && (y < 2 || y > 4)) ||
        (x == 6 && y != 3))
        return false;

    board[x][y] = sym;
    ++n_moves;
    return true;
}


bool DiamondBoard::is_win(const Player<char>& player) const {
    char s = player.get_symbol();
    bool row_3 = 0, coulmn_3 = 0, diagonal_3 = 0;
    bool row_4 = 0, coulmn_4 = 0, diagonal_4 = 0;

    for (int i = 0; i < 7; ++i) {
        int cnt = 0, mx = 0;
        for (int j = 0; j < 7; j++) {
            if (board[i][j] == s) {
                cnt++;
                mx = max(mx, cnt);
            }
            else {
                cnt = 0;
            }
        }
        if (mx >= 4) row_4 = 1;
        else if (mx == 3) row_3 = 1;
    }

    for (int i = 0; i < 7; i++) {
        int cnt = 0, mx = 0;
        for (int j = 0; j < 7; j++) {
            if (board[j][i] == s) {
                cnt++;
                mx = max(mx, cnt);
            }
            else {
                cnt = 0;
            }
        }
        if (mx >= 4) coulmn_4 = 1;
        else if (mx == 3) coulmn_3 = 1;
    }

    for (int j = 0; j < 4; j++) {
        int i = 0, cnt = 0, mx = 0;
        for (int k = j; k < 7; k++) {
            if (board[i][k] == s) {
                cnt++;
                mx = max(mx, cnt);
            }
            else {
                cnt = 0;
            }
            i++;
        }
        if (mx >= 4) diagonal_4 = 1;
        else if (mx == 3) diagonal_3 = 1;
    }

    for (int i = 1; i < 4; i++) {
        int j = 0, cnt = 0, mx = 0;
        for (int k = i; k < 7; k++) {
            if (board[k][j] == s) {
                cnt++;
                mx = max(mx, cnt);
            }
            else {
                cnt = 0;
            }
            j++;
        }
        if (mx >= 4) diagonal_4 = 1;
        else if (mx == 3) diagonal_3 = 1;
    }

    for (int j = 3; j < 7; j++) {
        int i = 0, cnt = 0, mx = 0;

        for (int k = j; k >= 0; k--) {
            if (board[i][k] == s) {
                cnt++;
                mx = max(mx, cnt);
            }
            else {
                cnt = 0;
            }
            i++;
        }

        if (mx >= 4) diagonal_4 = 1;
        else if (mx == 3) diagonal_3 = 1;
    }

    for (int i = 1; i < 4; i++) {
        int j = 6, cnt = 0, mx = 0;

        for (int k = i; k < 7; k++) {
            if (board[k][j] == s) {
                cnt++;
                mx = max(mx, cnt);
            }
            else {
                cnt = 0;
            }
            j--;
        }

        if (mx >= 4) diagonal_4 = 1;
        else if (mx == 3) diagonal_3 = 1;
    }

    return  row_3 && (coulmn_4 || diagonal_4) ||
        coulmn_3 && (row_4 || diagonal_4) ||
        diagonal_3 && (row_4 || coulmn_4) ||
        row_4 && (coulmn_3 || diagonal_3) ||
        coulmn_4 && (row_3 || diagonal_3) ||
        diagonal_4 && (row_3 || coulmn_3);

}

bool DiamondBoard::is_draw(const Player<char>& player) const {
    return n_moves == 25 && !is_win(player);
}



vector<Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                if (!((i == 0 && j != 3) || (i == 1 && (j < 2 || j>4)) || (i == 2 && (j < 1 || j>5)) || (i == 4 && (j < 1 || j>5)) || (i == 5 && (j < 2 || j>4)) || (i == 6 && j != 3)))
                    moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
// vector<vector<char>>DiamondBoard::get_display_matrix()const {
//     auto display = board;
//     for (int i = 0; i < 3; i++) {
//         for (int j = 2 - i; j >= 0; j--) {
//             display[i][j] = '-';
//         }
//     }
//     for (int i = 0; i < 3; i++) {
//         for (int j = 6; j >= 4 + i; j--) {
//             display[i][j] = '-';
//         }
//     }
//     for (int i = 4; i < 7; i++) {
//         for (int j = 0; j < i - 3; j++) {
//             display[i][j] = '-';
//         }
//     }
//     for (int i = 4; i < 7; i++) {
//         for (int j = 6; j > 9 - i; j--) {
//             display[i][j] = '-';
//         }
//     }
//     return display;
// }

bool DiamondBoard::undo_move(const Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != move.get_symbol())
        return false;

    board[x][y] = BLANK;
    --n_moves;

    return true;
}

unique_ptr<Board<char>> DiamondBoard::clone() const {

    return make_unique<DiamondBoard>(*this);

}

//------------------------------ai player-----------------------
DiamondAIPlayer::DiamondAIPlayer(string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {
}


char DiamondAIPlayer::opponent_symbol() const {

    return (this->symbol == 'X') ? 'O' : 'X';

}

int DiamondAIPlayer::evaluate_board(Board<char>& sim_board) const {

    const auto& matrix = sim_board.get_board_matrix();

    int score = 0;

    char me = this->symbol;
    char opponent = opponent_symbol();

    // Valid diamond position
    auto valid_cell = [](int x, int y) {

        if (x < 0 || x > 6 || y < 0 || y > 6)
            return false;

        if (x == 0 && y != 3) return false;
        if (x == 1 && (y < 2 || y > 4)) return false;
        if (x == 2 && (y < 1 || y > 5)) return false;
        if (x == 4 && (y < 1 || y > 5)) return false;
        if (x == 5 && (y < 2 || y > 4)) return false;
        if (x == 6 && y != 3) return false;

        return true;
    };

    int dx[] = { 0, 1, 1, 1 };
    int dy[] = { 1, 0, 1, -1 };

    // Check all possible groups of 3 and 4 cells
    for (int len : {3, 4}) {

        for (int i = 0; i < 7; i++) {

            for (int j = 0; j < 7; j++) {

                for (int d = 0; d < 4; d++) {

                    int my_count = 0;
                    int opponent_count = 0;
                    bool valid = true;

                    for (int k = 0; k < len; k++) {

                        int x = i + k * dx[d];
                        int y = j + k * dy[d];

                        if (!valid_cell(x, y)) {
                            valid = false;
                            break;
                        }

                        if (matrix[x][y] == me)
                            my_count++;

                        else if (matrix[x][y] == opponent)
                            opponent_count++;
                    }

                    if (!valid || (my_count > 0 && opponent_count > 0))
                        continue;

                    int points = 0;

                    if (len == 3) {

                        if (my_count == 1) points = 2;
                        if (my_count == 2) points = 15;
                        if (my_count == 3) points = 1000;

                        if (opponent_count == 1) points = -2;
                        if (opponent_count == 2) points = -15;
                        if (opponent_count == 3) points = -1000;
                    }

                    else {

                        if (my_count == 1) points = 1;
                        if (my_count == 2) points = 8;
                        if (my_count == 3) points = 80;
                        if (my_count == 4) points = 1200;

                        if (opponent_count == 1) points = -1;
                        if (opponent_count == 2) points = -8;
                        if (opponent_count == 3) points = -80;
                        if (opponent_count == 4) points = -1200;
                    }

                    score += points;
                }
            }
        }
    }

    return score;
}

int DiamondAIPlayer::minimax(
    Board<char>& sim_board,
    int depth,
    bool is_maximizing
) const {

    Player<char> self_probe(
        this->name,
        this->symbol,
        PlayerType::AI
    );

    Player<char> opponent_probe(
        "Opponent",
        opponent_symbol(),
        PlayerType::AI
    );

    // Check winning conditions
    if (sim_board.is_win(self_probe))
        return 100000 + depth;

    if (sim_board.is_win(opponent_probe))
        return -100000 - depth;

    if (sim_board.is_draw(self_probe))
        return 0;

    // Stop searching when depth reaches zero
    if (depth == 0)
        return evaluate_board(sim_board);

    char current_symbol = is_maximizing
        ? this->symbol
        : opponent_symbol();

    auto moves = sim_board.get_valid_moves(current_symbol);

    if (moves.empty())
        return evaluate_board(sim_board);

    int best_score = is_maximizing
        ? numeric_limits<int>::min()
        : numeric_limits<int>::max();

    for (const auto& move : moves) {

        if (!sim_board.update_board(move))
            continue;

        int current_score = minimax(
            sim_board,
            depth - 1,
            !is_maximizing
        );

        sim_board.undo_move(move);

        if (is_maximizing)
            best_score = max(best_score, current_score);

        else
            best_score = min(best_score, current_score);
    }

    return best_score;
}

optional<Move<char>> DiamondAIPlayer::choose_move() {

    const Board<char>* original_board = this->get_board_ptr();

    if (!original_board)
        return nullopt;

    auto sim_board = original_board->clone();

    if (!sim_board)
        return nullopt;

    auto moves = sim_board->get_valid_moves(this->symbol);

    if (moves.empty())
        return nullopt;

    int best_score = numeric_limits<int>::min();

    optional<Move<char>> best_move;

    for (const auto& move : moves) {

        if (!sim_board->update_board(move))
            continue;

        int score = minimax(
            *sim_board,
            2,
            false
        );

        sim_board->undo_move(move);

        if (score > best_score) {

            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

//-----------------------------diamond ui-----------------------
DiamondUI::DiamondUI()
    : ConsoleUI<char>(3) {
}


void DiamondUI::display_board_matrix(const vector<vector<char>>& matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;
 
    int rows = static_cast<int>(matrix.size());
    int cols = static_cast<int>(matrix[0].size());
    int mid = rows / 2;
    int step = cell_width + 2;   
 
    cout << "\n  ";
    for (int j = 0; j < cols; ++j)
        cout << setw(step) << j;
    cout << "\n";
 
    for (int i = 0; i <= rows; ++i) {
        int above = max(i - 1, 0);
        int below = min(i, rows - 1);
        int border_half = mid - min(abs(above - mid), abs(below - mid));
 
        cout << string(3 + (mid - border_half) * step, ' ')
             << string((2 * border_half + 1) * step + 1, '-') << "\n";
 
        if (i == rows) break;
        int half = mid - abs(i - mid);
 
        cout << setw(2) << i << " " << string((mid - half) * step, ' ') << "|";
        for (int j = mid - half; j <= mid + half; ++j)
            cout << setw(cell_width) << matrix[i][j] << " |";
        cout << "\n";
    }
    cout << endl;
}

array<shared_ptr<Player<char>>, 2> DiamondUI::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<Player<char>> {
        string name = prompt_player_name(label);
        int type;
        cout<<"Choose Player "<<symbol<<" type:\n1. Human\n2. Random Computer\n3.Smart AI\n> ";
        while (!(cin >> type) || type < 1 || type > 3) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice. Enter 1, 2 or 3: ";
        }
        switch (type) {
        case 1:
        PlayerType::HUMAN;
        return make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
        case 2:
        PlayerType::RANDOM;
        return make_shared<RandomPlayer<char>>(name, symbol);
        case 3:
        PlayerType::AI;
        return make_shared<DiamondAIPlayer>(name, symbol);
        default:
        return make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
            }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<Move<char>> DiamondUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 6): ";

    while (!(cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6 || (x == 0 && y != 3) || (x == 1 && (y < 2 || y>4)) || (x == 2 && (y < 1 || y>5)) || x == 4 && (y < 1 || y>5) || (x == 5 && (y < 2 || y>4)) || (x == 6 && y != 3)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }

    return Move<char>(x, y, player.get_symbol());
}