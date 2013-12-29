/*
USER: zobayer
TASK: ACPC10H
ALGO: simulation
*/

#include <cstdio>
#include <cstring>

int idx[32], pos[32], len[32], fidx[32], n;

void moveith(int x) {
	int p = pos[x], q = (p + x + 1) % n, i, j, tmp[32];
	for(i = j = 0; i < n && j < n; i++, j++) {
		if(i == q) i++;
		if(j == p) j++;
		tmp[i] = idx[j];
		pos[idx[j]] = i;
	}
	tmp[q] = x;
	pos[x] = q;
	memcpy(idx, tmp, sizeof(int) * n);
}

void findlen(int x) {
	int i, j;
	for(i = idx[x], j = 1; i != x; i = idx[i], j++);
	for(i = idx[x], len[x] = j; i != x; len[i] = j, i = idx[i]);
}

int main() {
	int tm, cs = 1, i, j, k, full, extra;
	char str[32], res[32];
	while(scanf("%d", &tm) == 1 && tm) {
		scanf("%s", str);
		n = strlen(str);
		for(i = 0; i < n; i++) idx[i] = pos[i] = i;
		for(i = 0; i < n; i++) moveith(i);
		memset(len, 0, sizeof(int)*n);
		for(i = 0; i < n; i++) if(!len[i]) findlen(i);
		full = tm / n;
		for(i = 0; i < n; i++) {
			k = full % len[i];
			for(j = i; k--; j = idx[j]);
			fidx[i] = j;
		}
		extra = tm % n;
		for(i = 0; i < n; i++) idx[i] = pos[i] = i;
		for(i = 0; i < extra; i++) moveith(i);
		for(i = 0; i < n; i++) res[i] = str[fidx[i]];
		memcpy(str, res, sizeof(char)*n);
		for(i = 0; i < n; i++) res[i] = str[idx[i]];
		res[n] = 0;
		printf("%d. %s\n", cs++, res);
	}
	return 0;
}