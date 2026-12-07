#pragma once

#include "BoardGame_Framework.h"
#include <set>
#include <vector>
#include <memory>
#include <optional>
#include <array>

class NumericalBoard : public bgf::Board<int>
{
private:
    static constexpr int BLANK = 0;
    std::set<int> available_odd{1, 3, 5, 7, 9};
    std::set<int> available_even{2, 4, 6, 8};
    bool is_line_15(int a, int b, int c) const;
    bool is_odd_turn() const;

public:
    NumericalBoard();
    bool update_board(const bgf::Move<int> &move) override;
    bool is_win(const bgf::Player<int> &player) const override;
    bool is_draw(const bgf::Player<int> &player) const override;
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
    bool undo_move(const bgf::Move<int> &move) override;
    std::unique_ptr<bgf::Board<int>> clone() const override;
    const std::set<int> &get_available_odd() const;
    const std::set<int> &get_available_even() const;
};

class NumericalConsoleUI : public bgf::ConsoleUI<int>
{
public:
    NumericalConsoleUI();

    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int> &player) override;
};