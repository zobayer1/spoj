/*
USER: zobayer
TASK: DCEPC501
ALGO: dynamic programming
*/

#include <cstring>
#include <cstdio>
#include <algorithm>
using namespace std;

const int MAX = 100001;

typedef long long i64;

int a[MAX], n;
i64 dp[MAX], s[MAX];

i64 solve(int pos) {
	if(pos > n) return 0;
	i64 &ret = dp[pos];
	if(ret != -1) return ret;
	ret = 0;
	for(int i = 0; i < 3; i++) {
		if(pos + i <= n) {
			ret = max(ret, s[pos + i] - s[pos-1] + solve(pos+(i+1)*2));
		}
	}
	return ret;
}

int main() {
	int test, i;
	scanf("%d", &test);
	while(test--) {
		scanf("%d", &n);
		for(i = 1; i <= n; i++) {
			scanf("%d", &a[i]);
			s[i] = s[i-1] + a[i];
		}
		memset(dp, -1, sizeof dp);
		printf("%lld\n", solve(1));
	}
	return 0;
}