/*ファイル（scores.txt）から学生の名前と点数を読み込み、点数の高い順（降順）
に並べ替え、さらに点数の標準偏差を計算して、結果を画面と別ファイル（result.txt）
の両方に出力するプログラムを作成しなさい。
・使用する主な標準ライブラリ（4つ以上）
<stdio.h>：fopen, fclose, fscanf, fprintf
<stdlib.h>：qsort（並べ替えに使用）
<math.h>：sqrt, pow（標準偏差の計算に使用。コンパイル時に -lm が必要）
<string.h>：strcmp（同点時に名前のアルファベット順で並べ替える場合に使用）
・仕様
・学生を表す構造体 Student（char name[32]; int score;）
を typedef で定義すること。
・scores.txt から最大50人分のデータ（名前 点数 の形式）を
fscanf で読み込むこと。
・qsort 関数を使って、点数の降順（同じ点数なら strcmp を使って
名前の昇順）に並べ替えること。そのための比較関数
 int cmp_student(const void *a, const void *b) を記述すること。
・平均と標準偏差を計算する関数 double calc_stddev(const Student list[], int n, double avg) 
を記述すること（pow と sqrt を使用）。
・標準偏差 
σ = √{1/n(∑_{i=0}~{n-1} (score_i - avg)^2 )}
・並べ替えた順位表、平均点、標準偏差を result.txt に fprintf で出力すること。*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#define LEN 51

typedef struct {
    char name[32];
    int score;
} Student;

int cmp_student(const void *a, const void *b);
double calc_stddev(const Student list[], int n, double avg);

int main()
{
    Student tarou[LEN];
    FILE *in, *out;
    int i = 0, j = 0;
    int sum = 0;
    double avg = 0.0, stddev = 0.0;

    in = fopen("scores.txt", "r");//ファイル名は"で囲むこと。
    if (in == NULL) {
        printf("Error: cannot open scores.txt\n");
        exit(1);
    }
    out = fopen("result.txt", "w");//ファイル名は"で囲むこと。
    if (out == NULL) {
        printf("Error: cannot open result.txt\n");
        fclose(in);
        exit(1);
    }
    while (i < LEN && fscanf(in, "%31s %d", tarou[i].name, &tarou[i].score) == 2) {//'\0'が'\n'へ
        sum += tarou[i].score;
        i++;
    }
    qsort(tarou, i, sizeof(Student), cmp_student);
    //cmp_studentの返り値が負！→いまa(90)とb(70)はそのままでいい！

    /*
    なんやこのライブラリはあああああ！！！
    for (j = 0; j < i; j++) {
        for (k = j + 1; k < i; k++) {
            cmp = cmp_student(&tarou[j], &tarou[k]);
            if ((cmp > 0) || ((cmp == 0) &&
                (strcmp(tarou[j].name, tarou[k].name) > 0))) {
                ↑昇順だったら入れ替える、ていう意味ね。
                tmp = tarou[j];
                tarou[j] = tarou[k];
                tarou[k] = tmp;
            } else if (cmp < 0) {
                continue;
            }
        }
    }
    */
    avg = (double)sum / i;//関数がね私だから、ここでavg出さんと意見らしい。
    stddev = calc_stddev(tarou, i, avg);
    for (j = 0; j < i; j++) {
        fprintf(out, "%d. %s : %d\n", j + 1, tarou[j].name, tarou[j].score);
    }
    fprintf(out, "Average : %.2f\n", avg);
    fprintf(out, "StdDev : %.2f\n", stddev);

    fclose(in);
    fclose(out);
    printf("Saved to result.txt\n");
    return 0;
}

int cmp_student(const void *a, const void *b)
{
    /*
    int dif;
    dif = ((Student *)a)->score - ((Student *)b)->score;
    if (dif < 0) {
        return 1;
    } else if (dif == 0) {
        return 0;
    } else if (dif > 0) {
        return -1;
    }*/

    //これはマジで驚き。voidを引数にとったときは、それをキャストする。
    const Student *p1 = (const Student *)a;
    const Student *p2 = (const Student *)b;

    if (p1->score != p2->score) {
        return p2->score - p1->score; // 点数の降順
    }
    return strcmp(p1->name, p2->name); // 同点なら名前の昇順
}

double calc_stddev(const Student list[], int n, double avg)
{
    double sigma = 0.0;
    int i;
    for (i = 0; i < n; i++) {
        sigma += pow(list[i].score - avg, 2);//pow使うときは指数も書くのか。
    }
    return sqrt(sigma / n);
}