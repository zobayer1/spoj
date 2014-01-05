/*
USER: zobayer
TASK: GUANGGUN
ALGO: brute force, pattern
*/

#include <cstdio>

int main() {
	long long n, p, k;
	while(scanf("%lld", &n) == 1) {
		if(n < 10) printf("%lld\n", n*n);
		else {
			p = (n - 10) / 9 + 1;
			k = n - 10 - (p-1) * 9;
			printf("%lld\n", (81*p+1)+k*(k+2));
		}
	}
	return 0;
}