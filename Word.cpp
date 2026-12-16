#include "Word.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <fstream>
#include <stdexcept>

using namespace std;
using namespace bgf;

//==================== WordBoard ====================

WordBoard::WordBoard()
    : Board<char>(3, 3, BLANK)
{
    load_dictionary();
}

void WordBoard::load_dictionary()
{
    ifstream file("dic.txt");
    if (!file.is_open())
    {
        throw runtime_error("Could not open dic.txt");
    }
    string word;
    while (file >> word)
    {
        dictionary.push_back(word);
    }
}

bool WordBoard::update_board(const Move<char> &move)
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

bool WordBoard::undo_move(const Move<char> &move)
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

bool WordBoard::has_word() const
{
    string word;
    for (int i = 0; i < 3; ++i)
    {
        if (board[i][0] != ' ' && board[i][1] != ' ' && board[i][2] != ' ')
        {
            word = string(1, (board[i][0])) + (board[i][1]) + (board[i][2]);
            if (find(dictionary.begin(), dictionary.end(), word) != dictionary.end())
            {
                return true;
            }
        }
    }
    for (int i = 0; i < 3; ++i)
    {
        if (board[0][i] != ' ' && board[1][i] != ' ' && board[2][i] != ' ')
        {
            word = string(1, (board[0][i])) + (board[1][i]) + (board[2][i]);
            if (find(dictionary.begin(), dictionary.end(), word) != dictionary.end())
            {
                return true;
            }
        }
    }
    if (board[0][0] != ' ' && board[1][1] != ' ' && board[2][2] != ' ')
    {
        word = string(1, (board[0][0])) + (board[1][1]) + (board[2][2]);
        if (find(dictionary.begin(), dictionary.end(), word) != dictionary.end())
        {
            return true;
        }
    }
    if (board[0][2] != ' ' && board[1][1] != ' ' && board[2][0] != ' ')
    {
        word = string(1, (board[0][2])) + (board[1][1]) + (board[2][0]);
        if (find(dictionary.begin(), dictionary.end(), word) != dictionary.end())
        {
            return true;
        }
    }
    return false;
}

bool WordBoard::is_win(const Player<char> &player) const
{
    return has_word();
}

bool WordBoard::is_draw(const Player<char> &player) const
{
    return n_moves == 9 && !is_win(player);
}

unique_ptr<Board<char>> WordBoard::clone() const
{
    return make_unique<WordBoard>(*this);
}

vector<Move<char>> WordBoard::get_valid_moves(char symbol) const
{
    vector<Move<char>> moves;
    moves.reserve((9 - n_moves) * 26);

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == BLANK)
            {
                for (char k = 'A'; k <= 'Z'; k++)
                    moves.emplace_back(i, j, k);
            }
        }
    }
    return moves;
}

// ====================WordMinimaxPlayer====================
WordMinimaxPlayer::WordMinimaxPlayer(string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI)
{
}

optional<Move<char>> WordMinimaxPlayer::choose_move()
{
    const Board<char> *original_board = this->get_board_ptr();

    if (!original_board)
        return nullopt;

    auto sim_board = original_board->clone();

    vector<Move<char>> moves =
        sim_board->get_valid_moves(this->symbol);

    if (moves.empty())
        return nullopt;

    int best_score = numeric_limits<int>::min();
    optional<Move<char>> best_move;

    for (const auto &move : moves)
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
int WordMinimaxPlayer::minimax(
    Board<char> &sim_board,
    int depth,
    bool is_maximizing) const
{
    const WordBoard *word_board =
        dynamic_cast<const WordBoard *>(&sim_board);

    if (!word_board)
        return 0;

    if (word_board->has_word())
    {
        if (is_maximizing)
            return -100 + depth;

        return 100 - depth;
    }

    const int MAX_DEPTH = 1;

    if (depth >= MAX_DEPTH)
        return 0;

    vector<Move<char>> moves =
        sim_board.get_valid_moves(this->symbol);

    if (moves.empty())
        return 0;

    int best_score;

    if (is_maximizing)
        best_score = numeric_limits<int>::min();
    else
        best_score = numeric_limits<int>::max();

    for (const auto &move : moves)
    {
        sim_board.update_board(move);

        int score = minimax(
            sim_board,
            depth + 1,
            !is_maximizing);

        sim_board.undo_move(move);

        if (is_maximizing)
            best_score = max(best_score, score);
        else
            best_score = min(best_score, score);
    }

    return best_score;
}
// ==================== WordUI ====================

WordUI::WordUI()
    : ConsoleUI<char>(3)
{
}

void WordUI::display_rules() const
{
    cout << "\n========== WORD GAME ==========\n";
    cout << "Examples of valid 3-letter words:\n\n";

    cout << "CAT   DOG   BAT   CAR   BUS\n";
    cout << "BED   BAG   BOX   BOY   CUP\n";
    cout << "PEN   HAT   KEY   MAP   TOP\n";
    cout << "MAN   MOM   DAD   EGG   FAN\n";
    cout << "RED   BIG   HOT   NEW   OLD\n";
    cout << "RUN   FUN   WIN   YES   DAY\n";
    cout << "AIR   SEA   ICE   SKY   FLY\n";
    cout << "POT   JAM   CAN   SUN\n";
    cout << "================================\n\n";
}

array<shared_ptr<Player<char>>, 2> WordUI::setup_players()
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
            return make_shared<WordMinimaxPlayer>(name, symbol);
        case PlayerType::HUMAN:
        default:
            return make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player 1", '1'),
        create_player("Player 2", '2')};
}

optional<Move<char>> WordUI::get_human_move(const Player<char> &player)
{
    int x, y;
    char ch;
    cout << "\n"
         << player.get_name() << " (" << player.get_symbol()
         << "), enter the character (A to Z) and the position x and y (0 to 2) like -> (A 1 2): ";

    while (!(cin >> ch >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2 || ch < 'A' || ch > 'Z')
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input!\n"
             << "Please enter the position between (0 - 2) and capital character ('A' - 'Z'): ";
    }
    return Move<char>(x, y, ch);
}