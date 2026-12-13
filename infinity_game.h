#pragma once
 
#include "BoardGame_Framework.h" 
#include <queue>
#include <vector>
using namespace std;
using namespace bgf;

class InfinityBoard : public Board<char> {
private:
    static constexpr char BLANK = ' ';
    queue<pair<int,int>>coordinates;
public:
    InfinityBoard();

    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};

class InfinityConsoleUI : public ConsoleUI<char> {
public:
    InfinityConsoleUI();

    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};