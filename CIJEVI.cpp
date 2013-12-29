/*
USER: zobayer
TASK: CIJEVI
ALGO: ad-hoc
*/

#include <cstdio>

char grid[25][26];
int R, C;

char mustPlace(int r, int c) {
	bool up = (r-1 >= 0 && (grid[r-1][c] == '|' || grid[r-1][c] == '+' || grid[r-1][c] == '1' || grid[r-1][c] == '4'));
	bool rt = (c+1 < C && (grid[r][c+1] == '-' || grid[r][c+1] == '+' || grid[r][c+1] == '3' || grid[r][c+1] == '4'));
	bool dn = (r+1 < R && (grid[r+1][c] == '|' || grid[r+1][c] == '+' || grid[r+1][c] == '2' || grid[r+1][c] == '3'));
	bool lt = (c-1 >= 0 && (grid[r][c-1] == '-' || grid[r][c-1] == '+' || grid[r][c-1] == '1' || grid[r][c-1] == '2'));
	if(up & dn & rt & lt) return '+';
	if(up & dn) return '|';
	if(lt & rt) return '-';
	if(rt & dn) return '1';
	if(up & rt) return '2';
	if(up & lt) return '3';
	if(lt & dn) return '4';
	return 0;
}

char check(int &r, int &c) {
	int i, j;
	char ret;
	for(i = 0; i < R; i++) {
		for(j = 0; j < C; j++) {
			if(grid[i][j] == '.') {
				ret = mustPlace(i, j);
				if(ret) {
					r = i, c = j;
					return ret;
				}
			}
		}
	}
	return 0;
}

int main() {
	int i, r, c, t;
	scanf("%d %d", &R, &C);
	for(i = 0; i < R; i++) scanf("%s", grid[i]);
	t = check(r, c);
	printf("%d %d %c\n", r+1, c+1, t);
	return 0;
} 
