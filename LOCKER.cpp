/*
USER: zobayer
TASK: LOCKER
ALGO: math, recurrence
*/
#include <cstdio>

typedef long long i64;

const i64 MOD = 1000000007;

i64 pow3(i64 n) {
	i64 b = 3, r = 1;
	while(n > 0) {
		if(n & 1) {
			r = r * b;
			if(r >= MOD) r %= MOD;
		}
		b = b * b;
		if(b >= MOD) b %= MOD;
		n >>= 1;
	}
	return r;
}

int main() {
	int test;
	i64 n, m, d, res;
	scanf("%d", &test);
	while(test--) {
		scanf("%lld", &n);
		d = n / 3; m = n % 3;
		if(n < 5) res = n;
		else if(m == 0) res = pow3(d);
		else if(m == 1) {
			res = pow3(d-1);
			res <<= 2;
			if(res >= MOD) res %= MOD;
		}
		else if(m == 2) {
			res = pow3(d);
			res <<= 1;
			if(res >= MOD) res %= MOD;
		}
		printf("%d\n", res);
	}
	return 0;
}