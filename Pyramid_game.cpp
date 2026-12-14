#include "Pyramid_game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== PyramidBoard ====================

PyramidBoard::PyramidBoard()
    : Board<char>(3, 5, BLANK) {
}

bool PyramidBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool PyramidBoard::undo_move(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool PyramidBoard::is_win(const Player<char>& player) const {
    char s = player.get_symbol();

    for (int j = 0; j < 3; ++j) {
        if ((board[2][j] == s && board[2][j+1] == s && board[2][j+2] == s)) {
            return true;
        }
    }

    return (board[0][2] == s && board[1][2] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][3] == s && board[2][4] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s) ||
        (board[1][1] == s && board[1][2] == s && board[1][3] == s);
}

bool PyramidBoard::is_draw(const Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

unique_ptr<Board<char>> PyramidBoard::clone() const {
    return make_unique<PyramidBoard>(*this);
}

vector<Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK && j>=2-i && j<=2+i) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== PyramidMinimaxPlayer ====================

PyramidMinimaxPlayer::PyramidMinimaxPlayer(string name, char symbol)
    : Player<char>(move(name), symbol, PlayerType::AI) {
}

char PyramidMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int PyramidMinimaxPlayer::minimax(Board<char>& sim_board, int depth, bool is_maximizing) const {
    Player<char> self_probe(this->name, this->symbol, PlayerType::AI);
    Player<char> opp_probe("Opponent", opponent_symbol(), PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe)) return 0;

    if (is_maximizing) {
        int best_score = numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else {
        int best_score = numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}
 
optional<Move<char>> PyramidMinimaxPlayer::choose_move() {
    const Board<char>* board = this->get_board_ptr();
    if (!board) return nullopt;

    unique_ptr<Board<char>> sim_board = board->clone();
    if (!sim_board) return nullopt;

    vector<Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return nullopt;

    int best_score = numeric_limits<int>::min();
    optional<Move<char>> best_move = nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== PyramidConsoleUI ====================

PyramidConsoleUI::PyramidConsoleUI()
    : ConsoleUI<char>(3) {
}
void PyramidConsoleUI:: display_board_matrix(const vector<vector<char>>& matrix) const{
                if (matrix.empty() || matrix[0].empty()) return;

            int rows = static_cast<int>(matrix.size());
            int cols = static_cast<int>(matrix[0].size());

            cout << "\n   ";
            for (int j = 0; j < cols; ++j)
                cout << setw(cell_width + 1) << j<<" ";
            cout << "\n             " << string((cell_width + 3) , '-') << "\n";

            for (int i = 0; i < rows; ++i) {
                cout << setw(2) << i <<" ";
                cout << setw((cell_width+2)*(2-i) + 1)<<"|";

                for (int j = 0 ; j < cols; ++j)
                if(j >= 2-i && j <= 2+i){
                    cout << setw(cell_width) << matrix[i][j] << " |";
                }
                if(i<rows-1){
                cout <<"\n  "<<string((cell_width+2)*(2-(i+1)) + 1,' ')<< string((cell_width+2)*(2*(i+1)+1)+1, '-') << "\n";
                }
                else{
                cout <<"\n  "<<string((cell_width+2)*(2-i) + 1,' ')<< string((cell_width+2)*(2*i+1)+1, '-')<<"\n";
                }

        }
            cout << endl;
        }

array<shared_ptr<Player<char>>, 2> PyramidConsoleUI::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<Player<char>> {
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        switch (type) {
        case PlayerType::RANDOM:
            return make_shared<RandomPlayer<char>>(name, symbol);
        case PlayerType::AI:
            return make_shared<PyramidMinimaxPlayer>(name, symbol);
        case PlayerType::HUMAN:
        default:
            return make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<Move<char>> PyramidConsoleUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y: ";

    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 4 || !(y>=2-x && y<=2+x) ){
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter valid numbers: ";
    }

    return Move<char>(x, y, player.get_symbol());
}