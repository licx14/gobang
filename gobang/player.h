#include <iostream>
#include <string>
using namespace std;

class Player {
public:
    Player(int chesstype, string name = "未命名") {
        this->chesstype = chesstype;
        this->name = name; // 默认名
        this->record[0] = 0; // 胜
        this->record[1] = 0; // 负
        this->newchess[0] = 0; // x
        this->newchess[1] = 0; // y
    }
    ~Player() {}
    void setchess(int newchess_x, int newchess_y) {
        this->newchess[0] = newchess_x;
        this->newchess[1] = newchess_y;
    }
    void setname(string newname) {
        this->name = newname;
    }
    void win() {
        this->record[0]++;
    }
    void lose() {
        this->record[1]++;
    }
    int getchesstype() {
        return this->chesstype;
    }
    int* getnewchess() {
        return this->newchess;
    }
    string getname() {
        return this->name;
    }
    int* getrecord() {
        return this->record;
    }
private:
    string name;
    int chesstype;
    int newchess[2];
    int record[2];
};