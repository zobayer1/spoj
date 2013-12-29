/*
USER: zobayer
TASK: HC12
ALGO: math
*/

#include <cstdio>
#include <algorithm>
using namespace std;

typedef long long i64;
     
const i64 MOD = 1000000007;
const int MAX = 10009;
     
i64 a[MAX];
i64 fact[MAX];
     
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
    i64 r = t.x % n;
    return (r < 0 ? r + n : r);
}
     
int main() {
    //freopen("card_game.txt", "r", stdin);
    //freopen("card_game.out", "w", stdout);
    int test, cs, n, k, i;
    i64 sum, num, deno;
    for(fact[0] = i = 1; i < MAX; i++) fact[i] = (fact[i-1] * i) % MOD;
    scanf("%d", &test);
    for(cs = 1; cs <= test; cs++) {
		scanf("%d %d", &n, &k);
		for(i = 0; i < n; i++) scanf("%I64d", &a[i]);
		sort(a, a + n);
		for(sum = 0, num = deno = fact[k-1], i = k-1; i < n;) {
			sum = (sum + (((a[i] * num) % MOD) * modinv(deno, MOD)) % MOD) % MOD;
			i++; num = (num * i) % MOD; deno = (deno * (i-k+1)) % MOD;
		}
		printf("Case #%d: %I64d\n", cs, sum);
    }
    return 0;
}