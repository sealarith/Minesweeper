/*
  ADD timer | checked
  ADD color | checked
  ADD statistic (int gamesPlayed; int gamesWon; int bestTime; double winRate; int gameLose, string timePlayed) |  in progress
  ADD save/load, clear 
  ADD flag (maybe) to Flags act as visual markers to prevent you from accidentally clicking a dangerous tile. 
  ADD different difficulty levels
*/

#include <iostream>
#include "sweep.h"
using namespace std;

int main(){
    srand(time(0));
    string choice;

    cout << "\n-----WELCOME TO MINESWEEPER-----\n";
    cout << "PRESS ENTER TO PLAY: ";
    //cin.get();
    getline(cin, choice);
    sweep f1;
    if (choice == "stats"){
        f1.show_stats();
    }else if (choice == "help"){
        f1.help();
    }else if(choice.empty()){
        sweep f1;
        f1.real_board();
        for (int i=0;i<11;i++){
            f1.mine();
        }
        f1.adjacentmine();
        cout << endl;
        f1.print();
        f1.gameplay();

    }
    




    return 0;
}