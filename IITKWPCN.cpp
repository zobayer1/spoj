/*
USER: zobayer
TASK: IITKWPCN
ALGO: math, probability
*/

#include <cstdio>

int main() {
    int test, b, w;
    scanf("%d", &test);
    while(test--) {
        scanf("%d %d", &w, &b);
        if(b & 1) printf("1.000000\n");
        else printf("0.000000\n");
    }
    return 0;
}
