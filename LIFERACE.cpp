/*
USER: zobayer
TASK: LIFERACE
ALGO: math, sum
*/

#include <cstdio>
#include <algorithm>
using namespace std;

const int MAX = 10105250;
const int N = 1000000;

typedef long long i64;

int g[MAX], add[N+1];
i64 sg[MAX], ig[MAX], sg3[N];

void init() {
	sg[1] = ig[1] = g[1] = 1;
	for(int i = 2; i < MAX; i++) {
		g[i] = g[i - g[g[i - 1]]] + 1;
		sg[i] = sg[i - 1] + g[i];
		ig[i] = ig[i - 1] + (i64)g[i] * i;
	}
}

inline i64 g3(i64 n) {
	i64 n3 = n * n * n;
	int i = lower_bound(ig + 1, ig + MAX, n3) - ig;
	return sg[i - 1] + (n3 - ig[i - 1] + (i - 1)) / i;
}

int main() {
	int i, j, x, y, v, incr;
	
	init();
	
	scanf("%d %d", &x, &y);
	
	while(x--) {
		scanf("%d %d %d", &i, &j, &v);
		if(i > j) swap(i, j);
		add[i] += v; add[j+1] -= v;
	}
	
	for(i = 1, incr = 0; i < N; i++) {
		incr += add[i];
		sg3[i] = g3(i) + incr + sg3[i-1];
	}
	
	while(y--) {
		scanf("%d %d", &i, &j);
		if(i > j) swap(i, j);
		printf("%lld\n", sg3[j] - sg3[i-1]);
	}
	
	return 0;
}