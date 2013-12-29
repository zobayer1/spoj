/*
USER: zobayer
TASK: GEORGE
ALGO: dijkstra
*/

#include <cassert>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
#include <list>
#include <set>
#include <map>
#include <stack>
#include <queue>
#include <algorithm>
#include <iterator>
#include <utility>
using namespace std;

template< class T > T _abs(T n) { return (n < 0 ? -n : n); }
template< class T > T _max(T a, T b) { return (!(a < b) ? a : b); }
template< class T > T _min(T a, T b) { return (a < b ? a : b); }
template< class T > T sq(T x) { return x * x; }

#define MP(x, y) make_pair(x, y)
#define SET(p) memset(p, -1, sizeof(p))
#define CLR(p) memset(p, 0, sizeof(p))
#define MEM(p, v) memset(p, v, sizeof(p))
#define CPY(d, s) memcpy(d, s, sizeof(s))
#define READ(f) freopen(f, "r", stdin)
#define WRITE(f) freopen(f, "w", stdout)
#define SZ(c) (int)c.size()
#define PB(x) push_back(x)
#define ff first
#define ss second
#define i64 long long
#define ld long double
#define pii pair< int, int >
#define psi pair< string, int >

const double EPS = 1e-9;
const int INF = 0x3f3f3f3f;
const int MAX = 1024;

vector< int > george;

struct Edge {
	int to, cost, prev;
	vector< pii > block;
};

vector< Edge > graph;
int ptr[MAX], d[MAX];

void addEdge(int u, int v, int w) {
	Edge eF, eR;
	eF.to = v, eF.cost = w, eF.prev = ptr[u], ptr[u] = SZ(graph);
	graph.PB(eF);
	eR.to = u, eR.cost = w, eR.prev = ptr[v], ptr[v] = SZ(graph);
	graph.PB(eR);
}

void traverseGeorge() {
	int u, v, w = 0, i, j;
	for(i = 0; i+1 < SZ(george); i++) {
		u = george[i];
		v = george[i+1];
		for(j = ptr[u]; j > -1; j = graph[j].prev) {
			if(graph[j].to == v) {
				graph[j].block.PB(pii(w, w + graph[j].cost - 1));
				graph[j^1].block.PB(pii(w, w + graph[j].cost - 1));
				//printf("Blocking %d->%d for [%d, %d]\n", u, v, graph[j].block.back().ff, graph[j].block.back().ss);
				w += graph[j].cost;
				break;
			}
		}
	}
}

int dijkstra(int s, int e, int k) {
	int i, j, u, v, w;
	priority_queue< pii, vector< pii >, greater< pii > > Q;
	MEM(d, 0x3f);
	d[s] = k;
	Q.push(pii(k, s));
	while(!Q.empty()) {
		u = Q.top().ss;
		w = Q.top().ff;
		//printf("node: %d time: %d\n", u, w);
		Q.pop();
		if(u == e) return w;
		if(d[u] < w) continue;
		for(j = ptr[u]; j > -1; j = graph[j].prev) {
			v = graph[j].to; w = d[u];
			for(i = 0; i < SZ(graph[j].block); i++) {
				if(w < graph[j].block[i].ff) break;
				else if(w >= graph[j].block[i].ff && w <= graph[j].block[i].ss) {
					w = graph[j].block[i].ss + 1;
				}
			}
			//printf("%d->%d time: %d\n", u, v, w);
			if(d[v] > w + graph[j].cost) {
				d[v] = w + graph[j].cost;
				Q.push(pii(d[v], v));
			}
		}
	}
	return -1;
}

int main() {
	//READ("in1.txt");
	//WRITE("out.txt");
	int n, e, a, b, k, g, i, u, v, w;
	scanf("%d %d", &n, &e);
	scanf("%d %d %d %d", &a, &b, &k, &g);
	for(i = 0; i < g; i++) {
		scanf("%d", &u);
		george.PB(u);
	}
	
	SET(ptr);
	for(i = 0; i < e; i++) {
		scanf("%d %d %d", &u, &v, &w);
		addEdge(u, v, w);
	}
	traverseGeorge();
	printf("%d\n", dijkstra(a, b, k) - k);
	return 0;
}

