/*
USER: zobayer
TASK: ACPC11D
ALGO: bellman ford
*/
#include <string>
#include <map>
#include <utility>
#include <cstdio>
#include <cstring>
using namespace std;

const int INF = 0x3f3f3f3f;
enum {Right, Left, Back, Front, Top, Bottom};

map< string, int > M;
map< string, int >::iterator it;
int k, dir[24][4], R, C;
string face[24];
char grid[10][11], facestr[7];
int d[10][10][24];
int dr[] = {0, 0, -1, 1};
int dc[] = {1, -1, 0, 0};
bool target[24];

inline string toRight(string s) {
	char tmp = s[Bottom];
	s[Bottom] = s[Right];
	s[Right] = s[Top];
	s[Top] = s[Left];
	s[Left] = tmp;
	return s;
}

inline string toBack(string s) {
	char tmp = s[Bottom];
	s[Bottom] = s[Back];
	s[Back] = s[Top];
	s[Top] = s[Front];
	s[Front] = tmp;
	return s;
}

int roll(string s) {
	int id, p, q;
	it = M.find(s);
	if(it == M.end()) {
		M.insert(make_pair(s, id = k++));
		face[id] = s;
		p = roll(toRight(s));
		q = roll(toBack(s));
		dir[id][Right] = p, dir[p][Left] = id;
		dir[id][Back] = q, dir[q][Front] = id;
	}
	else id = it->second;
	return id;
}

bool bellman(int st, int en) {
	int i, r, c, k, l, n = R * C * 24, r1, c1, w, gl, gr;
	bool changed = true;
	for(r = 0; r < R; r++) for(c = 0; c < C; c++) for(k = 0; k < 24; k++) d[r][c][k] = -INF;
	d[st][en][0] = 0;
	for(i = 0; i < n && changed; i++) {
		changed = false;
		for(k = 0; k < 24; k++) target[k] = 0;
		for(r = 0; r < R; r++) {
			for(c = 0; c < C; c++) {
				if(grid[r][c] != '.' && grid[r][c] != 'T') {
					for(k = 0; k < 24; k++) {
						if(d[r][c][k] > -INF) {
							for(l = 0; l < 4; l++) {
								r1 = r + dr[l], c1 = c + dc[l];
								if(0 <= r1 && r1 < R && 0 <= c1 && c1 < C && grid[r1][c1] != '.' && grid[r1][c1] != 'S') {
									if(grid[r1][c1] == 'T') w = 0;
									else {
										gl = grid[r1][c1]-48, gr = facestr[face[dir[k][l]][Bottom]-49]-48;
										if(gl == gr) w = gl + gr;
										else w = -(gl + gr);
									}
									if(d[r1][c1][dir[k][l]] < d[r][c][k] + w) {
										d[r1][c1][dir[k][l]] = d[r][c][k] + w;
										changed = true;
										if(grid[r1][c1] == 'T') target[dir[k][l]] = 1;
									}
								}
							}
						}
					}
				}
			}
		}
	}
	for(k = 0; k < 24; k++) if(target[k]) return true;
	return false;
}

void getpos(int &r, int &c, char ch) {
	for(int i = 0; i < R; i++) {
		for(int j = 0; j < C; j++) {
			if(grid[i][j] == ch) {
				r = i, c = j;
				return;
			}
		}
	}
}

int main() {
	int i, j, test, ans, p, q;
	bool ret;
	roll("123456");
	//freopen("in.txt", "r", stdin);
	scanf("%d", &test);
	while(test--) {
		scanf("%d %d", &R, &C);
		scanf("%s", facestr);
		for(i = 0; i < R; i++) scanf("%s", grid[i]);
		getpos(i, j, 'S');
		ret = bellman(i, j);
		if(ret) printf("Infinity\n");
		else {
			ans = -INF;
			getpos(p, q, 'T');
			for(i = 0; i < 24; i++) if(ans < d[p][q][i]) ans = d[p][q][i];
			if(ans == -INF) printf("Impossible\n");
			else printf("%d\n", ans);
		}
	}
	return 0;
}