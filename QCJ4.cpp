/*
USER: zobayer
TASK: QCJ4
ALGO: ternary search
*/
#include <cstdio>
#include <cmath>

typedef struct {
	double x, y;
} point;

const int MAX = 512;
const int ITER = 32;

point p[MAX];
double mnx, mny, mxx, mxy;
int n;

double distsq(const point &a, const point &b) {
	return (a.x-b.x)*(a.x-b.x) + (a.y-b.y)*(a.y-b.y);
}

double eval(double x, double y) {
	point a; a.x = x, a.y = y;
	double d, mxd = 0;
	for(int i = 0; i < n; i++) {
		d = distsq(p[i], a);
		if(d > mxd) mxd = d;
	}
	return mxd;
}

double ternaryY(double x) {
	int cnt = ITER;
	double L, R, lo = mny, hi = mxy; 
	while(cnt--) {
		L = (2.0 * lo + hi) / 3.0;
		R = (lo + 2.0 * hi) / 3.0;
		if(eval(x, L) < eval(x, R)) hi = R;
		else lo = L;
	}
	return (L + R) / 2.0;
}

double ternaryX() {
	int cnt = ITER;
	double L, R, lo = mnx, hi = mxx;
	while(cnt--) {
		L = (2.0 * lo + hi) / 3.0;
		R = (lo + 2.0 * hi) / 3.0;
		if(eval(L, ternaryY(L)) < eval(R, ternaryY(R))) hi = R;
		else lo = L;
	}
	return (L + R) / 2.0;
}

int main() {
	scanf("%d", &n);
	mxx = mxy = -1, mnx = mny = 1001;
	for(int i = 0; i < n; i++) {
		scanf("%lf %lf", &p[i].x, &p[i].y);
		mnx = p[i].x < mnx ? p[i].x : mnx;
		mny = p[i].y < mny ? p[i].y : mny;
		mxx = p[i].x > mxx ? p[i].x : mxx;
		mxy = p[i].y > mxy ? p[i].y : mxy;
	}
	double x = ternaryX();
	double y = ternaryY(x);
	double d = sqrt(eval(x, y));
	printf("%.2lf\n", d * 2.0 + 1e-9);
	return 0;
}