#include "Four-in-a-row.h"

#include <iostream>
#include <algorithm>
#include <limits>

using namespace std;
using namespace bgf;

 Four_in_a_row_Board::Four_in_a_row_Board() :Board<char>(6,7, BLANK){}

bool Four_in_a_row_Board::update_board(const Move<char>& move) {
    int col = move.get_y();
    char sym = move.get_symbol();
     if(col<0 || col>= columns || sym==BLANK ){
        return false;
     }

    for(int r = rows-1;r >= 0 ;--r){
        if(board[r][col]== BLANK){
            board[r][col] = sym;
            ++n_moves;
            return true;

        }
    }
    return false;
}
bool Four_in_a_row_Board:: undo_move(const Move<char>& move) {
    int col = move.get_y();
    char sym = move.get_symbol();
    if(col<0 || col>= columns  ){
        return false;
    }

    for(int r = 0 ;r < rows ;++r){
        if(board[r][col]!= BLANK){
            board[r][col] = BLANK;
            --n_moves;
            return true;

        }
    }
    return false;
}

bool Four_in_a_row_Board::has_four(char s) const{
    const int dirs[4][2] = {{0,1},{1,0},{1,1},{1,-1}};
    for(int r = 0;r < rows; ++r){
        for(int c = 0; c < columns; ++c){
            if(board[r][c] != s) continue;
            for (const auto& d : dirs){
                int count = 1;
                for(int k = 1; k < 4; ++k){
                    int nr = r+d[0]*k, nc= c+d[1]*k;
                    if(! in_bounds(nr,nc) || board[nr][nc]!= s) break;
                    ++count;
                }
                if(count == 4) return true;    

            }
            
        }
    }
    return false;
}

bool Four_in_a_row_Board::is_win(const Player<char>& player)const{
    return has_four(player.get_symbol());
            
}
bool Four_in_a_row_Board::is_draw(const Player<char>& player)const{
    return n_moves == rows*columns && !is_win(player);
            
}
unique_ptr<Board<char>>Four_in_a_row_Board:: clone() const{
    return make_unique<Four_in_a_row_Board>(*this);
}

vector<Move<char>>Four_in_a_row_Board:: get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    moves.reserve(columns);
    for(int c = 0; c<columns; ++c){
        for(int r = rows-1;r >= 0 ;--r){
            if(board[r][c]== BLANK){
                moves.emplace_back(r, c, symbol);
                break;
            }    
        }
    }
    return moves;
}

Four_in_a_row_AIplayer ::Four_in_a_row_AIplayer(string name, char symbol ):Player<char>(move(name), symbol, PlayerType::AI){}
char Four_in_a_row_AIplayer::opponent_symbol()const{
    return (this->symbol == 'X')? 'O' : 'X';
}
int Four_in_a_row_AIplayer:: search(Four_in_a_row_Board& b, int depth, int alpha, int beta, bool is_maximizing) const{
    const char me = this->symbol;
    const char opp = opponent_symbol();

    if(b.has_four(me)) return 100000 + depth;
    if(b.has_four(opp)) return -100000 - depth;

    auto moves = b.get_valid_moves(is_maximizing ? me: opp);
    if (moves.empty()) return 0 ;
    if (depth ==0 ) return 0;

    sort(moves.begin(), moves.end() , [](const Move<char>& a, const Move<char>& c){
        return abs(a.get_y()-3) <abs(c.get_y()-3);
    });

    if(is_maximizing){
        int best = numeric_limits<int>::min();
        for(const auto&m : moves){
            b.update_board(m);
            best = max(best, search(b, depth-1, alpha, beta, false));
            b.undo_move(m);
            alpha = max(alpha, best);
            if(alpha >=beta ) break;

        }
        return best;
    }
    else{
        int best = numeric_limits<int>::max();
            for(const auto&m : moves){
                b.update_board(m);
                best = min(best, search(b, depth-1, alpha, beta, true));
                b.undo_move(m);
                beta = min(beta, best);
                if(alpha >=beta ) break;

        }
        return best;
    }
}

optional<Move<char>>Four_in_a_row_AIplayer:: choose_move(){
    const Board<char>* board = this->get_board_ptr();
    if(!board )return nullopt;
    
    unique_ptr<Board<char>> clone = board-> clone() ;
    Four_in_a_row_Board* sim = dynamic_cast<Four_in_a_row_Board*>(clone.get());
    if(!sim) return nullopt;

    auto candidates = sim->get_valid_moves(this->symbol);
    if(candidates.empty()) return nullopt;

    sort(candidates.begin(), candidates.end(), [](const Move<char>& a, const Move<char>& c){
        return abs(a.get_y()-3) <abs(c.get_y()-3);

    });

    int best_score = numeric_limits<int>::min();
    optional<Move<char>> best_move = nullopt; 
    
    for (const auto& m: candidates){
        sim->update_board(m);
        int score = search(*sim, MAX_DEPTH-1, numeric_limits<int>::min(), numeric_limits<int>::max(), false);
        sim->undo_move(m);

        if(score>best_score){
            best_score = score;
            best_move = m ;
        }
    }
    return best_move;
}
Four_in_a_row_UI::Four_in_a_row_UI():ConsoleUI<char>(3){}
array<shared_ptr<Player<char>>,2>Four_in_a_row_UI::setup_players(){

    auto create_player = [this](const string& label, char symbol)-> shared_ptr<Player<char>>{
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        switch (type){
        case PlayerType::RANDOM:
            return make_shared<RandomPlayer<char>>(name, symbol);
        case PlayerType::AI:
            return make_shared<Four_in_a_row_AIplayer>(name, symbol);
        case PlayerType::HUMAN:
        default: 
            
            return make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
        }             
        };
    return{
        create_player("player X", 'X'),
        create_player("player O",'O')

    } ;   
}

optional<Move<char>> Four_in_a_row_UI::get_human_move(const Player<char>& player){
    int col;
    cout<< "\n" <<player.get_name() <<" ("<<player.get_symbol() << "), choose a column (0 to 6):";

    while(!(cin >>col) ||col< 0 ||col > 6){
        cin.clear();
        cin.ignore( numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid column. Please enter a number between 0 and 6: ";

    }
    return Move< char>(0, col, player.get_symbol());

}




    
