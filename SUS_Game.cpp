#include "SUS_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
using namespace std;
using namespace bgf;



SUSBoard::SUSBoard(): bgf::Board<char>(3,3,BLANK){}
int SUSBoard::count_sus_at(int x, int y) const{
    int count = 0;
    char sym = board[x][y];
    if(sym=='S'){
        for( int dx =-1;dx<=1;++dx){
            for( int dy =-1;dy<=1;++dy){
                if( dx== 0 && dy==0) continue;
                int x1 = x + dx, y1 = y +dy;
                int x2 = x+2*dx, y2 =y+2*dy;
                if(in_bounds(x1,y1)&&in_bounds(x2,y2)&&board[x1][y1]== 'U' && board[x2][y2]=='S'){
                    count++;
                }
            }    
        }
    }
    else if(sym=='U'){
        static const int dirs[4][2] = {{0,1},{1,0},{1,1},{1,-1}};
        for(const auto& d : dirs){
            int x1 = x-d[0], y1=y-d[1];
            int x2 = x+d[0], y2=y+d[1];
            if(in_bounds(x1,y1) && in_bounds(x2,y2)&& board[x1][y1]=='S'&&board[x2][y2]=='S') {
                ++count;

            }
        }
    }
    return count;
}
bool SUSBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
    if((sym!='S') && (sym!='U')||!in_bounds(x,y) || board[x][y]!=BLANK){
        return false;
    }
    board[x][y] = sym;
    ++n_moves;
    int points = count_sus_at(x,y);
    (sym=='S'? s_score : u_score)+=points;
    return true;
}

bool SUSBoard:: undo_move(const Move<char>& move) {
    int x = move.get_x();    
    int y = move.get_y();
    if(!in_bounds(x,y) || board[x][y]==BLANK){
        return false;
    }
    char sym =board[x][y] ;
    int points = count_sus_at(x,y);
    (sym=='S'? s_score : u_score) -= points;
    board[x][y]=BLANK;
    --n_moves;
    return true;
}

int SUSBoard::get_score(char symbol)const{
    return symbol == 'S'?s_score : u_score;
} 
bool SUSBoard::is_full() const{
    return n_moves == 9;

}
bool SUSBoard::is_win(const Player<char>& player)const{
    if(!is_full()) return false;
    char mine = player.get_symbol();
    char other = (mine=='S')? 'U' : 'S';
    return get_score(mine) > get_score(other);
}

bool SUSBoard::is_lose(const Player<char>& player)const{
    if(!is_full()) return false;
    char mine = player.get_symbol();
    char other = (mine=='S')? 'U' : 'S';
    return get_score(mine) < get_score(other);
}

bool SUSBoard::is_draw(const Player<char>& player)const{
    return is_full() && s_score ==u_score;
}
 
unique_ptr<Board<char>>SUSBoard:: clone() const {
    return make_unique<SUSBoard>(*this);
}

vector<Move<char>>SUSBoard:: get_valid_moves(char symbol) const{
    vector<Move<char>>moves;
    moves.reserve(9 - n_moves);

    for(int i = 0;i <rows ; ++i){
        for(int j = 0;j <columns ; ++j){
            if(board[i][j] == BLANK){
                moves.emplace_back(i,j,symbol);
            }
        }    
    }
    return moves;

}

SUSminmaxPlayer::SUSminmaxPlayer(string name ,char symbol):Player<char>(move(name), symbol , PlayerType::AI){}
char SUSminmaxPlayer:: opponent_symbol()const{
    return (this->symbol== 'S')? 'U':'S';

}

int SUSminmaxPlayer::minmax(SUSBoard& sim_board, bool is_maximizing) const{
    if(sim_board.is_full()){
        return sim_board.get_score(this->symbol )- sim_board.get_score(opponent_symbol());
    }
    if(is_maximizing){
        int best = numeric_limits<int>::min();
        for(const auto& move : sim_board.get_valid_moves(this->symbol)){
            sim_board.update_board(move);
            best= max(best, minmax(sim_board, false));
            sim_board.undo_move(move);
        }
        return best;

    }
    else{
        int best = numeric_limits<int>::max();
        for(const auto& move : sim_board.get_valid_moves(opponent_symbol())){
            sim_board.update_board(move);
            best= min(best, minmax(sim_board, true));
            sim_board.undo_move(move);
        }
        return best;

    }
}

optional<Move<char>> SUSminmaxPlayer::choose_move(){
    const Board<char>*board = this->get_board_ptr();
    if(!board) return nullopt;

    unique_ptr<Board<char>> clone= board->clone() ;
    SUSBoard*sim_board = dynamic_cast<SUSBoard*>(clone.get());
    if(!sim_board) return nullopt;
    
    vector<Move<char>>candidates = sim_board->get_valid_moves(this->symbol);
    if(candidates.empty()) return nullopt;

    int best_score = numeric_limits<int>::min();
    optional<Move<char>> best_move = nullopt; 

    for(const auto&m :candidates){
            sim_board->update_board(m);
            int score = minmax(*sim_board, false);
            sim_board->undo_move(m);

            if(score > best_score){
                best_score = score;
                best_move = m;
            }
    }    
        return best_move;

}
SUSconsoleUI::SUSconsoleUI():ConsoleUI<char>(3){}
void SUSconsoleUI::attach_board(shared_ptr<SUSBoard> b){
    board_view = move(b);

}
array<shared_ptr<Player<char>>,2> SUSconsoleUI::setup_players(){
    auto create_player = [this](const string& label, char symbol)->shared_ptr<Player<char>>{
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        switch (type){
        case PlayerType::RANDOM:
            return make_shared<RandomPlayer<char>>(name, symbol);
        case PlayerType::AI:
            return make_shared<SUSminmaxPlayer>(name, symbol);
        case PlayerType::HUMAN:
        default: 
            
            return make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
        }             
        };
    cout<< "\nPlayer 1 always plays 'S',Player 2 always plays'U'.\n";
    return{
        create_player("player S",'S'),create_player(" Player U",'U')

    };
}
optional<Move<char>>SUSconsoleUI::get_human_move(const Player<char>&player){
    if(board_view){
    cout << "\n score ->S: "<<board_view->get_score('S') <<" | U: "<< board_view->get_score('U') <<'\n';

    }
    int x,y;
    cout << player.get_name() <<" (" <<player.get_symbol() <<" ), enter x and y (0 to 2): ";

    while(!(cin>> x>> y) || x<0 ||x>2 ||y<0 ||y>2){
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 2: ";

    }
    return Move<char>(x,y,player.get_symbol());
}











