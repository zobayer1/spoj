/*
USER: zobayer
TASK: CIRCLE_E
ALGO: binary search
*/

#include <cmath>
#include <cstdio>

const double EPS = 1e-12;

double r1, r2, r3, area;

double getarea(double r) {
	return sqrt((r1+r2+r)*r1*r2*r) + sqrt((r2+r3+r)*r2*r3*r) + sqrt((r1+r3+r)*r1*r3*r);
}

double search(double lo, double hi) {
	int cnt = 50;
	double mid;
	while(cnt--) {
		mid = (lo + hi) / 2.0;
		if(area > getarea(mid)) lo = mid;
		else hi = mid;
	}
	return mid;
}

int main() {
	int test;
	scanf("%d", &test);
	while(test--) {
		scanf("%lf %lf %lf", &r1, &r2, &r3);
		area = sqrt((r1 + r2 + r3) * r1 * r2 * r3);
		printf("%.9lf\n", search(0.0, r1) + EPS);
	}
	return 0;
}