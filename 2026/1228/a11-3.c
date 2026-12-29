/*コマンドライン引数で入力ファイル名と出力ファイル名を受け取り、入力ファイルの各行の先頭に行番号を付けて出力ファイルに書き込むプロ
グラムを作成しなさい。また、書き込みが終わったら、行数と最も長い行（行番号と文字数）を画面に表示しなさい。動作確認用の入力ファイ
ルpoem.txt は授業のホームページで配布するので、ダウンロードして用いること。ただし、以下の仕様を満たすこと。
• ファイルはfopen 関数で開き、fclose 関数で閉じること。
• 入力ファイルはfgets 関数で1行ずつ読み込み、出力ファイルへはfprintf 関数で書き込むこと。行番号は3桁の幅で右寄せし、:
と空白に続けて元の行を書き込む。
• 行の文字数はstrlen 関数で求め、行末の改行文字は数えないこと。最も長い行が複数ある場合は、最初の行を表示すること。
　以下の場合は、fprintf を用いて標準エラー出力（stderr）にメッセージを出力し、exit 関数で終了すること。
– 引数の数が2個でない場合：Usage: ./a.out in out
– ファイルを開けない場合：Error: cannot open ファイル名
• 各行は255文字未満であると仮定してよい。

$ cat poem.txt
Roses are red ,
Violets are blue ,
C is a language
that is fun to use .

$ ./a.out poem.txt numbered.txt
Lines : 4
Longest : line 4 (19 chars )

$ cat numbered.txt
1 : Roses are red ,
2 : Violets are blue ,
3 : C is a language
4 : that is fun to use .
*/
#include <stdio.h>

int main(int argc, char *argv[])
{
    FILE *in, *out;
    char str[256];
    int i = 0;
    int str_count = 0;
    int max_count = 0;
    int i_max = -1;
    int j = 0;

    if (argc != 3) {
        printf("Usage: ./a.out in out\n");
        return -1;
    }
    in = fopen(argv[1], "r");
    if (in == NULL) {
        printf("Error: cannot open %s\n", argv[1]);
        return -1;
    }
    out = fopen(argv[2], "w");
    if (out == NULL) {
        printf("Error: cannot open %s\n", argv[2]);
        return -1;
    }
    while (fgets(str, 256, in) != NULL) {
        fprintf(out, "%d : ", i + 1);
        while (str[j] != '\n' ) {
            fprintf(out, "%c", str[j]);
            str_count++;
            j++;
        }
        if (str_count > max_count) {
            max_count = str_count;
            i_max = i + 1;
        }
        fprintf(out, "\n");
        str_count = 0;
        i++;
    }

    printf("Lines : %d\n",i + 1); 
    printf("Longest : line %d (%d chars )\n", i_max, max_count);
    return 0;
}