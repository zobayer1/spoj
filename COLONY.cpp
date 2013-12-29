/*
USER: zobayer
TASK: COLONY
ALGO: recursion
*/

#include <cstdio>

typedef long long i64;

int get(i64 y, i64 p) {
    return !y? 0 : get(y - 1, p >> 1) ^ (!(p & 1));
}

int main() {
    i64 y, p;
    scanf("%lld %lld", &y, &p);
    printf("%s\n", (get(y, p) ? "blue" : "red"));
    return 0;
}
