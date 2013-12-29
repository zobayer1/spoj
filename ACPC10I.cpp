/*
USER: zobayer
TASK: ACPC10I
ALGO: permutation, geometry
*/

#include <cstdio>
#include <algorithm>
using namespace std;

typedef long long i64;
typedef struct { i64 x, y; } Point;

const int N = 10;

i64 direction(const Point &a, const Point &b, const Point &c) {
	return a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y);
}

inline bool intersect(const Point &p1, const Point &p2, const Point &p3, const Point &p4) {
	i64 d1, d2, d3, d4;
	d1 = direction(p3, p4, p1);
	d2 = direction(p3, p4, p2);
	d3 = direction(p1, p2, p3);
	d4 = direction(p1, p2, p4);
	if(((d1 < 0 && d2 > 0) || (d1 > 0 && d2 < 0)) && ((d3 < 0 && d4 > 0) || (d3 > 0 && d4 < 0))) return true;
	return false;
}

int main() {
	int n, i, j, cs = 1, cost;
	int d[N][N], idx[N];
	Point p[N];
	i64 res, minres;
	//freopen("in.txt", "r", stdin);
	while(scanf("%d %d", &n, &cost) == 2 && n) {
		for(i = 0; i < n; i++) {
			scanf("%lld %lld", &p[i].x, &p[i].y);
			idx[i] = i;
		}
		for(i = 0; i < n; i++) {
			for(j = 0; j < n; j++) {
				scanf("%d", &d[i][j]);
			}
		}
		minres = -1; idx[n] = 0;
		do {
			res = 0;
			for(i = 0; i < n; i++) {
				res += d[idx[i]][idx[i+1]];
			}
			for(i = 0; i < n; i++) {
				for(j = 0; j < i; j++) {
					if(intersect(p[idx[i]], p[idx[i+1]], p[idx[j]], p[idx[j+1]])) {
						res += cost; 
					}
				}
			}
			if(minres == -1) minres = res;
			else minres = min(minres, res);
		} while(next_permutation(idx + 1, idx + n));
		printf("%d. %lld\n", cs++, minres);
	}
	return 0;
}