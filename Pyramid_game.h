#pragma once
 
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
using namespace std;
using namespace bgf;
class PyramidBoard : public Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    PyramidBoard();

    bool update_board(const Move<char>& move) override;
    bool undo_move(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;

    unique_ptr<Board<char>> clone() const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};

class PyramidMinimaxPlayer : public Player<char> {
private:
    char opponent_symbol() const;
    int minimax(Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    PyramidMinimaxPlayer(string name, char symbol);

    optional<Move<char>> choose_move() override;
};

class PyramidConsoleUI : public ConsoleUI<char> {
public:
    PyramidConsoleUI();
    void display_board_matrix(const vector<vector<char>>& matrix) const override;
    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};