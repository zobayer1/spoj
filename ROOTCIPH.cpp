/*
USER: zobayer
TASK: ROOTCIPH
ALGO: ad hoc
*/

#include <cstdio>

int main() {
    int test;
    long long a, b, c;
    scanf("%d", &test);
    while(test--) {
        scanf("%lld %lld %lld", &a, &b, &c);
        printf("%lld\n", a*a - 2ll*b);
    }
    return 0;
}
