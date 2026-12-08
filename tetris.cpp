#include <iostream>
#include <windows.h>
#include <conio.h>
#include <cstdlib>
#include <ctime>
using namespace std;

const int WIDTH = 10;
const int HEIGHT = 20;

int board[HEIGHT][WIDTH] = {0};
int screen[HEIGHT][WIDTH] = {0};

struct Tetromino {
    int shape[4][4];
    int x;
    int y;
};

Tetromino currentBlock;

bool checkCollision(int nextX, int nextY);

int tempblock[7][4][4] = {
    {{0,0,0,0},{0,0,0,0},{1,1,1,1},{0,0,0,0}},
    {{0,0,0,0},{0,1,1,0},{0,1,1,0},{0,0,0,0}},
    {{0,0,0,0},{0,1,0,0},{1,1,1,0},{0,0,0,0}},
    {{0,0,0,0},{0,1,1,0},{1,1,0,0},{0,0,0,0}},
    {{0,0,0,0},{1,1,0,0},{0,1,1,0},{0,0,0,0}},
    {{0,0,0,0},{1,0,0,0},{1,1,1,0},{0,0,0,0}},
    {{0,0,0,0},{0,0,1,0},{1,1,1,0},{0,0,0,0}}
};

void hideCursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 100;
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &cursorInfo);
}
void move(){
    if(_kbhit()){
        int key=_getch();
        if(key==224||key==0){
         key=_getch();
         switch(key){
            case 75:
                if(!checkCollision(currentBlock.x-1,currentBlock.y)){
                    currentBlock.x--;
                }
                break;
            case 77:
                if(!checkCollision(currentBlock.x+1,currentBlock.y)){
                    currentBlock.x++;
                }
                break;  



         }

    }
}
}
void initGame(){
    int type = rand() % 7;
    currentBlock.x = WIDTH / 2 - 2;
    currentBlock.y = 0;

    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            currentBlock.shape[r][c] = tempblock[type][r][c];
        }
    }
}

// 碰撞检测（落地判断）
bool checkCollision(int nextX, int nextY){
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (currentBlock.shape[r][c] == 1) {
                int x = nextX + c;
                int y = nextY + r;
                if (x < 0 || x >= WIDTH || y >= HEIGHT) return true; // 撞墙或触底
                if (y >= 0 && board[y][x] == 1) return true;        // 撞到其他方块
            }
        }
    }
    return false;
}

void fixedBlock(){
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (currentBlock.shape[r][c] == 1) {
                int x = currentBlock.x + c;
                int y = currentBlock.y + r;
                if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT)
                    board[y][x] = 1;
            }
        }
    }
}

void draw(){
    for(int y=0;y<HEIGHT;++y){
        for(int x=0;x<WIDTH;++x){
            screen[y][x]=0;
        }
    }
    // 1. 双缓冲准备数据
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            screen[y][x] = board[y][x];
        }
    }

    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (currentBlock.shape[r][c] == 1) {
                int rx = currentBlock.x + c;
                int ry = currentBlock.y + r;
                if (rx >= 0 && rx < WIDTH && ry >= 0 && ry < HEIGHT)
                    screen[ry][rx] = 1;
            }
        }
    }

    // 2. 把光标移回左上角
    COORD position = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), position);

    // 3. 打印画面
    cout << "----------------------" << endl;
    for (int y = 0; y < HEIGHT; ++y) {
        cout << "|";
        for(int x = 0; x < WIDTH; ++x){
            cout << (screen[y][x] ? "[]" : "  ");
        }  
        cout << "|" << endl; // 注意这里，endl 必须在行末
    }
    cout << "----------------------" << endl;
}

int main(){
     initGame();
    // 🚨 注意：srand 和 hideCursor 必须在 while 循环外面！
    srand(static_cast<unsigned int>(time(0)));
    hideCursor();
    int dropInterval = 50; // 下落速度：500毫秒
    int dropTimer = 0;      // 计时器

    while (true) {
        
        draw(); // 1. 每一帧先画出来
        move();
        // 2. 计时与自动下落
        Sleep(11);
        dropTimer += 10;
        if (dropTimer >= dropInterval) {
            dropTimer = 0;
            if (!checkCollision(currentBlock.x, currentBlock.y + 1)) {
                currentBlock.y++; // 没撞到东西，下落一格
            } else {
                fixedBlock(); // 撞到了，固定住
                initGame();   // 生成新方块
            }
        }
    }

    return 0;
}