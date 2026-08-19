/*
  ADD timer 
  ADD color 
  ADD statistic (int gamesPlayed; int gamesWon; int bestTime; double winRate;)
  ADD save/load
  ADD flag (maybe) to Flags act as visual markers to prevent you from accidentally clicking a dangerous tile. 
  ADD diffferent difficulty levels
*/

#include <iostream>
#include <cstdlib> 
#include <ctime> 
#include <queue>
#include <utility>
using namespace std;

struct sweep{
    static constexpr int ROW = 9;   //static constexpr means "this value is fixed forever, known at compile time, 
    static constexpr int COL = 9;   //                         and is the same for every object of this class."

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
                cout << reveal[i][j] << " ";    // change grid print here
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
        do{
            cout << "Please enter row and col: ";
            cin >> r >> c;
            if (r >=ROW || c >=COL || r<0 || c<0){
                cout << "Enter 0 to 8.\n";
            }else{
                reveal_grid(r, c);
            }
        }while (grid[r][c] != '*');

        if (grid[r][c]=='*'){
            cout << "You lose";
        }
        
    }

    /*logic: 
       row-1,col-1      row-1, col        row-1, col+1
       
       row, col-1        row, col         row, col+1

       row+1, col-1      row+1, col       row+1, col+1
    */


};

int main(){
    srand(time(0));
    cout << "\n-----WELCOME TO MINESWEEPER-----\n";
    cout << "PRESS ENTER TO PLAY: ";
    cin.get();
    sweep f1;
    f1.real_board();
    for (int i=0;i<11;i++){
        f1.mine();
    }
    f1.adjacentmine();
    cout << endl;
    f1.print();
    cout << endl;
    f1.gameplay();





    return 0;
}