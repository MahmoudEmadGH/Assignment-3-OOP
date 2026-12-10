#include "misere_game.h"

//----------------------MisereBoard----------------------

MisereBoard::MisereBoard()
    : Board<char>(3, 3, BLANK) {
}

bool MisereBoard::update_board(const Move<char>& move) {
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


bool MisereBoard::is_win(const Player<char>& player) const {
    return false;
}

bool MisereBoard::is_draw(const Player<char>& player) const {
    return n_moves == 9;
}

bool MisereBoard::is_lose(const Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

unique_ptr<Board<char>> MisereBoard::clone() const {
    return make_unique<MisereBoard>(*this);
}

bool MisereBoard::undo_move(const Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != move.get_symbol()) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;

    return true;
}

vector<Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

//-------------------------MisereAIPlayer-----------------------------
MisereAIPlayer::MisereAIPlayer(string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {
}

char MisereAIPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

bool MisereAIPlayer::has_three(const Board<char>& board, char s) const {
    const auto& b = board.get_board_matrix();

    for (int i = 0; i < 3; ++i) {
        if ((b[i][0] == s && b[i][1] == s && b[i][2] == s) ||
            (b[0][i] == s && b[1][i] == s && b[2][i] == s)) {

            return true;
        }
    }
    return (b[0][0] == s && b[1][1] == s && b[2][2] == s) ||
           (b[0][2] == s && b[1][1] == s && b[2][0] == s);
}

int MisereAIPlayer::minimax(Board<char>& board, int depth, bool is_maximizing) {

    if (has_three(board, this->symbol))
        return -10 + depth;
    if (has_three(board, opponent_symbol()))
        return 10 - depth;
    if (board.get_n_moves() == 9)
        return 0;
    char current_symbol = is_maximizing
        ? this->symbol
        : opponent_symbol();
    vector<Move<char>> moves = board.get_valid_moves(current_symbol);
    if (is_maximizing) {
        int best_score = numeric_limits<int>::min();
        for (const auto& move : moves) {
            board.update_board(move);
            int score = minimax(board, depth + 1, false);
            board.undo_move(move);
            best_score = max(best_score, score);
        }
        return best_score;
    }

    else {
        int best_score = numeric_limits<int>::max();

        for (const auto& move : moves) {
            board.update_board(move);
            int score = minimax(board, depth + 1, true);
            board.undo_move(move);
            best_score = min(best_score, score);
        }
        return best_score;
    }
}

optional<Move<char>> MisereAIPlayer::choose_move() {

    const Board<char>* original_board = this->get_board_ptr();

    if (!original_board)
        return nullopt;
    auto sim_board = original_board->clone();
    if (!sim_board)
        return nullopt;
    vector<Move<char>> moves =
        sim_board->get_valid_moves(this->symbol);
    if (moves.empty())
        return nullopt;
    int best_score = numeric_limits<int>::min();
    optional<Move<char>> best_move = nullopt;

    for (const auto& move : moves) {

        sim_board->update_board(move);
        int score = minimax(*sim_board, 1, false);
        sim_board->undo_move(move);
        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}


//-----------------------MisereConsoleUI-------------------------

MisereConsoleUI::MisereConsoleUI()
    : ConsoleUI<char>(3) {
}

array<shared_ptr<Player<char>>, 2> MisereConsoleUI::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<Player<char>> {
        string name = prompt_player_name(label);
        int type;
        cout<<"Choose Player "<<symbol<<" type:\n1. Human\n2. Random Computer \n3. Smart AI\n> ";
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
        return make_shared<MisereAIPlayer>(name, symbol);
        default:
        return make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<Move<char>> MisereConsoleUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return Move<char>(x, y, player.get_symbol());
}
