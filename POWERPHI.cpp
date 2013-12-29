/*
USER: zobayer
TASK: POWERPHI
ALGO: matrix exponentiation
*/

#include <cstdio>

typedef long long i64;

const i64 MOD = 1000000007;

void mul(i64 a[2][2], i64 b[2][2]) {
	i64 r[2][2];
	r[0][0] = a[0][0]*b[0][0] + a[0][1]*b[1][0]; if(r[0][0] >= MOD) r[0][0] %= MOD;
	r[0][1] = a[0][0]*b[0][1] + a[0][1]*b[1][1]; if(r[0][1] >= MOD) r[0][1] %= MOD;
	r[1][0] = a[1][0]*b[0][0] + a[1][1]*b[1][0]; if(r[1][0] >= MOD) r[1][0] %= MOD;
	r[1][1] = a[1][0]*b[0][1] + a[1][1]*b[1][1]; if(r[1][1] >= MOD) r[1][1] %= MOD;
	a[0][0] = r[0][0], a[0][1] = r[0][1], a[1][0] = r[1][0], a[1][1] = r[1][1];
}

void exp(i64 r[2][2], int n) {
	i64 b[2][2] = {{1, 1}, {1, 0}};
	r[0][0] = r[1][1] = 1, r[0][1] = r[1][0] = 0;
	while(n > 0) {
		if(n & 1) mul(r, b);
		n >>= 1;
		mul(b, b);
	}
}

int main() {
	int test, n;
	i64 r[2][2], res;
	scanf("%d", &test);
	while(test--) {
		scanf("%d", &n);
		if(n < 2) printf("%d\n", n+1);
		else {
			exp(r, n-1);
			res = r[0][0] + (r[0][1] << 1);
			if(res >= MOD) res %= MOD;
			printf("%lld\n", res);
		}
	}
	return 0;
}
