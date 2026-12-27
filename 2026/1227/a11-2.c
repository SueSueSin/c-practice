/*2次方程式ax2 + bx + c = 0 の係数a, b, c（実数）を入力し、その解を表示
するプログラムを作成しなさい。ただし、以下の仕様を満たすこと。
1
• math.h をインクルードし、平方根はsqrt 関数、絶対値はfabs 関数
で求めること。コンパイル時には-lm オプションを付けること。
• 判別式D = b^2 − 4ac の値で場合分けし、以下の形式で表示するこ
と。解は小数点以下3桁まで表示する。
– D > 0 のとき：2つの実数解をx1 = ...（大きい方）、x2 =
... の2行で表示する。
– D = 0 のとき：重解をx = ... の1行で表示する。
– D < 0 のとき：虚数解を実部p と虚部q（q > 0）を用いてx =
p +/- qi の形式で表示する。
• a > 0 と仮定してよい*/

#include <stdio.h>
#include <math.h>

int main()
{
    double a, b, c;
    double D, x1, x2, p, q;
    printf("a b c: ");
    scanf("%lf %lf %lf", &a, &b, &c);
    D = b * b - 4 * a * c;
    if (D >  0) {
        x1 = (-b + sqrt(D)) / (2 * a);
        x2 = (-b - sqrt(D)) / (2 * a);
        printf("x1 = %.3f\n", x1);
        printf("x2 = %.3f\n", x2);
    } else if (D == 0) {
        x1 = - b / (2 * a);
        printf("x = %.3f\n", x1);
    } else {
        p = - b / (2 * a);
        q = sqrt(-D) / (2 * a);
        printf("x = %.3f +/- %.3f i\n", p, q);
    }
    return 0;
}