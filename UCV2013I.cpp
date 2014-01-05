/*
USER: zobayer
TASK: UCV2013I
ALGO: geometry
*/

#include <cstdio>
#include <cmath>

int main() {
	double PI = acos(-1.0);
	int n, r;
	while(scanf("%d %d", &r, &n) == 2 && (n|r)) printf("%.2lf\n", (double)r / sin(PI / 2.0 / n));
	return 0;
}