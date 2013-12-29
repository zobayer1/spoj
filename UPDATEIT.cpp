/*
USER: zobayer
TASK: UPDATEIT
ALGO: cumulative sum
*/

#include <cstdio>
#include <cstring>

typedef long long i64;

const int MAX = 10001;

i64 sum[MAX];

int main() {
    int test, n, a, b, u, v, q;
    scanf("%d", &test);
    while(test--) {
        scanf("%d %d", &n, &u);
        memset(sum, 0, sizeof(i64) * (n+1));
        while(u--) {
            scanf("%d %d %d", &a, &b, &v);
            sum[a+1] += v;
            sum[b+2] -= v;
        }
        for(a = 1; a <= n; a++) sum[a] += sum[a-1];
        scanf("%d", &q);
        while(q--) {
            scanf("%d", &a);
            printf("%lld\n", sum[a+1]);
        }
    }
    return 0;
}
