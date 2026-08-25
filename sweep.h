#ifndef SWEEP_H
#define SWEEP_H

#include <iostream>
#include <cstdlib> 
#include <ctime> 
#include <queue>
#include <utility>
#include <fstream>
#include <string>
using namespace std;

struct sweep{
    //static constexpr means "this value is fixed forever, known at compile time, and is the same for every object of this class."
    static constexpr int ROW = 9;   
    static constexpr int COL = 9;  
    long now;
    long then;
    const string RESET = "\033[0m";
    const string RED = "\033[31m";
    const string GREEN = "\033[32m";
    const string BLUE = "\033[34m";
    const string YELLOW = "\033[33m";

    char grid[ROW][COL] = {};
    char reveal[ROW][COL] = {};
    bool isMine[ROW][COL] = {};
    bool vis[ROW][COL] = {false};

    void real_board(){
        for (int i=0;i<ROW;i++){
            for (int j=0;j<COL;j++){
                grid[i][j] = '_';
                reveal[i][j] = '_';
            }   
        }
    }

    void help(){
        cout << "Display all the option.";
    }

    void timer_start(){
        now = time(0);
    }

    void timer_ends(){
        then = time(0);
        
        double elapsed_time = difftime(then, now); 
        bestTime = elapsed_time;
        
        int mins = 0, hrs = 0;
        if (elapsed_time >= 60)
        {
            mins = elapsed_time / 60;
            elapsed_time -= 60;
        
        }
        //cout << "\nTime recorded: " << elapsed_time << " second.\n";
        cout << endl;
        cout << "\nTime played: " << mins << " min . " << elapsed_time << " second.\n";

    }

    void print(){
        int num = 0;
        cout << "    ";
        for (int i=0;i<9;i++){
            cout << i << " ";
        }
        cout << "\n\n";

        for (int i=0;i<ROW;i++){
            cout << num << "   ";
            for (int j=0;j<COL;j++){
                cout << grid[i][j] << " ";    // change grid print here
            }   
            cout << endl;
            num++;
        }

    }

    void mine(){
        int row, col;
        row = rand()%9;
        col = rand()%9;

        if (rand()%100 > 30){
            if (isMine[row][col] != true){
                isMine[row][col] = true;
            }else{
                isMine[row + rand()%9][col + rand()%9] = true;
            }
            
        }
        
    }

    void adjacentmine(){
        for (int i=0; i<ROW;i++){
            for (int j=0;j<COL;j++){

                int adjMine = 0;

                if(isMine[i][j]){
                    grid[i][j] = '*';
                }else{
                    for (int r=i-1;r<=i+1;r++){
                        for (int c=j-1;c<=j+1;c++){

                            if (r<0 || r>=ROW || c<0 || c>=COL){
                                continue;
                            }
                            if (r==i && c==j){
                                continue;
                            }
                            if (isMine[r][c]){
                                adjMine++;
                            }
                        }
                    }

                    grid[i][j] = '0' + adjMine;

                    //not efficient 

                    // if(i==0&&j==0){
                    //     for (int k=i;k<i+2;k++){
                    //         for (int y=j;y<j+2;y++){
                    //             if (isMine[k][y] == true){
                    //                 adjMine++;
                    //             }
                    //         }
                    //     }
                    // }else if(i==8&&j==8){
                    //     for (int k=i;k>i-2;k--){
                    //         for (int y=j; y>j-2;y--){
                    //             if (isMine[k][y] == true){
                    //                 adjMine++;
                    //             }
                    //         }
                    //     }
                    // }else if(i==0&&j==8){
                    //     for (int k=i;k<i+2;k++){
                    //         for (int y=j-1;y<j+1;y++){
                    //             if (isMine[k][y] == true){
                    //                 adjMine++;
                    //             }
                    //         }
                    //     }
                    // }else if(i==8&&j==0){
                    //     for (int k=i-1;k<i+1;k++){
                    //         for (int y=j;y<j+2;y++){
                    //             if (isMine[k][y] == true){
                    //                 adjMine++;
                    //             }
                    //         }
                    //     }
                    // }
                    // else if(j==8){
                    //     for (int k=i-1;k<i+2;k++){
                    //         for (int y=j-1;y<j+1;y++){
                    //             if (isMine[k][y] == true){
                    //                     adjMine++;
                    //             }
                    //         }
                    //     }
                    // }else if(j==0){
                    //     for (int k=i-1;k<i+2;k++){
                    //         for (int y=j-1;y<j+1;y++){
                    //             if (isMine[k][y] == true){
                    //                     adjMine++;
                    //             }
                    //         }
                    //     }
                    // }
                    // else{
                    //     for (int k=i-1;k<i+2;k++){
                    //         for (int y=j-1;y<j+2;y++){
                    //             if (isMine[k][y] == true){
                    //                     adjMine++;
                    //             }
                    //         }
                    //     }   
                    // }
                    
                    // cout << i << j << " ";
                }
            }
        }
    }   

    void reveal_mine(){
        for (int i=0;i<ROW;i++){
            for (int j=0;j<COL;j++){
                if (isMine[i][j]){
                    reveal[i][j]='*';
                }
            }   
        }
    }

    void reveal_grid(int row, int col){
        if (grid[row][col]!='0' && grid[row][col]!='*'){
            reveal[row][col]=grid[row][col];
            
        }else if ( grid[row][col]=='0'){
            // cout << "display all 0\n\n";
            BFS(row, col);

        }else{
            for (int i=0;i<ROW;i++){
                for (int j=0;j<COL;j++){
                    if (isMine[i][j]){
                        reveal[i][j]='*';
                    }
                }
            }   
        }
        cout << endl;
        int num = 0;
        cout << "    ";
        for (int i=0;i<9;i++){
            cout << i << " ";
        }
        cout << "\n\n";

        for (int i=0;i<ROW;i++){
            cout << num << "   ";
            for (int j=0;j<COL;j++){
                if (reveal[i][j] == '*'){
                    cout << RED << reveal[i][j] << RESET << " ";   
                }else if(reveal[i][j] == '1'){
                    cout << GREEN << reveal[i][j] << RESET << " ";   
                }else if(reveal[i][j] == '2'){
                    cout << YELLOW << reveal[i][j] << RESET << " ";   
                }else if(reveal[i][j] == '3'){
                    cout << BLUE << reveal[i][j] << RESET << " ";      
                }else {
                    cout << reveal[i][j] << " ";
                }
            }   
            cout << endl;
            num++;
        }
    }

    bool isValid(bool vis[][COL],int row, int col)
    {
        // If cell lies out of bounds
        if (row < 0 || col < 0 || row >= ROW || col >= COL)
            return false;

        // If cell is already visited
        if (vis[row][col])
            return false;

        // Otherwise
        return true;
    }
    
    void BFS(int row, int col){
        queue<pair<int, int>> q;

        q.push({row, col});
        vis[row][col] = true;

        // Iterate while the queue is not empty
        while (!q.empty()) {
            pair<int, int> cell = q.front();
            int adj_row = cell.first; 
            int adj_col = cell.second;
            // cout << grid[x][y] << " ";
            q.pop();  

            // Go to the adjacent cells    
            for (int r=adj_row-1;r<=adj_row+1;r++){
                for (int c=adj_col-1;c<=adj_col+1;c++){

                    if (isValid(vis, r, c)){
                        if (grid[r][c]=='0'){
                            q.push({r, c});
                            vis[r][c] = true;
                        }else if(grid[r][c] != '*'){
                            vis[r][c] = true;
                        }
                    }
                }
            } 

        }
        for (int i=0;i<ROW;i++){
            for (int j=0;j<COL;j++){
                // cout << vis[i][j] << " ";   
                if (vis[i][j]){
                    reveal[i][j]=grid[i][j];
                }
            }   
        }
    }

    void gameplay(){
        int r,c;
        timer_start();
        while (true){
            cout << "\nPlease enter row and col: ";
            cin >> r >> c;
            if (r >=ROW || c >=COL || r<0 || c<0){
                cout << "Enter 0 to 8.\n";
            }else if (reveal[r][c]!='_'){
                cout << "\nYou already reveal this cell.\n";
            }else{
                reveal_grid(r, c);
            }

            bool win = true;
            if (grid[r][c]=='*'){
                cout << "You lose!";
                timer_ends();
                get_stats(!win);
                break;
            }
            for (int i=0;i<ROW;i++){
                for (int j=0;j<COL ;j++){
                    if (grid[i][j]!='*'&&reveal[i][j]=='_'){
                        win =false;
                    }
                }
            }
            if (win){
                cout << "You win!";
                timer_ends();
                get_stats(win);
                break;
            }
        }
    }

    /*logic: 
       row-1,col-1      row-1, col        row-1, col+1
       
       row, col-1        row, col         row, col+1

       row+1, col-1      row+1, col       row+1, col+1
    */

    int gamesPlayed; 
    int gamesWon; 
    int bestTime;
    double winRate; 
    int gamesLose;

    void get_stats(bool win){
        int fil_time;
        double winRate_dummy;


        fstream file;
        file.open("data.txt");
        if (!file){
            cerr << "Error! file is not opening.";
        }
        file.clear();
        file.seekg(0, ios::beg);
        if (file >> gamesPlayed >> gamesWon >> fil_time >> winRate_dummy >> gamesLose){
            //loaded the pre-exited value 
        }else{
            gamesPlayed = 0; 
            gamesWon = 0; 
            bestTime = 0;
            winRate = 0; 
            gamesLose= 0;
        }

        gamesPlayed++;
        if (win){
            gamesWon++;
            winRate = ((double)gamesWon / gamesPlayed) * 100;
            if (fil_time != 0 && fil_time < bestTime){
                bestTime = fil_time;
            }
            send_stats(win);
        }else{
            gamesLose++;
            winRate = winRate_dummy;
            bestTime = fil_time;
            send_stats(win);
        }

        file.close();
    }

    void send_stats(bool result){

        ofstream file;
        file.open("data.txt");
        if (!file){
            cerr << "Error! file is not opening.";
        }

        file.clear();

        file << gamesPlayed << endl;
        file << gamesWon << endl;
        file << bestTime << endl;
        file << winRate << endl; 
        file << gamesLose;

        file.close();
        
    }

    void show_stats(){

        fstream file;
        file.open("data.txt");
        if (!file){
            cerr << "Error! file is not opening.";
        }
        file.clear();
        file.seekg(0, ios::beg);
        if (file >> gamesPlayed >> gamesWon >> bestTime >> winRate >> gamesLose){
            //loaded the pre-exited value 
        }else{
            gamesPlayed = 0; 
            gamesWon = 0; 
            bestTime = 0;
            winRate = 0; 
            gamesLose= 0;
        }

        int time_dummy = bestTime;
        int mins = 0;
        if (time_dummy >= 60)
        {
            mins = time_dummy / 60;
            time_dummy -= 60;
        }

        cout << "\n-----Statistics------\n";
        cout << "gamesPlayed: " << gamesPlayed << endl; 
        cout << "gamesWon: " << gamesWon << endl; 
        cout << "bestTime: " << mins << " min . " << time_dummy << " second.\n";
        cout << "winRate: " << winRate << "%" << endl;
        cout << "gamesLose: " << gamesLose << endl;  

        file.close();
    }

    void clear_stats(){
        fstream file;
        file.open("data.txt", ios::in | ios::out | ios::trunc);           // ios::trunc (truncate flag) is used to instantly wipes everything inside the file the moment it open. 
        if (!file){
            cerr << "Error! File is not opening.\n";
        }   

        for (int i=0; i<5;i++){
            file << 0;
            if (i<4){
                file << endl;
            }
        }
        cout << "\nstats is cleared.\n";
        file.close();
    }

};


#endif