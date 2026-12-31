/*最初にデータの個数n を入力し、続けてn 個の整数を入力して、その平
均値と、平均値より大きい値およびその個数を表示するプログラムを作
成しなさい。ただし、以下の仕様を満たすこと。
3
• stdlib.h をインクルードし、n 個の整数を格納する領域はmalloc
関数で確保すること（大きさを固定した配列は用いないこと）。確
保する大きさはsizeof(int) * n とする。
• プログラムの終了前に、確保した領域をfree 関数で解放するこ
と。
平均値は小数点以下2桁まで表示すること。
• 以下の場合は、fprintf を用いて標準エラー出力（stderr）にメッ
セージを出力し、exit 関数で終了すること。
– n が0以下の場合：Error: bad n 入力された値
– 領域を確保できなかった場合：Error: no memory
*/

#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, i;
    int *p;
    int sum = 0;
    double ave;
    int count = 0;
    printf("n: ");
    scanf("%d", &n);
    if (n <= 0) {
        fprintf(stderr, "Error: bad n %d\n", n);
        exit(1);
    }
    p = malloc(sizeof(int) * n);
    if (p == NULL) {
        fprintf(stderr, "Error: no memory\n");
        exit(1);
    }
    for (i = 0; i < n; i++) {
        printf("Value %d: ", i + 1);
        scanf("%d", &p[i]);
        sum += p[i];
    }
    ave = (double)sum / n;
    printf("Average: %.2f\n", ave);
    printf("Above average: ");
    for (i = 0; i < n; i++) {
        if (p[i] > ave) {
            printf("%d ", p[i]);
            count++;
        }
    }
    printf("\nCount: %d\n", count);
    free(p);
    return 0;
}