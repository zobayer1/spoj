/*
USER: zobayer
TASK: TSORT
ALGO: sorting
*/

#include <cstdio>

const int SZ = 8388608;
const int MAX = 1000001;

char buff[SZ], *p = buff;
int cnt[MAX];

#define readint(n) while(*p<48)p++;for(n=0;*p>47;n=n*10+*p++-48)

int main() {
    //freopen("in.txt", "r", stdin);
    fread(buff, 1, SZ, stdin);
    int n, a, m = 0, i;
    readint(n);
    while(n--) {
        readint(a);
        if(a > m) m = a;
        cnt[a]++;
    }
    for(i = 0; i <= m; i++) while(cnt[i]--) printf("%d\n", i);
    return 0;
}
