/*
USER: zobayer
TASK: DINGRP
ALGO: dynamic programming
*/

#include <cstdio>
#include <algorithm>
using namespace std;

const int INF = 0x3f3f3f3f;

int dp[100][100][6];
char fl[100][100][6], a[101];
int N, K;

int solve(int p, int q, int k) {
	if(k >= K) k = K-1;
	if(p > q) return 0;
	if(p == q) {
	    if(k == K-1) return 1;
	    return INF;
	}
	if(fl[p][q][k]) return dp[p][q][k];
	int &ret = dp[p][q][k], i;
	ret = INF; fl[p][q][k] = 1;
	if(k == K-1) ret = min(ret, solve(p+1, q, 0) + 1);
	for(i = p+1; i <= q; i++) if(a[p] == a[i]) ret = min(ret, solve(p+1, i-1, 0) + solve(i, q, k+1));
	return ret;
}

int main() {
	scanf("%d %d %s", &N, &K, a);
	int ret = solve(0, N-1, 0);
	if(ret < INF) printf("%d\n", ret);
	else printf("-1\n");
	return 0;
}
