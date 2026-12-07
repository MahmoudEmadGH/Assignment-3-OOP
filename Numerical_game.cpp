#include "Numerical_game.h"

using namespace std;
using namespace bgf;

NumericalBoard::NumericalBoard() : Board<int>(3, 3, BLANK) {}
bool NumericalBoard::is_odd_turn() const
{
    return (n_moves % 2 == 0);
}
bool NumericalBoard::is_line_15(int a, int b, int c) const
{
    return a != BLANK && b != BLANK && c != BLANK && (a + b + c == 15);
}
bool NumericalBoard::update_board(const Move<int> &move)
{
    if (move.has_origin())
    {
        return false;
    }

    int x = move.get_x();
    int y = move.get_y();
    int val = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK)
    {
        return false;
    }
    if (is_odd_turn())
    {
        if (available_odd.find(val) == available_odd.end())
        {
            return false;
        }
        available_odd.erase(val);
    }
    else
    {
        if (available_even.find(val) == available_even.end())
        {

            return false;
        }
        available_even.erase(val);
    }

    board[x][y] = val;
    ++n_moves;
    return true;
}
bool NumericalBoard::is_win(const Player<int> &player) const
{
    (void)player;
    for (int i = 0; i < 3; ++i)
    {
        if (is_line_15(board[i][0], board[i][1], board[i][2]) || is_line_15(board[0][i], board[1][i], board[2][i]))
        {
            return true;
        }
    }
    return is_line_15(board[0][0], board[1][1], board[2][2]) || is_line_15(board[0][2], board[1][1], board[2][0]);
}

bool NumericalBoard::is_draw(const Player<int> &player) const
{
    return (n_moves == 9) && !is_win(player);
}

vector<Move<int>> NumericalBoard::get_valid_moves(int symbol) const
{
    (void)symbol;
    vector<Move<int>> valid;
    const auto &pool = is_odd_turn() ? available_odd : available_even;

    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < columns; ++c)
        {
            if (board[r][c] == BLANK)
            {
                for (int num : pool)
                {
                    valid.emplace_back(r, c, num);
                }
            }
        }
    }
    return valid;
}

bool NumericalBoard::undo_move(const Move<int> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK || n_moves <= 0)
    {
        return false;
    }
    int val = board[x][y];
    board[x][y] = BLANK;
    --n_moves;

    if (val % 2 != 0)
    {
        available_odd.insert(val);
    }
    else
    {
        available_even.insert(val);
    }
    return true;
}
unique_ptr<Board<int>> NumericalBoard::clone() const
{
    return make_unique<NumericalBoard>(*this);
}
const set<int> &NumericalBoard::get_available_odd() const
{
    return available_odd;
}
const set<int> &NumericalBoard::get_available_even() const
{
    return available_even;
}

NumericalConsoleUI::NumericalConsoleUI() : ConsoleUI<int>(3)
{
}

array<shared_ptr<Player<int>>, 2> NumericalConsoleUI::setup_players()
{
    auto create_player = [this](const string &label, int symbol) -> shared_ptr<Player<int>>
    {
        string name = prompt_player_name(label);

        int choice;
        cout << "\nChoose " << label << " type:\n";
        cout << "1. Human\n";
        cout << "2. Random Computer\n";
        cout << "Enter choice: ";

        while (!(cin >> choice) || choice < 1 || choice > 2)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice. Enter 1 or 2: ";
        }

        switch (choice)
        {
        case 1:
            return make_shared<Player<int>>(name, symbol, PlayerType::HUMAN);
        case 2:
            return make_shared<RandomPlayer<int>>(name, symbol);
        default:
            return make_shared<Player<int>>(name, symbol, PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player 1", 1),
        create_player("Player 2", 2)};
}

optional<Move<int>> NumericalConsoleUI::get_human_move(const Player<int> &player)
{
    int x, y, value;
    cout << "\n"
         << player.get_name() << " (" << player.get_symbol()
         << "), enter x and y (0 to 2) and the value (1 - 9) : ";

    while (!(cin >> x >> y >> value) || x < 0 || x > 2 || y < 0 || y > 2 || value < 1 || value > 9)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter three numbers (x , y) between 0 and 2 and (Value) between 1 and 9: ";
    }

    return Move<int>(x, y, value);
}