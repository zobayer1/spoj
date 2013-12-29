/*
USER: zobayer
TASK: PEGS
ALGO: dynamic programming
*/

#define _CRT_SECURE_NO_WARNINGS
#include <cstdio>
#include <vector>
using namespace std;

typedef pair< int, int > pii;

vector<pii> moves[15];

void initMoves() {
	moves[0].push_back(pii(1,3)), moves[0].push_back(pii(2,5));
	moves[1].push_back(pii(3,6)), moves[1].push_back(pii(4,8));
	moves[2].push_back(pii(4,7)), moves[2].push_back(pii(5,9));
	moves[3].push_back(pii(1,0)), moves[3].push_back(pii(6,10)), moves[3].push_back(pii(7,12)), moves[3].push_back(pii(4,5));
	moves[4].push_back(pii(7,11)), moves[4].push_back(pii(8,13));
	moves[5].push_back(pii(2,0)), moves[5].push_back(pii(4,3)), moves[5].push_back(pii(8,12)), moves[5].push_back(pii(9,14));
	moves[6].push_back(pii(3,1)), moves[6].push_back(pii(7,8));
	moves[7].push_back(pii(4,2)), moves[7].push_back(pii(8,9));
	moves[8].push_back(pii(7,6)), moves[8].push_back(pii(4,1));
	moves[9].push_back(pii(5,2)), moves[9].push_back(pii(8,7));
	moves[10].push_back(pii(6,3)), moves[10].push_back(pii(11,12));
	moves[11].push_back(pii(7,4)), moves[11].push_back(pii(12,13));
	moves[12].push_back(pii(11,10)), moves[12].push_back(pii(13,14)), moves[12].push_back(pii(7,3)), moves[12].push_back(pii(8,5));
	moves[13].push_back(pii(12,11)), moves[13].push_back(pii(8,4));
	moves[14].push_back(pii(13,12)), moves[14].push_back(pii(9,5));
}

bool dp[1 << 15];
bool fl[1 << 15];

bool solve(int mask) {
	if((mask & (mask - 1)) == 0) return true;
	if(fl[mask]) return dp[mask];
	fl[mask] = true;
	bool &ret = dp[mask]; ret = false;
	int i, j, tar, jmp, nmask;
	for(i = 0; i < 15; i++) {
		if(mask & (1 << i)) {
			for(j = 0; j < (int)moves[i].size(); j++) {
				jmp = moves[i][j].first;
				tar = moves[i][j].second;
				nmask = mask;
				if((mask & (1 << jmp)) && !(mask & (1 << tar))) {
					nmask |= (1 << tar);
					nmask &= ~(1 << jmp);
					nmask &= ~(1 << i);
					ret |= solve(nmask);
					if(ret) return ret;
				}
			}
		}
	}
	return ret;
}

int main() {
	int n, i, p, mask;
	//freopen("in.txt", "r", stdin);
	initMoves();
	while(scanf("%d", &n) == 1) {
		for(i = mask = 0; i < n; i++) {
			scanf("%d", &p);
			p--;
			mask |= (1 << p);
		}
		if(solve(mask)) puts("yes");
		else puts("no");
	}
	return 0;
}
