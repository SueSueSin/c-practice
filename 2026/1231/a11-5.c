/*
標準ライブラリ5問目：
テキストファイルの単語・数値集計と大文字変換レポート出力
入力ファイル名と出力ファイル名をコマンドライン引数で受け取り、
入力ファイル内の各行を解析して、「英字のみの単語を大文字化した結果」
と「数値の合計・平均（小数点第2位まで）」を出力ファイルに
書き出すプログラムを作成しなさい。
~仕様~
コマンドライン引数の個数が 3 個（./a.out input.txt output.txt）でない場合は、
Usage: ./a.out input_file output_file と表示して終了すること。
fopen で入力ファイル（"r"）と出力ファイル（"w"）を開き、
失敗した場合はエラーメッセージを表示して終了すること。
入力ファイルは1行につき「文字列 数値」（例: apple 120）の形式で
書かれていると仮定してよい（最大100行）。

以下の処理を行う関数を記述し、プロトタイプ宣言を用いること。
void to_upper_str(char *s)：toupper と isalpha を使って
文字列内の英字をすべて大文字に変換する。
入力ファイルの全データを読み込み、出力ファイルに以下のフォーマットで
結果を書き出すこと（fprintf を使用）。
各行の「大文字化した単語」と「元の数値」
最後に「合計（Total）」と「平均（Average）」*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

void to_upper_str(char *s);

int main(int argc, char *argv[])
{
    FILE *in, *out;
    char str[256];
    double cost[101];
    int i, j = 0;
    double total = 0.0;
    double average;

    if (argc != 3) {
        printf("Usage: ./a.out input_file output_file\n");
        exit(1);
    }
    in = fopen(argv[1], "r");
    if (in == NULL) {
        printf("Error: %s\n", argv[1]);
        exit(1);
    }
    out = fopen(argv[2], "w");
    if (out == NULL) {
        printf("Error: %s\n", argv[2]);//これは文字列のための％ｓにする
        fclose(in);//outが開けないならinを閉じる必要がある
        exit(1);
    }
    for (i = 0; fgets(str, 256, in) != NULL; i++) {
        //改行くれば'\0'入れる。1行読み込むのを繰り返す。
        //つまりapple 125.50だと、'a''p''p''l''e'' ''125.50'

        while (str[j] != ' ') {
            j++;
        }
        //なるほど、for じゃなくwhile使えばi++を操作として使えるのか。

        str[j] = '\0';
        //' '（空白）を'\0'に置き換えてのちにstrlen(str)で文字列の長さを求められる。
        
        to_upper_str(str);
        //strって配列の先頭要素ポインタだけど、いけるのか！

        cost[i] = atof(&str[j + 1]); //atofはポインタ入れる
        total += cost[i];
        fprintf(out, "%s : %.2f\n", str, cost[i]);
    }
    if (i > 0) {
        average = total / i;
    } else {
        average = 0.0;
    }

    fprintf(out, "Total : %.2f\n", total);
    fprintf(out, "Average : %.2f\n", average);
    fclose(in);
    fclose(out);
    return 0;
}

void to_upper_str(char *s)
{
    int i;
    size_t len = strlen(s);

    for (i = 0; i < len; i++) {
        if (isalpha(s[i])) {
            s[i] = toupper(s[i]);
        }
    }
}