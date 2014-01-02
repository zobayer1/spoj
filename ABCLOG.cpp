/*
USER: zobayer
TASK: ABCLOG
ALGO: bit manipulation, ad-hoc
*/

#include <cstdio>

int main() {
	long long a, b;
	while(scanf("%lld", &a) == 1 && a != -1) {
		b = 0;
		while(a > 0) {
			b = (b<<1) + (a&1);
			a >>= 1;
		}
		printf("%lld\n", b);
	}
	return 0;
}
