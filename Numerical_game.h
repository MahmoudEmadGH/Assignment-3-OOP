#pragma once

#include "BoardGame_Framework.h"

using namespace std;
using namespace bgf;

class NumericalCosoleUI : public ConsoleUI<int>
{
public:
    NumericalCosoleUI();

    array<shared_ptr<Player<int>>, 2> setup_players() override;
    optional<Move<int>> get_human_move(const Player<int> &player) override;
};