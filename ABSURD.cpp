/*
USER: zobayer
TASK: ABSURD
ALGO: ad-hoc
*/

#include <cstdio>

typedef long long i64;

int main() {
	int test;
	i64 c, shift, mn, mx;
	scanf("%d", &test);
	while(test--) {
		scanf("%lld", &c);
		shift = 1;
		while(c % 10 == 0) {
			shift *= 10;
			c /= 10;
		}
		mn = shift * ((c % 10 <= 5) ? c / 10 * 10 : c / 10 * 10 + 5);
		mx = shift * ((c % 10 < 5) ? c / 10 * 10 + 5 : (c / 10 + 1) * 10);
		if(mn * 100 >= c * shift * 95 || mx * 100 <= c * shift * 105) puts("absurd");
		else puts("not absurd");
	}
	return 0;
}