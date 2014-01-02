/*
USER: zobayer
TASK: DCEPC206
ALGO: binary indexed tree
*/

#include <cstdio>
#include <cstring>

typedef long long i64;

const int MAX = 1000001;

i64 BIT[MAX], ans;

void add(int pos, int val) {
	while(pos < MAX) {
		BIT[pos] += val;
		pos += (pos & -pos);
	}
}

i64 sum(int pos) {
	i64 ret = 0;
	while(pos > 0) {
		ret += BIT[pos];
		pos -= (pos & -pos);
	}
	return ret;
}

int main() {
	int test, i, p, n, a;
	scanf("%d", &test);
	while(test--) {
		scanf("%d", &n);
		memset(BIT, 0, sizeof BIT);
		for(i = 0, ans = 0; i < n; i++) {
			scanf("%d", &a);
			if(a > 0) {
				ans += sum(a-1);
				add(a, a);
			}
		}
		printf("%llu\n", ans);
	}
	return 0;
}
