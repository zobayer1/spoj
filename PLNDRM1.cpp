/*
USER: zobayer
TASK: PLNDRM1
ALGO: dynamic programming
*/
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

const int MAX = 128;
const int INF = 0x3f3f3f3f;

int dp[MAX][MAX], n;
char str[MAX];

int solve(int i, int j) {
	if(i > j) return 0;
	if(i == j) return str[i] > 'Z' ? 1 : 0;
	if(dp[i][j] != -1) return dp[i][j];
	int &ret = dp[i][j]; ret = INF;
	int neq = (str[i] != str[j] && str[i] - str[j] != 32 && str[i] - str[j] != -32);
	ret = min(ret, min(solve(i+2, j), solve(i, j-2)) + 3);
	ret = min(ret, solve(i+1, j) + 1 + (str[i] > 'Z'));
	ret = min(ret, solve(i, j-1) + 1 + (str[j] > 'Z'));
	ret = min(ret, solve(i+1, j-1) + (str[i] > 'Z') + (str[j] > 'Z') + (neq ? 2 : 0));
	return ret;
}

int main() {
	int test;
	scanf("%d", &test);
	while(test--) {
		scanf("%s", str);
		n = strlen(str);
		memset(dp, -1, sizeof dp);
		printf("%d\n", solve(0, n-1));
	}
	return 0;
}
