/*
USER: zobayer
TASK: HOLI
ALGO: graph, dfs
*/

#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

typedef pair< int, int > pii;
typedef long long i64;

const int MAX = 100001;

vector< pii > G[MAX];
int N;
i64 ans;

int dfs(int u, int p) {
	int i, v, w, cnt, ret = 1, sz = G[u].size();
	for(i = 0; i < sz; i++) {
		v = G[u][i].first, w = G[u][i].second;
		if(v == p) continue;
		cnt = dfs(v, u);
		ret += cnt;
		ans += (i64)2 * min(cnt, N - cnt) * w;
	}
	return ret;
}

int main() {
	int test, cs, i, u, v, w;
	//freopen("in", "r", stdin);
	scanf("%d", &test);
	for(cs = 1; cs <= test; cs++) {
		scanf("%d", &N);
		for(i = 1; i <= N; i++) G[i].clear();
		for(i = 1; i < N; i++) {
			scanf("%d %d %d", &u, &v, &w);
			G[u].push_back(pii(v, w));
			G[v].push_back(pii(u, w));
		}
		ans = 0;
		dfs(1, 0);
		printf("Case #%d: %lld\n", cs, ans);
	}
	return 0;
}
