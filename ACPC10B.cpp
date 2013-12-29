/*
USER: zobayer
TASK: ACPC10B
ALGO: ad-hoc
*/

#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

typedef pair< int, int > pii;

const int INF = 0x7f7f7f7f;
vector< int > Va, Vb;

inline int oncycle(int n) {
	return n==1 || n==89 || n==145 || n==42 || n==20 || n==4 || n==16 || n==37 || n==58;
}

inline int sumsq(int n) {
	int d, sum = 0;
	while(n) {
		d = n % 10;
		n /= 10;
		sum += d*d;
	}
	return sum;
}

int dist(int a, int b) {
	int chain[8] = {89, 145, 42, 20, 4, 16, 37, 58}, i, j, ret1, ret2;
	for(i = 0; i < 8; i++) if(chain[i] == a) break;
	for(j = 0; j < 8; j++) if(chain[j] == b) break;
	ret1 = j - i; if(ret1 < 0) ret1 += 8;
	ret2 = i - j; if(ret2 < 0) ret2 += 8;
	return ret1 < ret2 ? ret1 : ret2;
}

int chain(const vector< int > &a, const vector< int > &b) {
	vector< pii > sa;
	vector< int > a1;
	for(int i = 0; i < a.size(); i++) sa.push_back(pii(a[i], i));
	sort(sa.begin(), sa.end());
	for(int i = 0; i < sa.size(); i++) a1.push_back(sa[i].first);
	int ans = INF;
	for(int i = 0; i < b.size(); i++) {
		int k = lower_bound(a1.begin(), a1.end(), b[i]) - a1.begin();
		if(k < a1.size() && a1[k] == b[i]) {
			int j = sa[k].second;
			ans = min(ans, i+j+2);
		}
	}
	if(ans == INF) {
		ans = a.size() + b.size() + dist(a.back(), b.back());
	}
	return ans;
}

int main() {
	int a, b, i, cyclea, cycleb;
	while(scanf("%d %d", &a, &b) == 2 && (a|b)) {
		Va.clear(); Vb.clear();
		for(i = a; ; i = sumsq(i)) {
			Va.push_back(i);
			if(oncycle(i)) break;
		}
		for(i = b; ; i = sumsq(i)) {
			Vb.push_back(i);
			if(oncycle(i)) break;
		}
		cyclea = Va.back() == 1;
		cycleb = Vb.back() == 1;
		if(cyclea != cycleb) printf("%d %d 0\n", a, b);
		else printf("%d %d %d\n", a, b, chain(Va, Vb));
	}
	return 0;
}