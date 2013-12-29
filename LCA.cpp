/*
USER: zobayer
TASK: LCA
ALGO: tarjan's offline lca
*/

#include <cstdio>
#include <cstring>
#include <vector>
using namespace std;

typedef pair< int, int > pii;

const int MAX = 1024;

int Root[MAX], Rank[MAX];
int ans[MAX], color[MAX], ancestor[MAX], indeg[MAX];

vector< int > G[MAX];
vector< pii > P[MAX];

void make_set(int x) {
	Root[x] = x;
	Rank[x] = 0;
}

int find_set(int x) {
	if(x != Root[x]) Root[x] = find_set(Root[x]);
	return Root[x];
}

void union_set(int x, int y) {
	x = find_set(x);
	y = find_set(y);
	if(Rank[x] > Rank[y]) Root[y] = x;
	else {
		Root[x] = y;
		if(Rank[x] == Rank[y]) Rank[y]++;
	}
}

void lca(int u) {
	int v, i, sz;
	make_set(u);
	ancestor[find_set(u)] = u;
	sz = G[u].size();
	for(i = 0; i < sz; i++) {
		v = G[u][i];
		lca(v);
		union_set(u, v);
		ancestor[find_set(u)] = u;
	}
	color[u] = 1;
	sz = P[u].size();
	for(i = 0; i < sz; i++) {
		v = P[u][i].first;
		if(color[v]) ans[P[u][i].second] = ancestor[find_set(v)];
	}
}

int main() {
	int test, cs, n, i, j, e, q, rt;
	//freopen("in.txt", "r", stdin);
	scanf("%d", &test);
	for(cs = 1; cs <= test; cs++) {
		scanf("%d", &n);
		for(i = 1; i <= n; i++) {
			G[i].clear();
			P[i].clear();
			color[i] = indeg[i] = 0;
		}
		for(i = 1; i <= n; i++) {
			scanf("%d", &e);
			while(e--) {
				scanf("%d", &j);
				G[i].push_back(j);
				indeg[j]++;
			}
		}
		for(rt = 1; rt <= n; rt++) if(!indeg[rt]) break;
		scanf("%d", &q);
		for(e = 0; e < q; e++) {
			scanf("%d %d", &i, &j);
			P[i].push_back(pii(j, e));
			P[j].push_back(pii(i, e));
		}
		lca(rt);
		printf("Case %d:\n", cs);
		for(i = 0; i < q; i++) printf("%d\n", ans[i]);
	}
	return 0;
}