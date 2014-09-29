/*
USER: zobayer
TASK: WORDCNT2
ALGO: trie, prefix tree
NOTE: Own problem, submitted to test time limit.
*/

#include <cstdio>
#include <cstring>
#include <cassert>
#include <stack>
#include <algorithm>
#include <ctime>
using namespace std;

const int ALP = 26;
const int MAX = 100000;
const int LEN = 10;

class TimeTracker {
	clock_t start, end;
public:
	TimeTracker() {
		start = clock();
	}
	~TimeTracker() {
		end = clock();
		fprintf(stderr, "%.3lf s\n", (double)(end - start) / CLOCKS_PER_SEC);
	}
};

struct Node {
    int next[ALP];
    int cnt, mxcnt;
} NodeBuffer[2*MAX];

int bufferPtr;
char words[MAX][LEN];

void insert(char *str) {
    int i, k, ptr = 0;
    stack< int > S;
    for(i = 0; str[i]; i++) {
        k = str[i] - 'a';
        S.push(ptr);
        if(!NodeBuffer[ptr].next[k]) {
            NodeBuffer[ptr].next[k] = bufferPtr;
            memset(&NodeBuffer[bufferPtr], 0, sizeof(Node));
            bufferPtr++;
            assert(bufferPtr <= MAX * LEN);
        }
        ptr = NodeBuffer[ptr].next[k];
    }
    S.push(ptr);
    NodeBuffer[ptr].cnt++;
    while(!S.empty()) {
        ptr = S.top();
        S.pop();
        NodeBuffer[ptr].mxcnt = NodeBuffer[ptr].cnt;
        for(i = 0; i < ALP; i++) {
            k = NodeBuffer[ptr].next[i];
            if(k) NodeBuffer[ptr].mxcnt = max(NodeBuffer[ptr].mxcnt, NodeBuffer[k].mxcnt);
        }
    }
}

void remove(char *str) {
    int i, k, ptr = 0;
    stack< int > S;
    for(i = 0; str[i]; i++) {
        k = str[i] - 'a';
        S.push(ptr);
        if(!NodeBuffer[ptr].next[k]) return;
        ptr = NodeBuffer[ptr].next[k];
    }
    S.push(ptr);
    if(NodeBuffer[ptr].cnt < 0) return;
    NodeBuffer[ptr].cnt--;
    while(!S.empty()) {
        ptr = S.top();
        S.pop();
        NodeBuffer[ptr].mxcnt = NodeBuffer[ptr].cnt;
        for(i = 0; i < ALP; i++) {
            k = NodeBuffer[ptr].next[i];
            if(k) NodeBuffer[ptr].mxcnt = max(NodeBuffer[ptr].mxcnt, NodeBuffer[k].mxcnt);
        }
    }
}

void printFreqWord() {
    int i, k, ptr = 0;
    while(NodeBuffer[ptr].cnt < NodeBuffer[ptr].mxcnt) {
        for(i = 0; i < ALP; i++) {
            k = NodeBuffer[ptr].next[i];
            if(k && NodeBuffer[ptr].mxcnt == NodeBuffer[k].mxcnt) {
                ptr = k;
                putchar(i + 'a');
                break;
            }
        }
    }
}

int main() {
    TimeTracker tm;
    int test, cs, n, k, i;
    //freopen("cuet2.in", "r", stdin);
    //freopen("cuet2.out", "w", stdout);
    scanf("%d", &test);
    for(cs = 1; cs <= test; cs++) {
        printf("Case %d:\n", cs);
        scanf("%d %d", &n, &k);
        assert(1 <= k && k <= n && n <= 100000);
        memset(&NodeBuffer[0], 0, sizeof(NodeBuffer));
        bufferPtr = 1;
        for(i = 0; i < n; i++) {
            scanf("%s", words[i]);
            assert(strlen(words[i]) <= 8);
            if(i >= k) remove(words[i-k]);
            insert(words[i]);
            printFreqWord();
            printf(" %d\n", NodeBuffer[0].mxcnt);
        }
    }
    return 0;
}

