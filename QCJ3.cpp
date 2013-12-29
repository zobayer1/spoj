/*
USER: zobayer
TASK: QCJ3
ALGO: game, nim
*/
#include <cstdio>

int main() {
	int test, n, i, s, c;
	char res[2][16] = {"Tom Wins", "Hanks Wins"};
	scanf("%d", &test);
	while(test--) {
		scanf("%d", &n);
		for(i = s = 0; i < n; i++) {
			scanf("%d", &c);
			if(c & 1) s ^= (i+1);
		}
		puts(res[s==0]);
	}
	return 0;
}