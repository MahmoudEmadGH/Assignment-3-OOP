#pragma once

#include "BoardGame_Framework.h" 
#include <optional>
#include <algorithm>
#include <vector>
using namespace std;
using namespace bgf;

class DiamondBoard : public Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    DiamondBoard();

    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    //vector<vector<char>> get_display_matrix() const;
    vector<Move<char>> get_valid_moves(char symbol) const override;
    bool undo_move(const Move<char>& move) override;
    unique_ptr<Board<char>> clone() const override;
};

class DiamondAIPlayer : public Player<char> {
private:
    char opponent_symbol() const;

    int minimax(
        Board<char>& sim_board,
        int depth,
        bool is_maximizing
    ) const;

public:
    DiamondAIPlayer(string name, char symbol);

    optional<Move<char>> choose_move() override;
    int evaluate_board(Board<char>& sim_board) const;
};

class DiamondUI : public ConsoleUI<char> {
public:
    DiamondUI();
    void display_board_matrix(const vector<vector<char>>& matrix) const override;


    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;

};