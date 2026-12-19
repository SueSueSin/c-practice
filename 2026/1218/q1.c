/*
3つの商品は struct Item 型の配列に格納すること。

関数 double calc_price(struct Item item) を作成すること。この関数は、商品の種類に応じて switch 文で場合分けし、以下のルールで価格を返すこと。

DRINK：unit * count（まとめ買い割引なし）
BOOK：list_price - discount
APPLIANCE：base_price * 0.9
価格は小数点以下2桁まで表示すること。
商品の種類は 0（DRINK）、1（BOOK）、2（APPLIANCE）のいずれかで入力され、それ以外の値は入力されないと仮定してよい。
printf と scanf は main 関数内にのみ記述すること。
*/

#include <stdio.h>

enum ItemType {DRINK, BOOK, APPLIANCE};

struct Drink {
	int unit;
	int count;
};

struct Book {
	int list_price;
	int discount;
};

union PriceInfo {
	struct Drink drink;
	struct Book book;
	double base_price;
};

struct Item {
	enum ItemType type;
	union PriceInfo info;
};

double calc_price(struct Item item);
int main()
{
	struct Item a[3];
	int i;
	double drink, book, appli;
	double price, total = 0.0;
	for (i = 0; i < 3; i++) {	
		printf("Type : ");
		scanf("%d", &a[i].type);
		if (a[i].type == DRINK) {
			printf("unit count : ");
			scanf("%d %d", &a[i].info.drink.unit, &a[i].info.drink.count);
		} else if (a[i].type == BOOK) {
			printf("list distance : ");
			scanf("%d %d", &a[i].info.book.list_price, &a[i].info.book.discount);
		} else if (a[i].type == APPLIANCE) {
            printf("base_price : ");
            scanf("%lf", &a[i].info.base_price);
		}
		price = calc_price(a[i]);
        total += price;
		printf("Price : %.2f\n", price);
	}
	printf("Total : %.2f\n", total);
	return 0;
}

double calc_price(struct Item item)
{
	switch (item.type) {
		case DRINK:
			return (double)item.info.drink.unit * item.info.drink.count;
		case BOOK:
			return (double)(item.info.book.list_price - item.info.book.discount);
		case APPLIANCE:
			return item.info.base_price * 0.9;
		default:
			return 0.0;
	}
}
