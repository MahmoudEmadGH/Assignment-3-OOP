#pragma once 

# include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include<optional>
#include <string>
#include <vector>

class SUSBoard : public bgf::Board<char>{
    private:
       static constexpr char BLANK =' ';
       int s_score = 0 ;
       int u_score = 0 ;
       int count_sus_at(int x , int y)const;
     
    public:
       SUSBoard();
       
       bool update_board(const bgf::Move<char> &move) override;
       bool undo_move(const bgf::Move<char> &move) override;
       bool is_win(const bgf::Player<char> &player) const override;
       bool is_lose(const bgf::Player<char> &player) const override;
       bool is_draw(const bgf::Player<char> &player) const override;
       
        std::unique_ptr<bgf::Board<char>> clone() const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

        int get_score(char symbol)const;
        bool is_full()const;

};

class SUSminmaxPlayer: public bgf::Player<char>{
    private:
       char opponent_symbol() const;
       int minmax(SUSBoard& sim_board, bool is_maximizing)const;
    public:
       SUSminmaxPlayer(std::string name, char symbol);
       std::optional<bgf::Move<char>> choose_move() override;

};

class SUSconsoleUI : public bgf::ConsoleUI<char>{
   private:
      std::shared_ptr <SUSBoard> board_view;  
  
   public:
     SUSconsoleUI();
     void attach_board(std::shared_ptr<SUSBoard>b );

     std::array<std::shared_ptr<bgf::Player<char>>, 2>setup_players() override;
     std::optional<bgf::Move<char>>get_human_move(const bgf::Player<char>& player) override;

};


