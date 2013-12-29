/*
USER: zobayer
TASK: ARDA1
ALGO: hashing, kmp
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
#define ALL(p) p.begin(),p.end()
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

typedef unsigned int u32;
typedef long long i64;
typedef long double ld;
typedef pair< int, int > pii;
typedef pair< string, int > psi;

const double EPS = 1e-9;
const int INF = 0x7f7f7f7f;

const u32 EXP = 29;

inline u32 modExp(int p) {
	u32 r = 1, b = EXP;
	while(p > 0) {
		if(p & 1) r *= b;
		b *= b;
		p >>= 1;
	}
	return r;
}

inline u32 getInitialHash(char *str, int len) {
	u32 ret = 0;
	for(int i = 0; i < len; i++) ret = ret * EXP + (u32)str[i];
	return ret;
}

inline u32 rollingHash(u32 lastHash, u32 newItem, u32 remItem, u32 remWeight) {
	return lastHash * EXP + newItem - remWeight * remItem;
}

char grid[300][301];
char buff[2000][2001];

u32 pat[300];
int overlap[301];
u32 buffhash[2000][2000];

void computeOverlap(int plen) {
    overlap[0] = -1;
    for(int i=0; i < plen; i++) {
        overlap[i+1] = overlap[i] + 1;
        while(overlap[i+1] > 0 && pat[i] != pat[overlap[i+1]-1]) {
            overlap[i+1] = overlap[overlap[i+1]-1] + 1;
        }
    }
}

vector< pii > V;

void kmpMatcher(int n, int m, int c) {
    for(int i = 0, j = 0; i < m; i++) {
        while(true) {
            if(buffhash[i][c] == pat[j]) {
                j++;
                if(j == n) {
                    V.push_back(pii(i-n+1, c));
                    j = overlap[j];
                }
                break;
            }
            else if(j == 0) break;
            else j = overlap[j];
        }
    }
}

int main() {
	//READ("hash.in");
	//WRITE("out.txt");
	int n1, n2, m1, m2, i, j;
	u32 wp;
	scanf("%d %d", &n1, &n2);
	for(i = 0; i < n1; i++) {
		scanf("%s", grid[i]);
		pat[i] = getInitialHash(grid[i], n2);
	}
	wp = modExp(n2);
	scanf("%d %d", &m1, &m2);
	for(i = 0; i < m1; i++) {
		scanf("%s", buff[i]);
		buffhash[i][0] = getInitialHash(buff[i], n2);
		for(j = 1; j <= m2 - n2; j++) {
			buffhash[i][j] = rollingHash(buffhash[i][j - 1], buff[i][j + n2 - 1], buff[i][j - 1], wp);
		}
	}
	computeOverlap(n1);
	for(i = 0; i <= m2-n2; i++) {
		kmpMatcher(n1, m1, i);
	}
	if(V.empty()) puts("NO MATCH FOUND...");
	else {
		sort(ALL(V));
		for(i = 0; i < SZ(V); i++) printf("(%d,%d)\n", V[i].ff+1, V[i].ss+1);
	}
	return 0;
}
