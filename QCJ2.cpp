/*
USER: zobayer
TASK: QCJ2
ALGO: math, catalan numbers
*/
#include <cstdio>

const int MOD = 761238923;

int ncr[201][201];

void calc() {
	int n, k, i;
	for(ncr[0][0] = n = 1; n <= 200; n++) {
		for(ncr[n][0] = k = 1, i = n >> 1; k <= i; k++) {
			ncr[n][k] = ncr[n-1][k-1] + ncr[n-1][k];
			if(ncr[n][k] >= MOD) ncr[n][k] -= MOD;
		}
		for(; k <= n; k++) ncr[n][k] = ncr[n][n-k];
	}
}

int main() {
	int n, cn;
	calc();
	while(scanf("%d", &n) == 1 && n) {
		cn = ncr[n<<1][n] - ncr[n<<1][n+1];
		if(cn >= MOD) cn -= MOD;
		if(cn < 0) cn += MOD;
		printf("%d\n", cn);
	}
	return 0;
}