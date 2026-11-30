#include <iostream>
#include <conio.h>
#include <windows.h>

using namespace std;
#define H 20
#define W 15
char board[H][W] = {};

int nextB;   // khoi tiep theo
void setColor(int c){ SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c); }
void gotoxy(int px, int py){
    COORD p = {(SHORT)px, (SHORT)py};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), p);
}
void hideCursor(){
    CONSOLE_CURSOR_INFO ci = {1, FALSE};
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &ci);
}
int colorOf(char c){
    switch (c){
        case 'I': return 11;   // cyan
        case 'O': return 14;   // vang
        case 'T': return 13;   // tim
        case 'S': return 10;   // xanh la
        case 'Z': return 12;   // do
        case 'J': return 9;    // xanh duong
        case 'L': return 6;    // cam
    }
    return 7;
}
void drawCell(char c){
    if (c == '#')      { setColor(0x70); cout << "  "; }              // tuong
    else if (c == ' ') { setColor(8);    cout << " ."; }              // o trong (luoi mo)
    else               { setColor(colorOf(c) << 4); cout << "  "; }   // khoi co mau
}

int x, y, b;
int speed = 500;
char blocks[][4][4] ={
        {{' ',' ',' ',' '},   // I
         {' ',' ',' ',' '},
         {'I','I','I','I'},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},   // J
         {'J',' ',' ',' '},
         {'J','J','J',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},   // L
         {' ',' ','L',' '},
         {'L','L','L',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},   // O
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},   // S
         {' ','S','S',' '},
         {'S','S',' ',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},   // T
         {' ','T',' ',' '},
         {'T','T','T',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},   // Z
         {'Z','Z',' ',' '},
         {' ','Z','Z',' '},
         {' ',' ',' ',' '}}
};
bool canMove(int dx, int dy){
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (blocks[b][i][j] != ' ') {
                int xt = x + j + dx;
                int yt = y + i + dy;
                if (xt < 1 || xt >= W-1 || yt >= H-1 ) return false;
                if (board[yt][xt] != ' ') return false;
            }
    return true;
}
void block2Board(){
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (blocks[b][i][j] != ' ')
                board[y+i][x+j] = blocks[b][i][j];
}
void boardDelBlock(){
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (blocks[b][i][j] != ' ')
                board[y+i][x+j] = ' ';
}
void initBoard(){
    for (int i = 0 ; i < H ; i++)
        for (int j = 0 ; j < W ; j++)
            if (i == 0 || i == H-1 || j ==0 || j == W-1) board[i][j] = '#';
            else board[i][j] = ' ';
}
void gameOver(){
    const char* msg[] = {
        "+----------------+",
        "|   GAME  OVER   |",
        "+----------------+",
        "|  Press any key |",
        "+----------------+"
    };
    setColor(0x4F);   // chu trang tren nen do
    for (int i = 0; i < 5; i++){
        gotoxy(6, H/2 - 2 + i);
        cout << msg[i];
    }
    setColor(7);
    gotoxy(0, H + 1);
    getch();
}
void removeLine(){
    for (int i = H-2; i >= 1; i--){
        bool full = true;
        for (int j = 1; j < W-1; j++){
            if (board[i][j] == ' '){
                full = false;
                break;
            }
        }

        if (full){
            for (int k = i; k > 1; k--)
                for (int j = 1; j < W-1; j++)
                    board[k][j] = board[k-1][j];

            for (int j = 1; j < W-1; j++)
                board[1][j] = ' ';

            speed -= 50;
            if (speed < 100) speed = 100;
            i++;
        }
    }
}
void drawNext(int i){
    setColor(7);
    if (i == 0) cout << "   NEXT";
    else if (i == 1 || i == 6) cout << "   +--------+";
    else if (i >= 2 && i <= 5){
        cout << "   |";
        for (int j = 0; j < 4; j++){
            char c = blocks[nextB][i-2][j];
            setColor(c == ' ' ? 7 : colorOf(c) << 4);
            cout << "  ";
        }
        setColor(7);
        cout << "|";
    }
}
void draw(){
    gotoxy(0, 0);   // ve de len cho cu thay cho system("cls") -> het nhap nhay

    for (int i = 0 ; i < H ; i++){
        for (int j = 0 ; j < W ; j++) drawCell(board[i][j]);
        drawNext(i);
        setColor(7);
        cout << endl;
    }
}

int main()
{
    hideCursor();
    srand(time(0));
    x = 5; y = 0; b = rand()%7; nextB = rand()%7;
    initBoard();
    while (1){
        boardDelBlock();
        if (kbhit()){
            char c = getch();
            if (c == 'a' && canMove(-1,0)) x--;
            if (c == 'd' && canMove( 1,0)) x++;
            if (c == 'x' && canMove( 0,1)) y++;
            if (c == 'q') break;
        }
        if (canMove(0,1)) y++;
        else{
            block2Board();
            removeLine();
            x = 5; y = 0; b = nextB; nextB = rand()%7;
        }
        block2Board();
        draw();
        Sleep(speed);
    }
    return 0;
}
