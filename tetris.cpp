#include <algorithm>
#include <iostream>
#include <conio.h>
#include <windows.h>
#include <thread>
#include <chrono>
#include <string>

using namespace std;
#define H 20
#define W 15
char board[H][W] = {};
char currentBlock[4][4];

int x, y, b;
int dropDelay = 500;
const int minDropDelay = 100;
const int speedUpStep = 50;

// char blocks[][4][4] ={
//         {{' ','I',' ',' '},
//          {' ','I',' ',' '},
//          {' ','I',' ',' '},
//          {' ','I',' ',' '}},
//         {{' ','I',' ',' '},
//          {' ','I',' ',' '},
//          {' ','I',' ',' '},
//          {' ','I',' ',' '}},
//         {{' ',' ',' ',' '},
//          {' ','O','O',' '},
//          {' ','O','O',' '},
//          {' ',' ',' ',' '}},
//         {{' ',' ',' ',' '},
//          {' ','O','O',' '},
//          {' ','O','O',' '},
//          {' ',' ',' ',' '}},
//         {{' ',' ',' ',' '},
//          {' ','O','O',' '},
//          {' ','O','O',' '},
//          {' ',' ',' ',' '}},
//         {{' ',' ',' ',' '},
//          {' ','O','O',' '},
//          {' ','O','O',' '},
//          {' ',' ',' ',' '}},
//         {{' ',' ',' ',' '},
//          {' ','O','O',' '},
//          {' ','O','O',' '},
//          {' ',' ',' ',' '}},
//         {{' ',' ',' ',' '},
//          {' ','O','O',' '},
//          {' ','O','O',' '},
//          {' ',' ',' ',' '}},
//         {{' ',' ',' ',' '},
//          {' ','O','O',' '},
//          {' ','O','O',' '},
//          {' ',' ',' ',' '}},
//         {{' ',' ',' ',' '},
//          {'I','I','I','I'},
//          {' ',' ',' ',' '},
//          {' ',' ',' ',' '}},
//         {{' ',' ',' ',' '},
//          {' ','O','O',' '},
//          {' ','O','O',' '},
//          {' ',' ',' ',' '}},
//         {{' ',' ',' ',' '},
//          {' ','T',' ',' '},
//          {'T','T','T',' '},
//          {' ',' ',' ',' '}},
//         {{' ',' ',' ',' '},
//          {' ','S','S',' '},
//          {'S','S',' ',' '},
//          {' ',' ',' ',' '}},
//         {{' ',' ',' ',' '},
//          {'Z','Z',' ',' '},
//          {' ','Z','Z',' '},
//          {' ',' ',' ',' '}},
//         {{' ',' ',' ',' '},
//          {'J',' ',' ',' '},
//          {'J','J','J',' '},
//          {' ',' ',' ',' '}},
//         {{' ',' ',' ',' '},
//          {' ',' ','L',' '},
//          {'L','L','L',' '},
//          {' ',' ',' ',' '}}
// };
char blocks[7][4][4] = { // Chỉnh lại mảng blocks để chỉ có 7 khối cơ bản
       {{' ','I',' ',' '},
        {' ','I',' ',' '},
        {' ','I',' ',' '},
        {' ','I',' ',' '}},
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
void loadBlock() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            currentBlock[i][j] = blocks[b][i][j];
}
bool canMove(char block[4][4], int dx, int dy) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (block[i][j] != ' ') {
                int xt = x + j + dx;
                int yt = y + i + dy;

                if (xt < 1 || xt >= W - 1 || yt < 1 || yt >= H - 1) //Bổ sung thêm điều kiện yt < 1
                    return false;

                if (board[yt][xt] != ' ')
                    return false;
            }

    return true;
}
void block2Board() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (currentBlock[i][j] != ' ')
                board[y+i][x+j] = currentBlock[i][j];
}
int removeLine() {
    int linesRemoved = 0;

    int row = H - 2;

    while (row > 0) {
        bool isFull = true;

        for (int col = 1; col < W - 1; col++) {
            if (board[row][col] == ' ') {
                isFull = false;
                break;
            }
        }

        if (!isFull) {
            row--;
            continue;
        }

        for (int r = row; r > 1; r--) {
            for (int col = 1; col < W - 1; col++) {
                board[r][col] = board[r - 1][col];
            }
        }

        for (int col = 1; col < W - 1; col++) {
            board[1][col] = ' ';
        }

        linesRemoved++;
    }

    return linesRemoved;
}
void boardDelBlock() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (currentBlock[i][j] != ' ')
                board[y+i][x+j] = ' ';
}
void initBoard(){
    for (int i = 0 ; i < H ; i++)
        for (int j = 0 ; j < W ; j++)
            if (i == 0 || i == H-1 || j ==0 || j == W-1) board[i][j] = '#';
            else board[i][j] = ' ';
}
void draw(){
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD cursorPosition = {0, 0};
    SetConsoleCursorPosition(hConsole, cursorPosition);
    string screen; // Biến chuỗi để lưu nội dung màn hình
    for (int i = 0; i < H; i++){
        for (int j = 0; j < W; j++){
            //cout << board[i][j] << board[i][j];
            screen += board[i][j]; // Lưu ký tự vào biến chuỗi
            screen += board[i][j]; // Lưu ký tự vào biến chuỗi, cân đối chiều rộng của khối
        }
        if (i < H - 1)
            screen += '\n'; // Lưu ký tự xuống dòng vào biến chuỗi
    }
    cout << screen << flush; // In nội dung màn hình cùng lúc, giảm hiện tượng nhấp nháy
}
void rotateBlock() {
    char rotated[4][4];

    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            rotated[i][j] = currentBlock[3-j][i];

    if (canMove(rotated, 0, 0))
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                currentBlock[i][j] = rotated[i][j];
}
int main()
{
    srand(time(0));
    system("cls");
    x = 5; y = 1; b = rand()%7; // Chỉnh lại giá trị y = 1 để tránh va chạm với viền trên
    loadBlock();
    initBoard();
    auto lastDrop = chrono::steady_clock::now();// Khởi tạo thời điểm rơi cuối cùng
    bool needDraw = true; // Biến kiểm tra cần vẽ lại màn hình hay không
    while (1){
        boardDelBlock();
        while (kbhit()){ // thế while cho if để xử lý nhiều phím bấm liên tiếp
            char c = getch();
            if (c == 'a' && canMove(currentBlock, -1, 0)){x--; needDraw = true;}
            if (c == 'd' && canMove(currentBlock,  1, 0)) {x++; needDraw = true;}
            if (c == 'x' && canMove(currentBlock,  0, 1)) {y++; needDraw = true;}
            if (c == 'w') {rotateBlock(); needDraw = true;}
            if (c == 'q') break;
        }
         // Bổ sung kiểm tra thời gian trôi qua để điều chỉnh tốc độ rơi của khối
        auto now = chrono::steady_clock::now();
        auto elapsed = chrono::duration_cast<chrono::milliseconds>(now - lastDrop).count();
        if (elapsed >= dropDelay) {
            if (canMove(currentBlock, 0, 1)){y++; needDraw = true;}
            else{
                block2Board();
                int linesRemoved = removeLine();
                if (linesRemoved > 0)
                    dropDelay = max(minDropDelay, dropDelay - speedUpStep * linesRemoved);
                x = 5; y = 1; b = rand()%7; // Chỉnh lại giá trị y = 1 để tránh va chạm với viền trên
                loadBlock();
                if (!canMove(currentBlock, 0, 0)) {
                    cout << "\nGAME OVER!\n";
                    break;
                }
                needDraw = true;
            }
            lastDrop = chrono::steady_clock::now(); // Cập nhật thời điểm rơi cuối cùng
        }
        block2Board();
        if (needDraw) { // Thêm điều kiện vẽ lại khi có thay đổi
            draw();
            needDraw = false;
        }
        //this_thread::sleep_for(chrono::milliseconds(dropDelay));
        this_thread::sleep_for(chrono::milliseconds(16)); // Giảm thời gian sleep, tăng tốc độ phản hồi khi tương tác
    }
    return 0;
}
