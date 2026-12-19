/*
電車・バス・タクシーの3種類の交通手段を、列挙型・共用体・構造体を組み合わせて表現し、3回の移動の運賃とその合計を表示するプログラムを作成しなさい。ただし、以下の仕様を満たすこと。
3回の移動は struct Trip 型の配列に格納すること。

関数 double calc_fare(struct Trip t) を作成すること。この関数は、交通手段の種類に応じて switch 文で場合分けし、以下のルールで運賃を返すこと。

TRAIN：stops * fare_per_stop

BUS：flat_fare

TAXI：base + km * 300.0

運賃は小数点以下1桁まで表示すること。

交通手段の種類は 0（TRAIN）、1（BUS）、2（TAXI）のいずれかで入力され、それ以外の値は入力されないと仮定してよい。

printf と scanf は main 関数内にのみ記述すること。
*/

#include <stdio.h>
enum TransportType {TRAIN, BUS, TAXI};

struct Train {
    int stops;
    int fare_per_stop;
};
struct Taxi {
    int base;
    double km;
};
union TripInfo {
    struct Train train;
    int flat_fare;
    struct Taxi taxi;
};
struct Trip {
    enum TransportType type;
    union TripInfo info;
};

double calc_fare(struct Trip t);

int main()
{
	struct Trip a[3];
	int i;
	double price, total = 0.0;
	for (i = 0; i < 3; i++) {
		printf("Type : ");
		scanf("%d", &a[i].type);
		if (a[i].type == TRAIN) {
			printf("stops fare_per_stop : ");
			scanf("%d %d", &a[i].info.train.stops
							, &a[i].info.train.fare_per_stop);
		} else if (a[i].type == BUS) {
			printf("flat_fare : ");
			scanf("%d", &a[i].info.flat_fare);
		} else if (a[i].type == TAXI) {
            printf("base km : "); 
            scanf("%d %lf", &a[i].info.taxi.base, &a[i].info.taxi.km);
		}
		price = calc_fare(a[i]);
		printf("Fare : %.1f\n", price);
		total += price;
	}
	printf("Total : %.1f\n", total);
	return 0;
}

double calc_fare(struct Trip t)
{
	switch (t.type) {
		case TRAIN:
			return (double)t.info.train.stops * t.info.train.fare_per_stop;
		case BUS:
			return (double)t.info.flat_fare;
		case TAXI:
			return t.info.taxi.base + t.info.taxi.km * 300.0;
		default:
			return 0.0;
	}
}
/*
[ub621644@remote05 1219]$ ./a.out
Type : 0
stops fare_per_stop : 5 40
Fare : 200.0
Type : 1
flat_fare : 220
Fare : 220.0
Type : 2
base km : 500 2.5
Fare : 1250.0
Total : 1670.0
[ub621644@remote05 1219]$ ./a.out
Type : 0
stops fare_per_stop : 5 40
Fare : 200.0
Type : 0
stops fare_per_stop : 5 40
Fare : 200.0
Type : 0
stops fare_per_stop : 5 40
Fare : 200.0
Total : 600.0
*/
