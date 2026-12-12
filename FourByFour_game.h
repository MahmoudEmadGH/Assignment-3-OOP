#pragma once
#include "BoardGame_Framework.h" 

using namespace std;
using namespace bgf;

// ==================== FourbyFourBoard ====================

class FourbyFourBoard : public Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    FourbyFourBoard();

    bool update_board(const Move<char>& move) override;
    bool undo_move(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    unique_ptr<Board<char>> clone() const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};

// ==================== FourByFourMinimaxPlayer ====================

class FourbyFourMinimaxPlayer : public Player<char> {
private:
    Player<char> self_probe;
    Player<char> opp_probe;
    char opponent_symbol() const;
    int evaluate(const Board<char>& sim_board) const;
    int minimax(Board<char>& sim_board, int depth, int alpha, int beta, bool is_maximizing) const;

public:
    FourbyFourMinimaxPlayer(string name, char symbol);
    optional<Move<char>> choose_move() override;
};

// ==================== FourByFourConsoleUI ====================

class FourbyFourConsoleUI : public ConsoleUI<char> {
public:
    FourbyFourConsoleUI();
    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};