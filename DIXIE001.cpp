/*
USER: zobayer
TASK: DIXIE001
ALGO: ad-hoc, sorting
*/

#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

typedef pair< int, int > pii;

int cnt[128], fmap[128], srt[128];

int main() {
	int i, sz, n;
	char str[16], ch;
	vector< pair< int, int > > V;
	vector< char > doc;
	//freopen("in.txt", "r", stdin);
	gets(str);
	while((ch = getchar()) != EOF) {
		cnt[ch]++;
		doc.push_back(ch);
	}
	sz = doc.size();
	for(i = 0; i < 128; i++) {
		if(cnt[i]) V.push_back(pii(cnt[i], i));
	}
	n = V.size();
	sort(V.begin(), V.end());
	for(i = 0; i < n; i++) {
		fmap[V[i].second] = V[n-i-1].second;
	}
	for(i = 0; i < sz; i++) {
		putchar(fmap[doc[i]]);
	}
	return 0;
}