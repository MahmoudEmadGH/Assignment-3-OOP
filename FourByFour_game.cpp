#include "FourByFour_game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== FourbyFourBoard ====================

FourbyFourBoard::FourbyFourBoard()
    : Board<char>(4, 4, BLANK) {
        for(int i=0; i<4; i++){
            if(i%2 == 0){
             board[0][i] = 'O';
             board[3][i] = 'X';
            }
            else {
             board[0][i] = 'X';
             board[3][i] = 'O';
            }
        }
}
bool FourbyFourBoard::update_board(const Move<char>& move) {
    if(!move.has_origin()) return false;
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
    int from_x = move.get_from_x().value();
    int from_y = move.get_from_y().value();
    if (!in_bounds(from_x, from_y) || board[from_x][from_y] != sym 
    || (abs(x - from_x) + abs(y - from_y) != 1)) {
        return false;
    }
    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    board[x][y] = sym;
    ++n_moves;
    board[from_x][from_y] = BLANK;
    return true;
}

bool FourbyFourBoard::undo_move(const Move<char>& move) {
    if (!move.has_origin()) return false;

    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
    int from_x = move.get_from_x().value();
    int from_y = move.get_from_y().value();

    if (!in_bounds(x, y) || !in_bounds(from_x, from_y)) return false;
    if (board[x][y] != sym || board[from_x][from_y] != BLANK) return false;

    board[from_x][from_y] = sym;
    board[x][y] = BLANK;
    --n_moves;
    return true;
}


bool FourbyFourBoard::is_win(const Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 4; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s) ||
            (board[i][1] == s && board[i][2] == s && board[i][3] == s) ||
            (board[1][i] == s && board[2][i] == s && board[3][i] == s)
            ) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s) ||
           (board[1][1] == s && board[2][2] == s && board[3][3] == s) ||
           (board[0][3] == s && board[1][2] == s && board[2][1] == s) ||
           (board[3][0] == s && board[1][2] == s && board[2][1] == s) ||
           (board[0][1] == s && board[1][2] == s && board[2][3] == s) ||
           (board[1][0] == s && board[2][1] == s && board[3][2] == s) ||
           (board[1][3] == s && board[2][2] == s && board[3][1] == s)
           ;
}

bool FourbyFourBoard::is_draw(const Player<char>& player) const {
    return false;
}

unique_ptr<Board<char>> FourbyFourBoard::clone() const {
    return make_unique<FourbyFourBoard>(*this);
}

vector<Move<char>> FourbyFourBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (board[i][j] == symbol) {
                if(in_bounds(i, j+1) && board[i][j+1] == BLANK){
                   moves.emplace_back(i,j+1,symbol,i,j);
                }
                if(in_bounds(i, j-1) && board[i][j-1] == BLANK){
                   moves.emplace_back(i,j-1,symbol,i,j);
                }
                if(in_bounds(i+1, j) && board[i+1][j] == BLANK){
                   moves.emplace_back(i+1,j,symbol,i,j);
                }
                if(in_bounds(i-1 , j) && board[i-1][j] == BLANK){
                   moves.emplace_back(i-1,j,symbol,i,j);
                }
            }
        }
    }
    return moves;
}

// ==================== FourByFourMinimaxPlayer ====================

using Line = array<pair<int, int>, 3>;

static const vector<Line>& all_lines() {
    static const vector<Line> lines = [] {
        vector<Line> v;
        int dirs[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
        for (int r = 0; r < 4; ++r) {
            for (int c = 0; c < 4; ++c) {
                for (auto& d : dirs) {
                    int er = r + 2 * d[0];
                    int ec = c + 2 * d[1];
                    if (er < 0 || er > 3 || ec < 0 || ec > 3) continue;
                    v.push_back({{{r, c}, {r + d[0], c + d[1]}, {er, ec}}});
                }
            }
        }
        return v;
    }();
    return lines;
}

FourbyFourMinimaxPlayer::FourbyFourMinimaxPlayer(string name, char symbol)
    : Player<char>(move(name), symbol, PlayerType::AI),
      self_probe(this->name, symbol, PlayerType::AI),
      opp_probe("Opponent", (symbol == 'X') ? 'O' : 'X', PlayerType::HUMAN) {
}

char FourbyFourMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int FourbyFourMinimaxPlayer::evaluate(const Board<char>& sim_board) const {
    const auto board = sim_board.get_display_matrix();
    const char ai = this->symbol;
    const char opp = opponent_symbol();
    int score = 0;

    auto can_reach = [&](int r, int c, char s, const Line& ln) {
        static const int dr[] = {1, -1, 0, 0};
        static const int dc[] = {0, 0, 1, -1};
        for (int k = 0; k < 4; ++k) {
            int nr = r + dr[k];
            int nc = c + dc[k];
            if (nr < 0 || nr > 3 || nc < 0 || nc > 3) continue;
            if (board[nr][nc] != s) continue;
            bool in_line = false;
            for (const auto& p : ln) {
                if (p.first == nr && p.second == nc) in_line = true;
            }
            if (!in_line) return true;
        }
        return false;
    };

    for (const auto& ln : all_lines()) {
        int a = 0, o = 0, er = -1, ec = -1;
        for (const auto& p : ln) {
            char ch = board[p.first][p.second];
            if (ch == ai) ++a;
            else if (ch == opp) ++o;
            else { er = p.first; ec = p.second; }
        }
        if (a == 2 && o == 0) score += can_reach(er, ec, ai, ln) ? 40 : 6;
        else if (o == 2 && a == 0) score -= can_reach(er, ec, opp, ln) ? 50 : 6;
        else if (a == 1 && o == 0) score += 3;
        else if (o == 1 && a == 0) score -= 2;
    }

    for (int r = 1; r <= 2; ++r) {
        for (int c = 1; c <= 2; ++c) {
            if (board[r][c] == ai) score += 2;
            else if (board[r][c] == opp) score -= 2;
        }
    }

    int my_moves = (int)sim_board.get_valid_moves(ai).size();
    int opp_moves = (int)sim_board.get_valid_moves(opp).size();
    score += 3 * (my_moves - opp_moves);
    if (opp_moves == 0) score += 200;
    if (my_moves == 0) score -= 200;

    return score;
}

int FourbyFourMinimaxPlayer::minimax(Board<char>& sim_board, int depth, int alpha, int beta,
                                     bool is_maximizing) const {
    if (sim_board.is_win(self_probe)) return 1000 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 1000;
    if (sim_board.is_draw(self_probe)) return 0;
    if (depth >= 6) return evaluate(sim_board);

    char who = is_maximizing ? this->symbol : opponent_symbol();
    auto moves = sim_board.get_valid_moves(who);
    if (moves.empty()) return is_maximizing ? -500 : 500;

    if (is_maximizing) {
        int best = numeric_limits<int>::min();
        for (const auto& m : moves) {
            sim_board.update_board(m);
            best = max(best, minimax(sim_board, depth + 1, alpha, beta, false));
            sim_board.undo_move(m);
            alpha = max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    }

    int best = numeric_limits<int>::max();
    for (const auto& m : moves) {
        sim_board.update_board(m);
        best = min(best, minimax(sim_board, depth + 1, alpha, beta, true));
        sim_board.undo_move(m);
        beta = min(beta, best);
        if (beta <= alpha) break;
    }
    return best;
}

optional<Move<char>> FourbyFourMinimaxPlayer::choose_move() {
    const Board<char>* board = this->get_board_ptr();
    if (!board) return nullopt;

    unique_ptr<Board<char>> sim_board = board->clone();
    if (!sim_board) return nullopt;

    vector<Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return nullopt;

    for (const auto& m : candidates) {
        sim_board->update_board(m);
        bool wins = sim_board->is_win(self_probe);
        sim_board->undo_move(m);
        if (wins) return m;
    }

    vector<Move<char>> safe_moves;
    for (const auto& m : candidates) {
        sim_board->update_board(m);
        bool safe = true;
        auto replies = sim_board->get_valid_moves(opponent_symbol());
        for (const auto& om : replies) {
            sim_board->update_board(om);
            bool opp_wins = sim_board->is_win(opp_probe);
            sim_board->undo_move(om);
            if (opp_wins) {
                safe = false;
                break;
            }
        }
        sim_board->undo_move(m);
        if (safe) safe_moves.push_back(m);
    }

    const vector<Move<char>>& pool = safe_moves.empty() ? candidates : safe_moves;

    int best_score = numeric_limits<int>::min();
    vector<Move<char>> best_moves;

    for (const auto& m : pool) {
        sim_board->update_board(m);
        int s = minimax(*sim_board, 0, numeric_limits<int>::min(), numeric_limits<int>::max(), false);
        sim_board->undo_move(m);

        if (s > best_score) {
            best_score = s;
            best_moves.clear();
            best_moves.push_back(m);
        } else if (s == best_score) {
            best_moves.push_back(m);
        }
    }

    static mt19937 rng(random_device{}());
    uniform_int_distribution<size_t> dist(0, best_moves.size() - 1);
    return best_moves[dist(rng)];
}
// ==================== FourByFourConsoleUI ====================

FourbyFourConsoleUI::FourbyFourConsoleUI()
    : ConsoleUI<char>(3) {
}

array<shared_ptr<Player<char>>, 2> FourbyFourConsoleUI::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<Player<char>> {
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        switch (type) {
        case PlayerType::RANDOM:
            return make_shared<RandomPlayer<char>>(name, symbol);
        case PlayerType::AI:
            return make_shared<FourbyFourMinimaxPlayer>(name, symbol);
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

optional<Move<char>> FourbyFourConsoleUI::get_human_move(const Player<char>& player) {
    int from_x, from_y;
    int to_x, to_y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter current piece position (from_row from_column)(0 to 3): ";
    while (!(cin >> from_x >> from_y) || from_x < 0 || from_x > 3 || from_y < 0 || from_y > 3 ) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter valid position: ";
    }
    cout<<"Enter target position (to_row to_column)(0 to 3): ";
      while (!(cin >> to_x >> to_y) 
      || to_x <0 || to_x > 3 || to_y < 0 || to_y > 3) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter valid target: ";
    }
    return Move<char>(to_x, to_y, player.get_symbol(), from_x, from_y);
}