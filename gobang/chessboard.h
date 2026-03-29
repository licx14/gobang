#include <iostream>
using namespace std;

class Chessboard {
public:
     Chessboard(int size){
        this->size = size;
        this->step = 0;
        this->winner = 0;
        board = new int*[size];
        for (int i = 0; i < size; i++) {
            board[i] = new int[size];
            for (int j = 0; j < size; j++) {
                board[i][j] = 0;
            }
        }
     }
     ~Chessboard(){
         for (int i = 0; i < size; i++) {
             delete[] board[i];
         }
         delete[] board;
     }
     void show(){
        cout << "   "; 
        for (int j = 0; j < size; j++) {

            if (j < 10) {
                cout << j << "  "; 
            } else {
                cout << j << " ";
            }
        }
        cout << endl;
        for (int i = 0; i < size; i++) {

            if (i < 10) {
                cout << " " << i << " ";
            } else {
                cout << i << " ";
            }

            for (int j = 0; j < size; j++) {

                cout << board[i][j] << "  "; 
            }
            cout << endl;
        }

        cout << "step:" << step << endl;
    }
    bool setchess(int*xy, int chesstype){
        int judge = 1;
        int xm[] = {1, 0, 1, 1};
        int ym[] = {0, 1, 1, -1};
        int i;
        int j;
        board[xy[0]][xy[1]] = chesstype;
        step++;
        // 判断是否有五子连珠
        for (int i = 0; i < 4; i++) {
            judge = 1;
            for (int j = 1; j < 5; j++) {
                if (xy[0] + xm[i] * j < 0 || xy[0] + xm[i] * j >= size || xy[1] + ym[i] * j < 0 || xy[1] + ym[i] * j >= size || board[xy[0] + xm[i] * j][xy[1] + ym[i] * j] != chesstype) {
                    break;
                }
                judge++;
            }
            for (int j = 1; j < 5; j++) {
                if (xy[0] + xm[i] * j < 0 || xy[0] + xm[i] * j >= size || xy[1] + ym[i] * j < 0 || xy[1] + ym[i] * j >= size || board[xy[0] + xm[i] * j][xy[1] - ym[i] * j] != chesstype) {
                    break;
                }
                judge++;
            }
            if (judge >= 5) {
                winner = chesstype;
                return true;
            }
        }
        return false;
    }
    int getstep(){
        return step;
    }
    int getwinner(){
        return winner;
    }
    int getchess(int*xy){
        return board[xy[0]][xy[1]];
    }
    void overgame(int result){
        cout << "Game Over!" << endl;
        if (result == 0) {
            cout <<"It's a tie!" << endl;
        } else {
            cout << "Winner: " << winner << endl;
        }
    }
        


    
private:
    int size;
    int** board;
    int step;
    int winner;
};