#include <stdio.h>
#include <stdlib.h>

#define SIZE 15  // 盤面サイズ
#define EMPTY '.' //空の盤
#define PLAYER1 'X'
#define PLAYER2 'O'

// 盤面の初期化
void resetBoard(char board[SIZE][SIZE]){
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++){
            board[i][j] = EMPTY;
        }
    }
}

// 盤面を表示
void printBoard(char board[SIZE][SIZE]){
    printf("   ");
    for (int i = 0; i < SIZE; i++){
        printf("%2d", i);
    }
    printf("\n");
    printf("  _________________________________\n");
    for (int i = 0; i < SIZE; i++){
        printf("%2d│", i);
        for (int j = 0; j < SIZE; j++){
            printf(" %c",board[i][j]);
        }
        printf(" │");
        printf("\n");
    }
    printf("  │_______________________________│\n");
}

// 5連続があるかを判定する関数
int checkWin(char board[SIZE][SIZE], int row, int col, char player){
    int count, r, c;

    // 横方向
    count = 0;
    for (c = col - 4; c <= col + 4; c++){
        if (c >= 0 && c < SIZE && board[row][c] == player){
            if (++count >= 5) return 1;
        }else{
            count = 0;
        }
    }

    // 縦方向
    count = 0;
    for (r = row - 4; r <= row + 4; r++){
        if (r >= 0 && r < SIZE && board[r][col] == player){
            if (++count >= 5) return 1;
        }else{
            count = 0;
        }
    }

    // 斜め（右下がり）
    count = 0;
    for (r = row - 4, c = col - 4; r <= row + 4 && c <= col + 4; r++, c++){
        if (r >= 0 && r < SIZE && c >= 0 && c < SIZE && board[r][c] == player){
            if (++count >= 5) return 1;
        }else{
            count = 0;
        }
    }

    // 斜め（左下がり）
    count = 0;
    for (r = row - 4, c = col + 4; r <= row + 4 && c >= col - 4; r++, c--){
        if (r >= 0 && r < SIZE && c >= 0 && c < SIZE && board[r][c] == player){
            if (++count >= 5) return 1;
        }else{
            count = 0;
        }
    }

    return 0; // 勝利ではない
}

int main(int argc,char** argv){
    char board[SIZE][SIZE];
    int row, col;
    char currentPlayer = PLAYER1;

    resetBoard(board);
    while(1){
        printBoard(board);
        printf("プレイヤー%cの番です (行 列): ", currentPlayer);

        // 入力が正しいかの判断
        if (scanf("%d %d", &row, &col) != 2){
            printf("無効な入力です。終了します。\n");
            break;
        }
        if (row < 0 || row >= SIZE || col < 0 || col >= SIZE){
            printf("範囲外です。0〜%d の範囲で入力してください。\n", SIZE - 1);
            continue;
        }
        if (board[row][col] != EMPTY){
            printf("そのマスはすでに埋まっています。\n");
            continue;
        }

        // 碁石を座標に置く
        board[row][col] = currentPlayer;

        // 勝利判定
        if (checkWin(board, row, col, currentPlayer)){
            printBoard(board);
            printf("プレイヤー%cの勝ち\n", currentPlayer);
            break;
        }

        // プレイヤー交代
        if (currentPlayer == PLAYER1){
            currentPlayer = PLAYER2;
        }else{
            currentPlayer = PLAYER1;
        }
    }

    return 0;
}
