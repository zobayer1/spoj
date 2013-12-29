/*
USER: zobayer
TASK: SUM1
ALGO: math
*/
#include <cstdio>

typedef long long i64;

i64 sum(i64 a, i64 d, i64 l) {
	if(l < a) return 0;
	i64 n = (l - a) / d + 1;
	return (2*a + (n-1)*d)*n/2;
}

int main() {
	int test, n;
	i64 res;
	scanf("%d", &test);
	while(test--) {
		scanf("%d", &n);
		n--;
		res = sum(3, 3, n/3*3);
		res += sum(5, 5, n/5*5);
		res -= sum(15, 15, n/15*15);
		printf("%lld\n", res);
	}
	return 0;
}