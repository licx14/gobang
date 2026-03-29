#include <iostream>
#include <string>
#include "chessboard.h"
#include "player.h"

using namespace std;

int main() {
    //欢迎界面
    cout << "=========================================" << endl;
    cout << "           欢迎来到五子棋游戏            " << endl;
    cout << "=========================================" << endl;

    //玩家输入名字创建角色 (放在外层循环外，使得再来一局时能保留胜负战绩)
    string name1, name2;
    cout << "请输入【玩家1】(先手，棋子类型为1)的名字: ";
    cin >> name1;
    Player p1(1, name1);

    cout << "请输入【玩家2】(后手，棋子类型为2)的名字: ";
    cin >> name2;
    Player p2(2, name2);

    // 控制是否继续游戏的循环标志
    bool playAgain = true;

    while (playAgain) {
        //选棋盘大小
        int size;
        cout << "\n请输入本局棋盘大小 (例如 10 或 15): ";
        cin >> size;

        //游戏开始
        Chessboard board(size); 
        
        bool gameOver = false;
        Player* currentPlayer = &p1; // 默认玩家1先手

        while (!gameOver) {
            system("cls");
            //界面显示
            cout << "\n五子棋" << endl;
            cout << "\n-----------------------------------------" << endl;
            cout << "【对战面板】" << endl; // 上方标题
            
            // 玩家信息 (展示名字和胜负)
            cout << "玩家信息:" << endl;
            cout << p1.getname() << "(棋子:1) -> 胜: " << p1.getrecord()[0] << "  负: " << p1.getrecord()[1] << endl;
            cout << p2.getname() << "(棋子:2) -> 胜: " << p2.getrecord()[0] << "  负: " << p2.getrecord()[1] << endl;

            // 当下下棋方、棋类型
            cout << "\n>> 当前下棋方: " << currentPlayer->getname() 
                 << " (棋子类型: " << currentPlayer->getchesstype() << ")" << endl;

            // 棋盘情况 与 步数 (board.show() 方法内包含了步数打印)
            cout << "棋盘情况:" << endl;
            board.show();

            //玩家下棋
            int x, y;
            while (true) {
                cout << currentPlayer->getname() << "，请输入下棋坐标 (行 列，空格分隔，0 到 " << size - 1 << "): ";
                cin >> x >> y;
                currentPlayer->setchess(x, y);
                if (board.getchess(currentPlayer->getnewchess()) == 0 && x >= 0 && x < size && y >= 0 && y < size) {
                    break;
                } else {
                    cout << "坐标无效(越界或该位置已有棋子)，请重新输入！" << endl;
                }
            }
           

            //判定 (下棋并判断是否获胜)
            bool isWin = board.setchess(currentPlayer->getnewchess(), currentPlayer->getchesstype());

            if (isWin) {
                cout << "\n=========================================" << endl;
                cout << "棋盘情况:" << endl;
                board.show();
                board.overgame(currentPlayer->getchesstype());

                // 结算战绩
                if (currentPlayer->getchesstype() == p1.getchesstype()) {
                    p1.win();
                    p2.lose();
                } else {
                    p2.win();
                    p1.lose();
                }
                gameOver = true;
            } 
            // 判定平局 (如果步数等于棋盘总格子数)
            else if (board.getstep() == size * size) {
                cout << "\n=========================================" << endl;
                cout << "棋盘情况:" << endl;
                board.show();
                board.overgame(0); // 0 代表平局
                gameOver = true;
            }

            //继续循环 (如果没有结束，切换玩家回合)
            if (!gameOver) {
                if (currentPlayer->getchesstype() == p1.getchesstype()) {
                    currentPlayer = &p2;
                } else {
                    currentPlayer = &p1;
                }
            }
        }

        //游戏开始（每局结束可选择退出或再来一局）
        int choice;
        cout << "\n对局结束！请选择操作: [1] 再来一局  [2] 退出游戏 : ";
        cin >> choice;
        if (choice != 1) {
            playAgain = false;
        }
    }

    cout << "已退出，感谢您的游玩！" << endl;
    return 0;
}