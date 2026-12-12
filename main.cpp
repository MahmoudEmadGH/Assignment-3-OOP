#include "BoardGame_Framework.h"
#include "Numerical_game.h"
#include "memory_game.h"
#include "misere_game.h"
#include "diamond_game.h"
#include <iostream>

void play_memoryGame()
{
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_NumericalGame()
{
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_MisereGame(){
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_DiamondGame(){
    auto ui = std::make_shared<DiamondUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();   
}

int main()
{
    while (true)
    {
        std::cout << "\n==============================\n"
                  << "      Board Games Menu\n"
                  << "==============================\n"
                  << "1. Memory Tic-Tac-Toe (3x3)\n"
                  << "2. Numerical Tic-tac-toe (3x3)\n"
                  << "3. Misere tic-tac-toe (3X3)\n"
                  << "4. Diamond Tic-Tac-Toe (5X5)\n"
                  << "0. Exit\n"
                  << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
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
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}