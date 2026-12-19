#include <iostream>
#include <ctime>
#include <conio.h>
using namespace std;

const int SIZE = 10;
const int ZOMBIE_COUNT = 3;

void printMap(char map[SIZE][SIZE])
{
    cout << "\n--------------------\n";
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            cout << map[i][j] << ' ';
        }
        cout << endl;
    }
    cout << "--------------------\n";
}

int main()
{
    char map[SIZE][SIZE] =
    {
        {'.', '.', '.', '.', '.', '.', '.', '.', '.', 'E'},
        {'.', '#', '.', '.', '.', '#', '.', '.', '.', '.'},
        {'.', '.', '.', '#', '.', '.', '.', '#', '.', '.'},
        {'Z', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
        {'.', '.', '.', '.', '#', '.', '.', '.', '.', '.'},
        {'.', '.', '#', '.', '.', '.', '#', '.', '.', '.'},
        {'.', '.', '.', '.', '.', 'Z', '.', '.', '.', '.'},
        {'.', '.', '.', '.', '.', '#', '.', '.', '.', '.'},
        {'.', '.', '.', '.', '.', '.', '.', '.', 'Z', '.'},
        {'P', '.', '.', '.', '.', '.', '.', '.', '.', '.'}
    };

    int px = 9, py = 0;   // 玩家

    // 多隻殭屍位置
    int zx[ZOMBIE_COUNT] = {3, 6, 8};
    int zy[ZOMBIE_COUNT] = {0, 5, 8};

    char move;
    int flag = 1;

    while (true)
    {
        system("cls");
        printMap(map);

        cout << "輸入方向(w/a/s/d)：";
        
        if (kbhit())  
        {
            move = getch();
        }
        else
        {
            move = ' ';
        }

        int nx = px, ny = py;
        if (move == 'w') nx--;
        if (move == 's') nx++;
        if (move == 'a') ny--;
        if (move == 'd') ny++;


        if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE &&
                map[nx][ny] != '#')
        {
            map[px][py] = '.';
            px = nx;
            py = ny;
            map[px][py] = 'P';
        }

        if (px == 0 && py == 9)
        {
            printMap(map);
            cout << "成功逃出城市！你贏了！\n";
            break;
        }

        if(flag > 2)
        {

            for (int i = 0; i < ZOMBIE_COUNT; i++)
            {
                map[zx[i]][zy[i]] = '.';

 
                if (zx[i] < px) zx[i]++;
                else if (zx[i] > px) zx[i]--;
                else if (zy[i] < py) zy[i]++;
                else if (zy[i] > py) zy[i]--;


                if (zx[i] == px && zy[i] == py)
                {
                    map[zx[i]][zy[i]] = 'Z';
                    printMap(map);
                    cout << "你被殭屍抓住了！遊戲失敗！\n";
                    _sleep(1000);
                    return 0;
                }

                map[zx[i]][zy[i]] = 'Z';

            }
            flag = 0;
        }
        else
        {
            flag++;
        }
        _sleep(100);
    }
    _sleep(1000);
    return 0;
}
