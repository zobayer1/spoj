/*
USER: zobayer
TASK: ACPC10G
ALGO: dynamic programming
*/

#include <cstdio>
#include <cstring>
#include <queue>
#include <algorithm>
using namespace std;

#define _abs(x) ((x)<0?-(x):(x))

typedef long long i64;
typedef struct { i64 x, y; } Cell;

int n, cs, fl[16][1 << 16];
i64 dp[16][1 << 16];
i64 cost[16][16];
Cell k[16], b[16];

i64 solve(int pos, int mask) {
	if(mask == ((1 << n)-1)) return 0;
	if(fl[pos][mask] == cs) return dp[pos][mask];
	fl[pos][mask] = cs;
	i64 &ret = dp[pos][mask];
	memset(&ret, 0x3f, sizeof(ret));
	for(int i = 0; i < n; i++) {
		if((mask & (1 << i)) == 0) {
			ret = min(ret, cost[pos][i] + solve(pos + 1, mask | (1 << i)));
		}
	}
	return ret;
}

const int KN = 101;

i64 dk[KN][KN];
int dx[] = {-1, -1, 1, 1, -2, -2, 2, 2};
int dy[] = {-2, 2, -2, 2, -1, 1, -1, 1};

void precalc() {
	int x, y, x1, y1, i;
	queue< int > Q;
	memset(dk, 0x3f, sizeof dk);
	x = y = (KN >> 1);
	dk[x][y] = 0;
	Q.push(x); Q.push(y);
	while(!Q.empty()) {
		x = Q.front(); Q.pop();
		y = Q.front(); Q.pop();
		for(i = 0; i < 8; i++) {
			x1 = x + dx[i], y1 = y + dy[i];
			if(0 <= x1 && x1 < KN && 0 <= y1 && y1 < KN) {
				if(dk[x1][y1] > dk[x][y] + 1) {
					dk[x1][y1] = dk[x][y] + 1;
					Q.push(x1); Q.push(y1);
				}
			}
		}
	}
}

i64 knight(i64 x, i64 y) {
	i64 step, res = 0;
	if(x < y) swap(x, y);
	while((x<<1) > KN) {
		step = x / 2 / 2; res += step;
		x -= step * 2; y -= step;
		if(y < 0) y = ((y % 2) + 2) % 2;
		if(x < y) swap(x, y);
	}
	res += dk[x+(KN>>1)][y+(KN>>1)];
	return res;
}

int main() {
	int i, j;
	cs = 1;
	precalc();
	
	while(scanf("%d", &n) == 1 && n) {
		for(i = 0; i < n; i++) scanf("%lld %lld", &k[i].x, &k[i].y);
		for(i = 0; i < n; i++) scanf("%lld %lld", &b[i].x, &b[i].y);
		for(i = 0; i < n; i++) {
			for(j = 0; j < n; j++) {
				cost[i][j] = knight(_abs(k[i].x - b[j].x), _abs(k[i].y - b[j].y));
			}
		}
		printf("%d. %lld\n", cs++, solve(0, 0));
	}
	
	return 0;
}