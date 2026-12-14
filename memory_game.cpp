#include "memory_game.h"

//----------------------MemoryBoard----------------------

MemoryBoard::MemoryBoard()
    : Board<char>(3, 3, BLANK) {
}

bool MemoryBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}


bool MemoryBoard::is_win(const Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool MemoryBoard::is_draw(const Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}


vector<Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

vector<vector<char>>MemoryBoard::get_display_matrix()const {
	auto display = board;
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			if (display[i][j] != BLANK) {
				display[i][j] = '0';
			}
		}
	}
	return display;
}

//-----------------------MemoryConsoleUI-------------------------

MemoryConsoleUI::MemoryConsoleUI()
    : ConsoleUI<char>(3) {
}

array<shared_ptr<Player<char>>, 2> MemoryConsoleUI::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<Player<char>> {
        string name = prompt_player_name(label);
        int type;
        cout<<"Choose Player "<<symbol<<" type:\n1. Human\n2. Random Computer \n> ";
        while (!(cin >> type) || type < 1 || type > 2) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice. Enter 1, 2: ";
        }
        switch (type) {
        case 1:
        PlayerType::HUMAN;
        return make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
        case 2:
        PlayerType::RANDOM;
        return make_shared<RandomPlayer<char>>(name, symbol);
        default:
        return make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<Move<char>> MemoryConsoleUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return Move<char>(x, y, player.get_symbol());
}
