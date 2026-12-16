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
class WordBoard : public Board<char>
{
private:
    static constexpr char BLANK = ' ';
    vector<string> dictionary;
    void load_dictionary();

public:
    WordBoard();
    bool update_board(const Move<char> &move) override;
    bool undo_move(const Move<char> &move) override;
    bool is_win(const Player<char> &player) const override;
    bool is_draw(const Player<char> &player) const override;
    bool has_word() const;

    unique_ptr<Board<char>> clone() const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};

//-------------------AI_Player-------------
class WordMinimaxPlayer : public Player<char>
{
private:
    int minimax(Board<char> &sim_board, int depth, bool is_maximizing) const;

public:
    WordMinimaxPlayer(string name, char symbol);
    optional<Move<char>> choose_move() override;
};
//-------------------UI-------------
class WordUI : public ConsoleUI<char>
{
public:
    WordUI();
    void display_rules() const;
    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char> &player) override;
};