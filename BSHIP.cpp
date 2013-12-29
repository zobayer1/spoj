/*
USER: zobayer
TASK: BSHIP
ALGO: ad-hoc
*/
#include <cstdio>

int main() {
	int hhi, hlo, vhi, vlo;
	static int i, j, R, C, S;
	long long sum;
	char grid[2001];
	scanf("%d %d %d", &R, &C, &S);
	gets(grid);
	for(sum = i = 0; i < R; i++) {
		gets(grid);
		for(j = 0; j < C; j++) {
			if(grid[j] == 'X') {
				hhi = (C < j+S) ? C-1 : j+S-1;
				hlo = (1 < S-j) ? 0 : j-S+1;
				vhi = (R < i+S) ? R-1 : i + S-1;
				vlo = (1 < S-i) ? 0 : i-S+1;
				sum += (vhi-vlo-S+2)*(hhi-hlo-S+2);
			}
		}
	}
	printf("%.6lf\n", (double) sum / (R-S+1) / (C-S+1));
	return 0;
}
