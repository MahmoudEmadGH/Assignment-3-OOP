#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace std;
using namespace bgf;
//-------------------Board-------------
class FivebyFiveBoard : public Board<char>
{
private:
    static constexpr char BLANK = ' ';

public:
    FivebyFiveBoard();
    int sumOfscore(char s) const;
    bool update_board(const Move<char> &move) override;
    bool undo_move(const Move<char> &move) override;
    bool is_win(const Player<char> &player) const override;
    bool is_lose(const Player<char> &player) const override;
    bool is_draw(const Player<char> &player) const override;

    unique_ptr<Board<char>> clone() const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};
//--------------------Minimax Player--------------
class FiveByFiveMinimaxPlayer : public Player<char>
{
private:
    char opponent_symbol() const;
    int minimax(Board<char> &sim_board, int depth, bool is_maximizing) const;
    int evaluate(Board<char> &sim_board) const;

public:
    FiveByFiveMinimaxPlayer(string name, char symbol);
    optional<Move<char>> choose_move() override;
};

//------------------------UI----------------------
class FivebyFiveUI : public ConsoleUI<char>
{
public:
    FivebyFiveUI();

    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char> &player) override;
};