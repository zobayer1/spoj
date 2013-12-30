/*
USER: zobayer
TASK: PRIMIT
ALGO: disjoint set
*/

#define _CRT_SECURE_NO_WARNINGS

#include <cstdio>

const int MAX = 1001;

int out[MAX], in[MAX], root[MAX], vis[MAX], pvis[MAX], stn[MAX];

template< class T > T abs(T a) { return a < 0 ? -a : a; }
template< class T > T max(T a, T b) { return a < b ? b : a; }

int find(int u) {
	if(u != root[u]) root[u] = find(root[u]);
	return root[u];
}

int main() {
	int test, i, n, u, v, pu, pv, ans;
	//freopen("in.txt", "r", stdin);
	scanf("%d", &test);
	while(test--) {
		scanf("%d", &n);
		for(i = 1; i < MAX; i++) {
			root[i] = i;
			pvis[i] = vis[i] = stn[i] = 0;
			in[i] = out[i] = 0;
		}
		for(i = 0; i < n; i++) {
			scanf("%d %d", &u, &v);
			out[u]++; in[v]++;
			pu = find(u), pv = find(v);
			if(pu != pv) root[pu] = root[pv];
			vis[u] = vis[v] = 1;
		}
		for(i = 1; i < MAX; i++) if(vis[i]) {
			pu = find(i);
			pvis[pu] = 1;
			stn[pu] += abs(in[i] - out[i]);
		}
		for(i = 1, ans = 0; i < MAX; i++) if(pvis[i]) {
			ans += max(stn[i] >> 1, 1);
		}
		printf("%d\n", ans + n);
	}
	return 0;
}