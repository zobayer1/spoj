/*
USER: zobayer
TASK: ADV04H
ALGO: sorting, binary search
*/

#include <cstdio>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;

typedef pair< int, int > pii;
typedef pair< string, int > psi;

char buff[1024];

struct Table {
	map< string, int > headers;
	vector< vector< int > > rows;
	vector< vector< pii > > cols;
};

Table tab[2];

void readTables(Table &tab) {
	int n, k, i, j, a;
	string head;
	gets(buff);
	stringstream ss(buff);
	k = 0;
	while(ss >> head) tab.headers.insert(psi(head, k++));
	scanf("%d", &n);
	tab.cols.resize(k);
	tab.rows.resize(n);
	for(i = 0; i < n; i++) {
		for(j = 0; j < k; j++) {
			scanf("%d", &a);
			tab.rows[i].push_back(a);
			tab.cols[j].push_back(pii(a, i));
		}
	}
	for(i = 0; i < k; i++) sort(tab.cols[i].begin(), tab.cols[i].end());
	gets(buff);
}

void processQuery() {
	map< string, int >::iterator it;
	vector< vector< int > > res;
	vector< int > tempc;
	string name1, name2;
	vector< string > qheads;
	vector< pii > qvec;
	size_t i, j, k, l, col0, col1, r[2], q;
	gets(buff);
	for(i = 0; buff[i]; i++) if(buff[i] == ',') buff[i] = ' ';
	stringstream ss(buff);
	ss >> name1;
	while(ss >> name1) {
		qheads.push_back(name1);
		for(i = 0; i < 2; i++) {
			it = tab[i].headers.find(name1);
			if(it != tab[i].headers.end()) {
				qvec.push_back(pii(i, it->second));
				break;
			}
		}
	}
	gets(buff);
	for(i = 0; buff[i]; i++) if(buff[i] == '=') buff[i] = ' ';
	stringstream sj(buff);
	sj >> name1 >> name2;
	sj >> name1 >> name2;
	col0 = tab[0].headers.find(name1)->second;
	col1 = tab[1].headers.find(name2)->second;
	tempc.resize(tab[1].cols[col1].size());
	for(i = 0; i < tab[1].cols[col1].size(); i++) tempc[i] = tab[1].cols[col1][i].first;
	for(i = 0; i < tab[0].cols[col0].size(); i++) {
		j = lower_bound(tempc.begin(), tempc.end(), tab[0].cols[col0][i].first) - tempc.begin();
		k = upper_bound(tempc.begin(), tempc.end(), tab[0].cols[col0][i].first) - tempc.begin();
		r[0] = tab[0].cols[col0][i].second;
		for(l = j; l < k; l++) {
			r[1] = tab[1].cols[col1][l].second;
			vector< int > resrow;
			for(q = 0; q < qvec.size(); q++) {
				resrow.push_back(tab[qvec[q].first].rows[r[qvec[q].first]][qvec[q].second]);
			}
			res.push_back(resrow);
		}
	}
	sort(res.begin(), res.end());
	printf("%s", qheads[0].c_str());
	for(i = 1; i < qheads.size(); i++) printf(" %s", qheads[i].c_str());
	printf("\n");
	for(i = 0; i < res.size(); i++) {
		printf("%d", res[i][0]);
		for(j = 1; j < res[i].size(); j++) {
			printf(" %d", res[i][j]);
		}
		printf("\n");
	}
	printf("\n");
}

int main() {
	//freopen("in.txt", "r", stdin);
	readTables(tab[0]);
	readTables(tab[1]);
	int q;
	scanf("%d", &q);
	gets(buff);
	while(q--) {
		processQuery();
	}
	return 0;
}