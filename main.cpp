#include "BoardGame_Framework.h"
#include "Numerical_game.h"
#include "memory_game.h"
#include "misere_game.h"
#include "FourByFour_game.h"
#include "FiveByFive_game.h"
#include "diamond_game.h"
#include "infinity_game.h"
#include "Pyramid_game.h"
#include "SUS_Game.h"
#include "Four-in-a-row.h"
#include "Word.h"
#include <iostream>

void play_memoryGame()
{
    auto ui = make_shared<MemoryConsoleUI>();
    auto board = make_shared<MemoryBoard>();
    auto players = ui->setup_players();
    GameEngine<char> game(board, players, ui);
    game.run();
}
void play_NumericalGame()
{
    auto ui = make_shared<NumericalConsoleUI>();
    auto board = make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    GameEngine<int> game(board, players, ui);
    game.run();
}

void play_MisereGame()
{
    auto ui = make_shared<MisereConsoleUI>();
    auto board = make_shared<MisereBoard>();
    auto players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}
void play_FourByFourGame()
{
    auto ui = make_shared<FourbyFourConsoleUI>();
    auto board = make_shared<FourbyFourBoard>();
    auto players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}
void play_DiamondGame()
{
    auto ui = std::make_shared<DiamondUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_InfinityGame()
{
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_FiveByFiveGame()
{
    auto ui = make_shared<FivebyFiveUI>();
    auto board = make_shared<FivebyFiveBoard>();
    auto players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}

void play_PyramidGame()
{
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_sus()
{
    auto ui = make_shared<SUSconsoleUI>();
    auto board = make_shared<SUSBoard>();
    ui->attach_board(board); // so the UI can print the scores
    auto players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_in_a_row()
{
    auto ui = make_shared<Four_in_a_row_UI>();
    auto board = make_shared<Four_in_a_row_Board>();
    auto players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}

void play_WordGame()
{
    auto ui = make_shared<WordUI>();
    ui->display_rules();
    auto board = make_shared<WordBoard>();
    auto players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();
}
int main()
{
    while (true)
    {
        cout << "\n==============================\n"
             << "      Board Games Menu\n"
             << "==============================\n"
             << "1. Memory Tic-Tac-Toe (3x3)\n"
             << "2. Numerical Tic-Tac-Toe (3x3)\n"
             << "3. Misere Tic-Tac-Toe (3X3)\n"
             << "4. Diamond Tic-Tac-Toe (5X5)\n"
             << "5. 4 x 4 Tic-Tac-Toe\n"
             << "6. Infinity Tic-Tac-Toe (3x3)\n"
             << "7. 5 x 5 Tic-Tac-Toe\n"
             << "8. Pyramid Tic-Tac-Toe \n"
             << "9. SUS Game(3x3)\n"
             << "10. Four in a row Game\n"
             << "11. Word Game\n"
             << "0. Exit\n"
             << "Choose a game: ";

        int choice;
        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0)
            break;

        switch (choice)
        {
        case 1:
            play_memoryGame();
            break;
        case 2:
            play_NumericalGame();
            break;
        case 3:
            play_MisereGame();
            break;
        case 4:
            play_DiamondGame();
            break;
        case 5:
            play_FourByFourGame();
            break;
        case 6:
            play_InfinityGame();
            break;
        case 7:
            play_FiveByFiveGame();
            break;
        case 8:
            play_PyramidGame();
            break;
        case 9:
            play_sus();
            break;
        case 10:
            play_four_in_a_row();
            break;
        case 11:
            play_WordGame();
            break;

        default:
            cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}