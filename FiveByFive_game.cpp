#include "FiveByFive_game.h"

//---------------FivebyFiveBoard----------------

FivebyFiveBoard::FivebyFiveBoard() : Board<char>(5, 5, BLANK)
{
}

bool FivebyFiveBoard::update_board(const Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK)
    {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool FivebyFiveBoard::undo_move(const Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK)
    {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

int FivebyFiveBoard::sumOfscore(char s) const
{
    int counter = 0;
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            //=== Chek for diagonal ===
            if (board[i][j] == s && (i + 2) < 5 && (j + 2) < 5 && board[i + 1][j + 1] == s && board[i + 2][j + 2] == s)
            {
                counter++;
            }
            if (board[i][j] == s && (i + 2) < 5 && (j - 2) >= 0 && board[i + 1][j - 1] == s && board[i + 2][j - 2] == s)
            {
                counter++;
            }
            //== Chek for rows ===
            if (board[i][j] == s && (j + 2) < 5 && board[i][j + 1] == s && board[i][j + 2] == s)
            {
                counter++;
            }
            //=== Chek for columns ===
            if (board[i][j] == s && (i + 2) < 5 && board[i + 1][j] == s && board[i + 2][j] == s)
            {
                counter++;
            }
        }
    }
    return counter;
}

bool FivebyFiveBoard::is_win(const Player<char> &player) const
{
    char sym_player1 = player.get_symbol();
    char sym_player2;
    if (sym_player1 == 'X')
    {
        sym_player2 = 'O';
    }
    else
    {
        sym_player2 = 'X';
    }
    return (n_moves == 24 && (sumOfscore(sym_player1) > sumOfscore(sym_player2)));
}
bool FivebyFiveBoard::is_lose(const Player<char> &player) const
{
    char sym_player1 = player.get_symbol();
    char sym_player2;
    if (sym_player1 == 'X')
    {
        sym_player2 = 'O';
    }
    else
    {
        sym_player2 = 'X';
    }
    return (n_moves == 24 && (sumOfscore(sym_player1) < sumOfscore(sym_player2)));
}

bool FivebyFiveBoard::is_draw(const Player<char> &player) const
{
    return n_moves == 24 && !is_win(player) && !is_lose(player);
}

unique_ptr<Board<char>> FivebyFiveBoard::clone() const
{
    return make_unique<FivebyFiveBoard>(*this);
}

vector<Move<char>> FivebyFiveBoard::get_valid_moves(char symbol) const
{
    vector<Move<char>> moves;

    for (int i = 0; i < 5; ++i)
    {
        for (int j = 0; j < 5; ++j)
        {
            if (board[i][j] == BLANK)
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

//---------------Minimax Player--------------
FiveByFiveMinimaxPlayer::FiveByFiveMinimaxPlayer(string name, char symbol)
    : Player<char>(move(name), symbol, PlayerType::AI)
{
}

char FiveByFiveMinimaxPlayer::opponent_symbol() const
{
    return (this->symbol == 'X') ? 'O' : 'X';
}

int FiveByFiveMinimaxPlayer::evaluate(Board<char> &sim_board) const
{
    const FivebyFiveBoard *five_board =
        dynamic_cast<const FivebyFiveBoard *>(&sim_board);

    if (five_board == nullptr)
        return 0;

    int ai_score = five_board->sumOfscore(this->symbol);
    int opponent_score = five_board->sumOfscore(opponent_symbol());

    return ai_score - opponent_score;
}

int FiveByFiveMinimaxPlayer::minimax(Board<char> &sim_board, int depth, bool is_maximizing) const
{
    Player<char> self_probe(get_name(), get_symbol(), PlayerType::AI);

    if (sim_board.game_is_over(self_probe))
    {
        if (sim_board.is_win(self_probe))
            return 100 - depth;

        if (sim_board.is_lose(self_probe))
            return -100 + depth;

        return 0;
    }

    if (depth >= 4)
        return evaluate(sim_board);

    if (is_maximizing)
    {
        int best_score = numeric_limits<int>::min();

        for (const auto &move : sim_board.get_valid_moves(get_symbol()))
        {
            sim_board.update_board(move);

            int score = minimax(sim_board, depth + 1, false);

            sim_board.undo_move(move);

            best_score = max(best_score, score);
        }

        return best_score;
    }
    else
    {
        int best_score = numeric_limits<int>::max();

        for (const auto &move : sim_board.get_valid_moves(opponent_symbol()))
        {
            sim_board.update_board(move);

            int score = minimax(sim_board, depth + 1, true);

            sim_board.undo_move(move);

            best_score = min(best_score, score);
        }

        return best_score;
    }
}

optional<Move<char>> FiveByFiveMinimaxPlayer::choose_move()
{
    const Board<char> *board = get_board_ptr();

    if (!board)
        return nullopt;

    unique_ptr<Board<char>> sim_board = board->clone();

    if (!sim_board)
        return nullopt;

    vector<Move<char>> candidates = sim_board->get_valid_moves(get_symbol());

    if (candidates.empty())
        return nullopt;

    int best_score = numeric_limits<int>::min();
    optional<Move<char>> best_move = nullopt;

    for (const auto &move : candidates)
    {
        sim_board->update_board(move);

        int score = minimax(*sim_board, 0, false);

        sim_board->undo_move(move);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

//---------------FivebyFiveUI----------------

FivebyFiveUI::FivebyFiveUI()
    : ConsoleUI<char>(5)
{
}

array<shared_ptr<Player<char>>, 2> FivebyFiveUI::setup_players()
{
    auto create_player = [this](const string &label, char symbol) -> shared_ptr<Player<char>>
    {
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case PlayerType::RANDOM:
            return make_shared<RandomPlayer<char>>(name, symbol);
        case PlayerType::AI:
            return make_shared<FiveByFiveMinimaxPlayer>(name, symbol);
        case PlayerType::HUMAN:
        default:
            return make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')};
}

optional<Move<char>> FivebyFiveUI::get_human_move(const Player<char> &player)
{
    int x, y;
    cout << "\n"
         << player.get_name() << " (" << player.get_symbol()
         << "), enter x and y (0 to 4): ";

    while (!(cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return Move<char>(x, y, player.get_symbol());
}