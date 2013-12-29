/*
USER: zobayer
TASK: ABSHIP
ALGO: data structure
*/
#include <cstdio>
#include <algorithm>
using namespace std;

const int TMAX = 349526;
const int MAX = 512;
const double EPS = 1e-9;

typedef struct { int sum, id; } TNode;
typedef long long i64;

TNode tr[TMAX];
char grid[MAX][MAX];
int stck[MAX * MAX];
int shipid, R, C, S, top;
int dr[] = {0, 0, -1, 1};
int dc[] = {-1, 1, 0, 0};

void upd(int Node, int RL, int RH, int CL, int CH, int qrl, int qrh, int qcl, int qch) {
	qrl = max(RL, qrl); qcl = max(CL, qcl); qrh = min(RH, qrh); qch = min(CH, qch);
	if(qrl > qrh || qcl > qch) return;
	if(tr[Node].id == shipid && tr[Node].sum == (RH-RL+1)*(CH-CL+1)) return;
	if(RL == qrl && RH == qrh && CL == qcl && CH == qch) {
		tr[Node].id = shipid;
		tr[Node].sum = (RH-RL+1)*(CH-CL+1);
		return;
	}
	int mdr = (RL+RH)>>1, mdc = (CL+CH)>>1, nxt = Node << 2, i;
	upd(nxt+1, RL, mdr, CL, mdc, qrl, qrh, qcl, qch);
	upd(nxt+2, RL, mdr, mdc+1, CH, qrl, qrh, qcl, qch);
	upd(nxt+3, mdr+1, RH, CL, mdc, qrl, qrh, qcl, qch);
	upd(nxt+4, mdr+1, RH, mdc+1, CH, qrl, qrh, qcl, qch);
	for(tr[Node].id = shipid, tr[Node].sum = 0, i = 1; i <= 4; i++) {
		tr[Node].sum += (tr[nxt + i].id == shipid ? tr[nxt + i].sum : 0);
	}
}

void dfs(int r, int c) {
	int r1, c1, i;
	top = 0;
	stck[top++] = c; stck[top++] = r;
	grid[r][c] = 'Y';
	while(top > 0) {
		r = stck[--top]; c = stck[--top];
		upd(0, 0, R-S, 0, C-S, max(0, r-S+1), min(R-S, r), max(0, c-S+1), min(C-S, c));
		//printf("%d %d\n", r, c);
		for(i = 0; i < 4; i++) {
			r1 = r + dr[i]; c1 = c + dc[i];
			if(0 <= r1 && r1 < R && 0 <= c1 && c1 < C && grid[r1][c1] == 'X') {
				stck[top++] = c1; stck[top++] = r1;
				grid[r1][c1] = 'Y';
			}
		}
	}
}

int main() {
	int i, j;
	i64 sum;
	//freopen("in.txt", "r", stdin);
	scanf("%d %d %d", &R, &C, &S);
	gets(grid[0]);
	for(i = 0; i < R; i++) {
		gets(grid[i]);
	}
	shipid = 0;
	sum = 0;
	for(i = 0; i < R; i++) {
		for(j = 0; j < C; j++) {
			if(grid[i][j] == 'X') {
				shipid++;
				//printf("ShipID = %d\n", shipid);
				dfs(i, j);
				sum += tr[0].sum;
			}
		}
	}
	//printf("%lld\n", sum);
	printf("%.6lf\n", (double)sum / (R-S+1) / (C-S+1) + EPS);
	return 0;
}