/*
コマンドライン引数で温度と単位（C またはF）を受け取り、摂氏（C）
なら華氏（F）に、華氏なら摂氏に変換して表示するプログラムを作成
しなさい。ただし、以下の仕様を満たすこと。
• 摂氏c と華氏f の関係はf = c × 9/5 + 32 である。
• stdlib.h をインクルードし、温度の文字列はatof 関数で実数に変
換すること。
• 温度は小数点以下1桁まで表示すること。
• 以下の場合は、fprintf を用いて標準エラー出力（stderr）にメッ
セージを出力し、exit 関数で終了すること。
– 引数の数が2個でない場合：Usage: ./a.out temp unit
– 単位がC でもF でもない場合：Error: bad unit 単位*/
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    double changed;
    double temp;
    if (argc != 3) {
        fprintf(stderr, "Usage: ./a.out temp unit\n");
        exit(1);
    }
    if ((argv[2][0] != 'C') && (argv[2][0] != 'F')) {
        fprintf(stderr, "Error: bad unit %c\n", argv[2][0]);
        exit(1);
    }
    temp = atof(argv[1]);
    if (argv[2][0] == 'C') {
        changed = temp * 1.8 + 32;
        printf("%.1f %c = %.1f %c\n", temp, 'C', changed, 'F');
    } else if (argv[2][0] == 'F') {
        changed = (temp - 32) / 1.8;
        printf("%.1f %c = %.1f %c\n", temp, 'F', changed, 'C');
    }
    return 0;
}
