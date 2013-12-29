/*
USER: zobayer
TASK: ELCS
ALGO: hashing
*/
#include <cstdio>
#include <algorithm>
using namespace std;

typedef unsigned int u32;

const int MAXN = 1 << 19;
const int BUFF = 2097152;
const int NSTR = 100000;

char buff[BUFF], *p = buff, str[MAXN];
int idx[NSTR], len[NSTR];
u32 hash[MAXN], hv;

#define readint(n) while(*p<48)p++;for(n=0;*p>47;n=n*10+*p++-48)
#define readstr(s,l) while(*p<97)p++;while(*p>96)s[l++]=*p++

int lcp(int i, int j) {
	int ix, stp, st = 0, en = min(len[i], len[j]), cnt = en - st;
	while(cnt > 0) {
		stp = cnt >> 1; ix = st + stp;
		if(hash[idx[i]+ix] == hash[idx[j]+ix]) st = ++ix, cnt -= stp+1;
		else cnt = stp;
	}
	return st;
}

int main() {
	int s, i, j, q, n;
	//freopen("in.txt", "r", stdin);
	fread(buff, 1, BUFF-1, stdin);
	readint(s);
	for(i = n = 0; i < s; i++) {
		idx[i] = n;
		readstr(str,n);
		len[i] = n - idx[i];
		for(j = idx[i], hv = 0; j < n; j++) {
			hv = ((hv << 5) + hv) ^ (u32)str[j];
			hash[j] = hv;
		}
	}
	readint(q);
	while(q--) {
		readint(i); readint(j);
		printf("%d\n", lcp(i, j));
	}
	return 0;
}
