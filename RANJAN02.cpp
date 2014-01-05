/*
USER: zobayer
TASK: RANJAN02
ALGO: math, observation
*/

#include <cstdio>

typedef long long i64;

i64 p3[36];

int main() {
	int n, i;
	for(p3[0] = i = 1; i < 36; i++) p3[i] = p3[i-1] * 3;
	scanf("%d", &i);
	while(i--) {
		scanf("%d", &n);
		printf("%lld\n", p3[n] - 1);
	}
	return 0;
}