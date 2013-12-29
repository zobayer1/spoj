/*
USER: zobayer
TASK: ACMAKER
ALGO: dynamic programming
*/

#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cctype>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <algorithm>
using namespace std;

int dp[150][150][150], fl[150][150][150], cs;
map< string, int > M;
vector< string > V;
string abbr;

int solve(int idxa, int idxw, int pos) {
	if(idxa == abbr.size()) return idxw == V.size()-1;
	if(idxw == V.size()) return 0;
	if(fl[idxa][idxw][pos] == cs) return dp[idxa][idxw][pos];
	int &ret = dp[idxa][idxw][pos], i;
	fl[idxa][idxw][pos] = cs; ret = 0;
	for(i = pos; i < V[idxw].size(); i++) {
		if(abbr[idxa] == V[idxw][i]) ret += solve(idxa+1, idxw, i+1);
	}
	if(pos) ret += solve(idxa, idxw+1, 0);
	return ret;
}

int main() {
	int insig, i, ret;
	char buff[192];
	string s;
	//freopen("in.txt", "r", stdin);
	cs = 1;
	while(scanf("%d", &insig)==1 && insig) {
		gets(buff);
		M.clear();
		for(i = 0; i < insig; i++) {
			gets(buff);
			M[buff] = i+1;
		}
		while(gets(buff)) {
			if(!strcmp(buff, "LAST CASE")) break;
			stringstream ss(buff);
			ss >> abbr;
			V.clear();
			while(ss >> s) {
				if(M.find(s) == M.end()) {
					for(i = 0; i < s.size(); i++) s[i] = toupper(s[i]);
					V.push_back(s);
				}
			}
			ret = solve(0, 0, 0);
			if(!ret) printf("%s is not a valid abbreviation\n", abbr.c_str());
			else printf("%s can be formed in %d ways\n", abbr.c_str(), ret);
			cs++;
		}
	}
	return 0;
}