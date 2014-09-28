/*
USER: zobayer
TASK: FRMT
ALGO: parsing, simulation
*/

#include <cassert>
#include <cctype>
#include <climits>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
#include <list>
#include <set>
#include <map>
#include <stack>
#include <queue>
#include <algorithm>
#include <iterator>
#include <utility>
using namespace std;
 
template< class T > T _abs(T n) { return (n < 0 ? -n : n); }
template< class T > T _max(T a, T b) { return (!(a < b) ? a : b); }
template< class T > T _min(T a, T b) { return (a < b ? a : b); }
template< class T > T sq(T x) { return x * x; }
 
#define ALL(p) p.begin(),p.end()
#define MP(x, y) make_pair(x, y)
#define SET(p) memset(p, -1, sizeof(p))
#define CLR(p) memset(p, 0, sizeof(p))
#define MEM(p, v) memset(p, v, sizeof(p))
#define CPY(d, s) memcpy(d, s, sizeof(s))
#define READ(f) freopen(f, "r", stdin)
#define WRITE(f) freopen(f, "w", stdout)
#define SZ(c) (int)c.size()
#define PB(x) push_back(x)
#define ff first
#define ss second
#define i64 long long
#define ld long double
#define pii pair< int, int >
#define psi pair< string, int >
 
const double EPS = 1e-9;
const int INF = 0x7f7f7f7f;

const int ILFT = -1;
const int IMID = 0;
const int IRGT = 1;

typedef vector< string > rows;

vector< rows > table;
vector< int > indent;
vector< int > maxlen;

void print_horiz_outer(int total) {
    putchar('@');
    for(int i = 0; i < total; i++) putchar('-');
    putchar('@'); putchar('\n');
}

void print_horiz_inner() {
    putchar('|');
    for(size_t i = 0; i < maxlen.size(); i++) {
	if(i) putchar('+');
	for(int j = 0; j < maxlen[i]; j++) putchar('-');
    }
    putchar('|'); putchar('\n');
}

void printWord(const string &word, int indent, int mxlen) {
    int len, i;
    if(indent == ILFT) {
	len = word.size() + 1;
	putchar(' ');
	printf("%s", word.c_str());
	for(i = len; i < mxlen; i++) putchar(' ');
    }
    else if(indent == IRGT) {
	len = word.size() + 1;
	for(i = 0; i < mxlen - len; i++) putchar(' ');
	printf("%s", word.c_str());
	putchar(' ');
    }
    else {
	len = mxlen - word.size();
	for(i = 0; i < len / 2; i++) putchar(' ');
	printf("%s", word.c_str());
	for(i = len / 2; i < len; i++) putchar(' ');
    }
}

void printRow(int row) {
    for(size_t i = 0; i < table[row].size(); i++) {
	putchar('|');
	printWord(table[row][i], indent[i], maxlen[i]);
    }
    putchar('|'); putchar('\n');
}

void drawTable() {
    for(size_t i = 0; i < table.size(); i++) {
	for(size_t j = 0; j < table[i].size(); j++) {
	    maxlen[j] = _max(maxlen[j], 2 + (int)table[i][j].size());
	}
    }
    int total = 0;
    for(size_t i = 0; i < indent.size(); i++) {
	total += maxlen[i];
    }
    total += indent.size() + 1;
    print_horiz_outer(total - 2);
    printRow(0);
    print_horiz_inner();
    for(size_t i = 1; i < table.size(); i++) printRow(i);
    print_horiz_outer(total - 2);
}

int main() {
    char str[128];
    while(gets(str) && *str != '*') {
	if(*str == '<' || *str == '>' || *str == '=') {
	    if(!table.empty()) {
		drawTable();
	    }
	    table.clear();
	    indent.clear();
	    maxlen.clear();
	    for(int i = 0; str[i]; i++) {
		if(str[i] == '<') indent.PB(ILFT);
		else if(str[i] == '=') indent.PB(IMID);
		else if(str[i] == '>') indent.PB(IRGT);
		maxlen.PB(0);
	    }
	} else {
	    char *ptr = strtok(str, "&");
	    vector< string > V;
	    while(ptr) {
		V.PB(ptr);
		ptr = strtok(0, "&");
	    }
	    table.PB(V);
	}
    }
    if(!table.empty()) {
	drawTable();
    }
    return 0;
}

