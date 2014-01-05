/*
USER: zobayer
TASK: UCV2013A
ALGO: math
*/

#include <cstdio>

typedef long long i64;

const i64 MOD = 1000000007;

class Euclid {
public:
    i64 x, y, d;
    Euclid() {}
    Euclid(i64 _x, i64 _y, i64 _d) : x(_x), y(_y), d(_d) {}
};

Euclid egcd(i64 a, i64 b) {
    if(!b) return Euclid(1, 0, a);
    Euclid r = egcd(b, a % b);
    return Euclid(r.y, r.x - a / b * r.y, r.d);
}

i64 modinv(i64 a, i64 n) {
    Euclid t = egcd(a, n);
    if(t.d > 1) return 0;
    i64 r = t.x % n;
    return (r < 0 ? r + n : r);
}

i64 px(i64 n, int p) {
    i64 res = 1;
    while(p > 0) {
        if(p & 1) {
            res *= n; if(res >= MOD) res %= MOD;
        }
        n *= n; if(n >= MOD) n %= MOD;
        p >>= 1;
    }
    return res;
}

int main() {
    i64 N, L;
    while(scanf("%lld %lld", &N, &L) == 2 && (N | L)) {
        if(N == 1) {
            printf("%lld\n", L);
            continue;
        }
        i64 ans = px(N, L) - 1;
        if(ans < 0) ans += MOD;
        ans *= N; if(ans >= MOD) ans %= MOD;
        ans *= modinv(N-1, MOD); if(ans >= MOD) ans %= MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
