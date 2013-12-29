/*
USER: zobayer
TASK: CADYDIST
ALGO: greedy, sorting
*/

#include <cstdio>
#include <cassert>
#include <algorithm>
using namespace std;

typedef long long i64;

const int MAX = 100000;

int p[MAX], a[MAX];

int main() {
	int n, i;
	i64 res;
	while(scanf("%d", &n) == 1 && n) {
		assert(n <= 100000);
		for(i = 0; i < n; i++) {
			scanf("%d", a+i);
			assert(a[i] <= 100000);
		}
		for(i = 0; i < n; i++) {
			scanf("%d", p+i);
			assert(p[i] <= 100000);
		}
		sort(a, a + n);
		sort(p, p + n);
		res = 0;
		for(i = 0; i < n; i++) res += (i64)a[i] * p[n-i-1];
		printf("%lld\n", res);
	}
	return 0;
}