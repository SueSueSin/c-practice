/*
水泳大会の5人の選手の名前と記録（分と秒）を入力し、タイムの速い順（昇順）に並べ替えて、順位・名前・タイム・1位とのタイム差を表示するプログラムを作成しなさい。ただし、以下の仕様を満たすこと。

選手を表す構造体 struct Swimmer は、名前（文字列 char name[20]）、分（int min）、秒（int sec）をメンバとして持つこと。名前は空白を含まない19文字以下の英字であると仮定してよい。

5人の選手は struct Swimmer 型の配列に格納すること。

関数 int time_diff(struct Swimmer a, struct Swimmer b) を作成すること。この関数は、選手 a のタイムから選手 b のタイムを引いた差（秒）を返す。

並べ替えの際の比較には関数 time_diff を用い、選手の入れ替えには構造体の代入を用いること（メンバを1つずつ代入しないこと）。

タイムとタイム差は「分:秒」の形式で表示し、秒は2桁で表示すること（例：1:05）。

同じタイムの選手はいないと仮定してよい。*/

#include <stdio.h>
#define LEN 20

struct Swimmer {
	char name[LEN];
	int min;
	int sec;
};
int time_diff(struct Swimmer a, struct Swimmer b);
int main()
{
	struct Swimmer time[5];
	int i, j;
	int diff;
	struct Swimmer tmp;
	for (i = 0; i < 5; i++) {
		printf("Swimmer %d : ", i + 1);
		scanf("%s %d %d", &time[i].name, &time[i].min, &time[i].sec);
	}
	for (i = 0; i < 5; i++) {
		for (j = i + 1; j < 5; j++) {
			diff = time_diff(time[i], time[j]);
			if (diff > 0) {
				tmp = time[i];
				time[i] = time[j];
				time[j] = tmp;
			}			
		}
	}
	printf("Ranking\n");
	for (i = 0; i < 4; i++) {
		diff = time_diff(time[i + 1], time[i]);
		printf("%d. %s %d: %02d (+%d:%02d)\n"
				, i + 1, time[i].name, time[i].min, time[i].sec, diff / 60, diff % 60);
	}
	return 0;
}

int time_diff(struct Swimmer a, struct Swimmer b)
{
	return ((a.min) * 60 + a.sec) - ((b.min) * 60 + b.sec);
}

/*
Swimmer 1 : Tanaka 1 12
Swimmer 2 : Suzuki 1 5
Swimmer 3 : Takahashi 1 20
Swimmer 4 : Watanabe 1 8
Swimmer 5 : Ito 1 15
Ranking
1. Suzuki 1:05 (+0:00)
2. Watanabe 1:08 (+0:03)
3. Tanaka 1:12 (+0:07)
4. Ito 1:15 (+0:10)
5. Takahashi 1:20 (+0:15)*/
