# c-practice
I'll solve quizs of C language made by Gemini to score 10/10 in semester test!!

## 2026
### 12/20 q2.c 

- 'price'が最安値で'stock'が１以上のもののうちで最安値を求めるとき、
- 初めから'stock'が１以上のものの中からprice最安値を選ぶ。
- その際、そもそも返す値'min_i'は、-1に設定しておく。そうすれば、例外の場合-1をそのまま返せる。
- list[i].nameのようなものに'scanf'するときは、&つけない。
- (list + i)->stockか、list[i].stockと表現する

### 12/23 a11-1.c

- atof関数は、const char *型（"123"へのポインタ）を受け取って、その数値(123)を出力する。
- だから　atof(argv[1])みたいにつかって大丈夫。

### 12/30 a11-3.c
### 12/31 a11-4.c
- fgetsは、\n来たら\0を入れる
- for じゃなくてwhile使えば、j++が操作としてできる。
- strlenを使おうと思ったら、\0を入れておけば、\0直前までを文字列として認識できる。
