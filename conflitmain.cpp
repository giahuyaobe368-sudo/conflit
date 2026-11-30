#include <iostream>
#include <conio.h>
#include <iomanip>

using namespace std;
#define H 20
#define W 15
char board[H][W] = {};

int x, y, b;
int speed = 500;
int score = 0, lines = 0;   // hien thi o khung ben phai (Minh se tinh)
char blocks[][4][4] ={
        {{' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '}},
        {{' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {'I','I','I','I'},
         {' ',' ',' ',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','T',' ',' '},
         {'T','T','T',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','S','S',' '},
         {'S','S',' ',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {'Z','Z',' ',' '},
         {' ','Z','Z',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {'J',' ',' ',' '},
         {'J','J','J',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ',' ','L',' '},
         {'L','L','L',' '},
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
    system("cls");
    cout << "GAME OVER" << endl;
    // TODO (Minh): xu ly logic khi thua
    // TODO (Ngoc): thiet ke giao dien GAME OVER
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
void drawPanel(int i){
    switch (i){
        case 8:  cout << "   +---------------+"; break;
        case 9:  cout << "   | SCORE: " << left << setw(7) << score << "|"; break;
        case 10: cout << "   | LINES: " << left << setw(7) << lines << "|"; break;
        case 11: cout << "   +---------------+"; break;
        case 13: cout << "          +---+"; break;
        case 14: cout << "          | ^ |  XOAY"; break;
        case 15: cout << "      +---+---+---+"; break;
        case 16: cout << "      | < | v | > |"; break;
        case 17: cout << "      +---+---+---+  MUI TEN"; break;
        case 18: cout << "   [P] Pause   [Q] Quit"; break;
    }
}
void pauseGame(){
    cout << "  ** PAUSED - nhan P de tiep tuc **";
    while (true){
        int c = getch();
        if (c == 'p' || c == 'P') break;
    }
    cout << "\r                                      ";
}
void draw(){
    system("cls");

    for (int i = 0 ; i < H ; i++){
        for (int j = 0 ; j < W ; j++) cout<<board[i][j];
        drawPanel(i);
        cout << endl;
    }
}

int main()
{
    system("title TETRIS");
    system("mode con cols=56 lines=24");
    srand(time(0));
    x = 5; y = 0; b = rand()%7;
    initBoard();
    while (1){
        boardDelBlock();
        if (kbhit()){
            int c = getch();
            if (c == 224 || c == 0){          // phim mui ten
                c = getch();
                if (c == 75 && canMove(-1,0)) x--;   // trai
                if (c == 77 && canMove( 1,0)) x++;   // phai
                if (c == 80 && canMove( 0,1)) y++;   // xuong nhanh
                // c == 72 (len) : xoay khoi -> cho ham xoay cua Huy
            }
            if (c == 'p' || c == 'P') pauseGame();
            if (c == 'q' || c == 'Q') break;
        }
        if (canMove(0,1)) y++;
        else{
            block2Board();
            removeLine();
            x = 5; y = 0; b = rand()%7;
        }
        block2Board();
        draw();
        _sleep(speed);
    }
    return 0;
}
