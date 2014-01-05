/*
USER: zobayer
TASK: AKVISM01
ALGO: math
*/

#include <cstdio>

int main() {
    int test, a, b, n;
    scanf("%d", &test);
    while(test--) {
        scanf("%d %d %d", &a, &b, &n);
        printf("%lld\n", (long long)n * (2 * a + (n - 1) * (b - a)) / 2);
    }
    return 0;
}
