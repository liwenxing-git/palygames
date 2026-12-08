#include<iostream>
#include<windows.h>
#include <conio.h>   // _kbhit 和 _getch 需要
#include <cstdlib>// rand 需要
#include <ctime> // time 需要
using namespace std; 
int const WIDTH=10;
int const HEIGHT =20;     



int board[HEIGHT][WIDTH]={0};
int screen[HEIGHT][WIDTH]={0};

struct block{
	int x;int y;
	int shape[4][4];
}Block;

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

void initgame(){
int type=rand()%7;	
 Block.x=3;
 Block.y=0;
for(int i=0;i<4;++i){
	for(int j=0;j<4;++j){
	Block.shape[i][j]=tempblock[type][i][j];	
}
}
}

void fixedBlock(){
	if(Block.x>=0&&Block.x<WIDTH&&Block.y>=0&&Block.y<HEIGHT){
		for(int r=0;r<4;++r){
			for(int c=0;c<4;++c){
				if(Block.shape[r][c]==1)
					board[r+Block.y][c+Block.x]=1;
			}
		}		
	}
}

void draw(){
	for(int i=0;i<20;++i){
		for(int j=0;j<10;++j){
			screen[i][j]=0;
		}
	}
	for(int i=0;i<20;++i){
		for(int j=0;j<10;++j){
			if(board[i][j]==1){
				screen[i][j]=1;
			}
		}
	}
	for(int r=0;r<4;++r){
		for(int c=0;c<4;++c){
			if(Block.shape[r][c]==1){
				int realx=Block.x+c;
				int realy=Block.y+r;
				if(realx>=0 && realx<WIDTH && realy>=0 && realy<HEIGHT){
					screen[realy][realx]=1;
				}
			}
		}
	}
	COORD position = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), position);
	cout<<" ____________________"<<endl;
	for(int i=0;i<HEIGHT;++i){
		cout<<"|";
		for(int j=0;j<WIDTH;++j){
			cout<<(screen[i][j]?"[]":"  ");
		}
		cout<<"|"<<endl;
	}
	cout<<"|--------------------|"<<endl;
}
			
bool checkCollision(int X, int Y);

void move(){
	if(_kbhit()){
		char key=_getch();
		if(key=='a'||key=='A'){
			if(!checkCollision(Block.x-1,Block.y))
			Block.x--;
		}
		else if(key=='d'||key=='D'){
			if(!checkCollision(Block.x+1,Block.y))
			Block.x++;
		}
		else if(key=='s'||key=='S'){
			if(!checkCollision(Block.x,Block.y+1))
			Block.y++;
		}
		else if(key=='W'||key=='w'){
			if(!checkCollision(Block.x,Block.y)){
			for(int i=0;i<4;++i){
				for(int j=0;j<4;++j){
					int type=rand()%7;
					Block.shape[i][j]=tempblock[type][i][j];	
				}
			}	
			}
			
		}
	}
}

bool checkCollision(int X,int Y){
	for(int r=0;r<4;++r){
		for(int c=0;c<4;++c){
			if(Block.shape[r][c]==1){
			int realx=X+c;
			int realy=Y+r;	
			
			if(realx<0||realx>=WIDTH||realy>=HEIGHT||realy<0||board[realy][realx]==1){
				return true;
				}
			}
		}
	}
	return false;
}

int main(){
	initgame();
	Sleep(5);
	srand(time(0));
	hideCursor();
	int dropInterval=50;
	int droptimer=0;
	while(1){
		draw();
		Sleep(5);
		droptimer+=10;
	move();
	if(droptimer>=dropInterval){
	droptimer=0;
	if(!checkCollision(Block.x,Block.y+1)){
		Block.y++;
	}
	else{
		fixedBlock();
		initgame();
	}
}
	
}
	return 0;
}
