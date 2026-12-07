#pragma once
 
#include "BoardGame_Framework.h" 

#include <vector>
using namespace std;
using namespace bgf;

class MemoryBoard : public Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    MemoryBoard();

    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    vector<vector<char>> get_display_matrix() const;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};

class MemoryConsoleUI : public ConsoleUI<char> {
public:
    MemoryConsoleUI();

    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};