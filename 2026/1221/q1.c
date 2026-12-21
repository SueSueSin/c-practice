/*
プリペイド式カード（電子マネー）を表す構造体 struct Card を用いて、
支払金額やチャージ金額を入力するたびにカードの状態を更新して表示する
プログラムを作成しなさい。ただし、以下の仕様を満たすこと。

構造体 struct Card は、残高（balance）、ポイント（points）、利用回数（count）
を int 型のメンバとして持つこと。
カードの初期状態は残高 1000 円、ポイント 0、利用回数 0 とし、構造体の初期化を用いて設定すること。
関数 int pay(struct Card *c, int amount) を作成すること。
この関数は、c が指すカードの残高から支払額 amount を引く処理を行い、以下のルールで状態を更新する。

残高が amount 以上ある場合：残高から amount を引き、利用回数 count を 1 増やし、
支払額の 10%（小数点以下切り捨て）を points に加算する。その後、支払いが成功したことを示す 1 を返す。
さらに、ポイントが 100 以上である間、ポイントから 100 を引き、
残高に 100 円を自動で還元（加算）すること（while 文を用いること）。
残高が足りない場合：状態は一切変更せず、失敗を示す 0 を返す。
関数 pay の中では、演算子 -> を用いてメンバにアクセスすること。
0 以下の値が入力されたらプログラムを終了すること。
printf と scanf は main 関数内にのみ記述すること。
プロトタイプ宣言を用いて関数を記述すること。*/

#include <stdio.h>

struct Card {
    int balance;
    int points;
    int count;
} ;

int pay(struct Card *c, int amount);

int main()
{
    int amount;
    struct Card p = {1000, 0, 0};
    int kousin;
    while (1) {
        printf("PAY : ");
        scanf("%d", &amount);
        if (amount <= 0) {
            break;
        }
        kousin = pay(&p, amount);
        if (kousin == 0) {
            printf("Insufficient balance!\n");
            printf("Balance %d, Points %d, Count %d\n", p.balance, p.points, p.count);
        } else  if (kousin == 1) {
            printf("Balance %d, Points %d, Count %d\n", p.balance, p.points, p.count);
        }
    }
    return 0;
}

int pay(struct Card *c, int amount)
{
    if (c->balance >= amount) {
        c->balance -= amount;
        c->count++;
        c->points += (int)(amount * 0.1);
            while (c->points >= 100) {
                c->points -= 100;
                c->balance += 100;
            }
        return 1;
    } else {
        return 0;
    }
}



