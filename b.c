/*for ( 初期化処理 ; 条件式 ; 増分処理 ){
    処理
}        */
    #include <stdio.h>
int main(int argc, char** argv){
    int i, j;
    for(i = 1;i <= 5; i++){
        for(j=1;j<=3;j++){
            printf("%d+%d=%d ",i,j,i+j);
        }
        printf("\n");
    }
    return 0;
}