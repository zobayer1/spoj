/*
USER: zobayer
TASK: BC
ALGO: math
*/

#include <cmath>
#include <cstdio>

int main() {
	int test, cs;
	double n, m, k, a, b;
	scanf("%d", &test);
	for(cs = 1; cs <= test; cs++) {
		scanf("%lf %lf %lf", &n, &m, &k);
		a = n * m * k - 1.0;
		b = ceil(log2(n)) + ceil(log2(m)) + ceil(log2(k));
		printf("Case #%d: %.0lf %.0lf\n", cs, a, b);
	}
	return 0;
}