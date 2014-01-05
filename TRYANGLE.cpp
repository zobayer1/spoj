/*
USER: zobayer
TASK: TRYANGLE
ALGO: math
*/

#include <cstdio>

int main() {
    int test, cs, n;
    scanf("%d", &test);
    for(cs = 1; cs <= test; cs++) {
        scanf("%d", &n);
        printf("Case %d: %lld\n", cs, (long long)n*(n-1)*(n-2) / 6);
    }
    return 0;
}
