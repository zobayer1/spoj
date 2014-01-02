/*
USER: zobayer
TASK: POLCONST
ALGO: constructible polygon, math
*/

#include <cstdio>

const int MAX = 1000001;

bool flag[MAX];
int pm[5] = {3, 5, 17, 257, 65537};

void precalc() {
	unsigned temp, i, j;
	for(i = 0; i < 32; i++) {
		for(j = 0, temp = 1; j < 5 && temp < MAX; j++) if(i & (1 << j)) temp *= pm[j];
		if(j == 5) for(j = 0; temp < MAX; j++, temp <<= 1) flag[temp] = 1;
	}
}

int main() {
	int test, n;
	precalc();
	scanf("%d", &test);
	while(test--) {
		scanf("%d", &n);
		printf("%s\n", (flag[n]?"Yes":"No"));
	}
	return 0;
}
