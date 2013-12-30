/*
USER: zobayer
TASK: QUEEN
ALGO: bfs
*/

#include <cstdio>
#include <cstring>
#include <queue>
using namespace std;

const int MAX = 1024;

int R, C;
char buff[MAX][MAX];
char flag[MAX][MAX];
int d[MAX][MAX];
int dr[] = {-1, -1, -1, 0, 0, 1, 1, 1};
int dc[] = {-1, 0, 1, -1, 1, -1, 0, 1};

inline bool valid(int r, int c) {
	return 0 <= r && r < R && 0 <= c && c < C && buff[r][c] != 'X';
}

int bfs(int sr, int sc, int er, int ec) {
	int ur, uc, vr, vc, k;
	queue< int > Q;
	d[sr][sc] = 0; flag[sr][sc] = (1<<8)-1;
	Q.push(sr); Q.push(sc);
	while(!Q.empty()) {
		ur = Q.front(); Q.pop();
		uc = Q.front(); Q.pop();
		for(k = 0; k < 8; k++) {
			vr = ur + dr[k], vc = uc + dc[k];
			while(valid(vr, vc) && (flag[vr][vc] & (1<<k))==0) {
				if(flag[vr][vc]) flag[vr][vc] |= (1<<k);
				else {
					d[vr][vc] = d[ur][uc] + 1;
					flag[vr][vc] |= (1<<k);
					if(vr == er && vc == ec) return d[vr][vc];
					Q.push(vr); Q.push(vc);
				}
				vr += dr[k], vc += dc[k];
			}
		}
	}
	return -1;
}

int main() {
	int test, i, j, sr, sc, er, ec;
	scanf("%d", &test);
	while(test--) {
		scanf("%d %d", &R, &C);
		gets(buff[0]);
		for(i = 0; i < R; i++) {
			gets(buff[i]);
			memset(flag[i], 0, sizeof(char)*C);
			for(j = 0; j < C; j++) {
				if(buff[i][j] == 'S') sr = i, sc = j;
				if(buff[i][j] == 'F') er = i, ec = j;
			}
		}
		printf("%d\n", bfs(sr, sc, er, ec));
	}
	return 0;
}
