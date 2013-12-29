/*
USER: zobayer
TASK: AMR10A
ALGO: geometry
*/

#include <cstdio>

typedef long long i64;

typedef struct { i64 x, y; } Point;

const int MAX = 50001;

i64 sum[MAX];
Point points[MAX];

int main() {
	int n, q, i, a, b;
	i64 sumt, suma, sumb;
	scanf("%d %d", &n, &q);
	for(i = 0; i < n; i++) {
		scanf("%lld %lld", &points[i].x, &points[i].y);
	}
	points[n] = points[0];
	for(i = 0; i < n; i++) {
		sum[i] = points[i].x * points[i+1].y - points[i+1].x * points[i].y;
		if(i > 0) sum[i] += sum[i-1];
	}
	while(q--) {
		scanf("%d %d", &a, &b);
		suma = a > 0 ? sum[a-1] : 0;
		suma += sum[n-1] - sum[b-1];
		suma += points[a].x * points[b].y - points[b].x * points[a].y;
		sumb = sum[n-1] - suma;
		sumt = -(suma > sumb ? suma : sumb);
		printf("%.1lf\n", 0.5 * sumt);
	}
	return 0;
}