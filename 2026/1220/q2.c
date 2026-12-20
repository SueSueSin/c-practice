/*
5件の商品データ（商品名・価格・在庫数）を入力し、
在庫切れでない商品（在庫数が1以上）の中から最も価格が安い商品を見つけ出して表示し、
あわせて在庫全体の合計金額（価格 × 在庫数）を表示するプログラムを作成しなさい。ただし、以下の仕様を満たすこと。
商品を表す構造体 struct Product は、商品名（char name[20]）、価格（int price）、在庫数（int stock）を
メンバとして持つこと。商品名は空白を含まない19文字以下の英字であると仮定してよい。
5件の商品は struct Product 型の配列に格納すること。
関数 int find_cheapest_in_stock(const struct Product list[], int n) 
を作成すること。この関数は、要素数 n の配列 list から
「在庫数が1以上（stock >= 1）」かつ「価格が最も安い」商品の添字（インデックス）を返す。
該当する商品が1つもない場合は -1 を返すこと。
関数 int calc_total_value(const struct Product list[], int n) を作成すること。
この関数は、全商品の在庫金額（price * stock）の合計を返す。
同価格の最安商品がある場合は、先に入力された商品を優先すること。*/

#include <stdio.h>
#define LEN 20
struct Product {
    char name[LEN];
    int price;
    int stock;
};
int find_cheapest_in_stock(const struct Product list[], int n);
int calc_total_value(const struct Product list[], int n);
int main()
{
    struct Product list[5];
    int i;
    int find, total;
    for (i = 0; i < 5; i++) {
        printf("Product %d : ", i + 1);
        scanf("%s %d %d", list[i].name, &list[i].price, &list[i].stock);
    }
    find = find_cheapest_in_stock(list, 5);
    total = calc_total_value(list, 5);
    if (find == -1) {
        printf("Cheapest in stock : None\n");
    } else {
        printf("Cheapest in stock : %s (%d yen, stock: %d)\n"
            , list[find].name, list[find].price, list[find].stock);
    }
    printf("Total inventory value : %d yen\n", total);
    return 0;
}

int find_cheapest_in_stock(const struct Product list[], int n)
{
    int i;
    int min_i = 0;
    int min_price = list[0].price;
    for (i = 0; i < n; i++) {
        if (((list + i)->stock > 0) && (min_price > (list + i)->price)) {
            min_price = (list + i)->price;
            min_i = i;
        }
    }
    return min_i;
}

int calc_total_value(const struct Product list[], int n)
{
    int total = 0;
    int i;
    for (i = 0; i < n; i++) {
        total += (list + i)->price * (list + i)->stock;
    }
    return total;
}
/*
Product 1 : Appple 120 0
Product 2 : Banana 150 5
Product 3 : Orange 100 3
Product 4 : Grape 300 2
Product 5 : Melon 500 0
Cheapest in stock : Orange (100 yen, stock: 3)
Total inventory value : 1650 yen

Product 1 : Apple 120 0
Product 2 : Banana 150 0
Product 3 : Orange 100 0
Product 4 : Grape 300 0
Product 5 : Melon 500 0
Cheapest in stock : None
Total inventory value : 0 yen*/