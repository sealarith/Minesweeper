/*
  ADD timer | checked
  ADD color | checked
  ADD statistic (int gamesPlayed; int gamesWon; int bestTime; double winRate; int gameLose, string timePlayed) |  checked
  ADD save/load, clear | check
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
    }else if (choice == "clear"){
        f1.clear_stats();
    }else if (choice == "help"){
        f1.help();
    }else if(choice.empty()){
        // f1.real_board();
        // for (int i=0;i<11;i++){
        //     f1.mine();
        // }
        // f1.adjacentmine();
        // cout << endl;
        // f1.print();
        f1.timer_start();
        int boo;
        cin >> boo;
        if (boo == 1){
            cout << "win";
            f1.timer_ends();
            f1.get_stats(true);
        }else{
            cout << "lose";
            f1.timer_ends();
            f1.get_stats(false);

        }

        // f1.gameplay();
    }

    cout << endl;
    return 0;
}