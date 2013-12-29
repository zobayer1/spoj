/*
USER: zobayer
TASK: BWIDOW
ALGO: ad-hoc
*/

#include <cstdio>
#include <algorithm>
using namespace std;

const int MAX = 1000;

int r[MAX], R[MAX];

int main() {
    int test, n, i, mxi, Mxi;
    scanf("%d", &test);
    while(test--) {
        scanf("%d", &n);
        for(i = 0; i < n; i++) scanf("%d %d", &r[i], &R[i]);
        mxi = max_element(r, r + n) - r;
        R[mxi] = 0;
        Mxi = max_element(R, R + n) - R;
        if(r[mxi] > R[Mxi]) printf("%d\n", mxi+1);
        else printf("-1\n");
    }
    return 0;
}
