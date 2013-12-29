/*
USER: zobayer
TASK: ZUMA
ALGO: dynamic programming
*/

#include <cstdio>
#include <algorithm>
using namespace std;

const int INF = 0x3f3f3f3f;

int dp[100][100][5];
char fl[100][100][5];
int a[100], N, K;

int solve(int p, int q, int k) {
	if(k >= K) k = K-1;
	if(p > q) return 0;
	if(p == q) return K-k-1;
	if(fl[p][q][k]) return dp[p][q][k];
	int &ret = dp[p][q][k], i;
	ret = INF; fl[p][q][k] = 1;
	if(k == K-1) ret = min(ret, solve(p+1, q, 0));
	else ret = min(ret, solve(p, q, k+1) + 1);
	for(i = p+1; i <= q; i++) if(a[p] == a[i]) ret = min(ret, solve(p+1, i-1, 0) + solve(i, q, k+1));
	return ret;
}

int main() {
	scanf("%d %d", &N, &K);
	for(int i = 0; i < N; i++) scanf("%d", &a[i]);
	printf("%d\n", solve(0, N-1, 0));
	return 0;
}