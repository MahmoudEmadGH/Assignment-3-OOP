#include "Numerical_game.h"

using namespace std;
using namespace bgf;

NumericalCosoleUI::NumericalCosoleUI() : ConsoleUI<int>(3)
{
}

array<shared_ptr<Player<int>>, 2> NumericalCosoleUI::setup_players()
{
    auto create_player = [this](const string &label, int symbol) -> shared_ptr<Player<int>>
    {
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case PlayerType::RANDOM:
            return make_shared<RandomPlayer<int>>(name, symbol);
        case PlayerType::HUMAN:
        default:
            return make_shared<Player<int>>(name, symbol, PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player 1", 1),
        create_player("Player 2", 2)};
}

optional<Move<int>> NumericalCosoleUI::get_human_move(const Player<int> &player)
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