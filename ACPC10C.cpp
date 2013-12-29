/*
USER: zobayer
TASK: ACPC10C
ALGO: expression evaluation
*/

#include <cstdio>
#include <cstring>

const int MAX = 32768;

char buff[MAX];

int go(int st, int &en, int depth) {
	if(buff[st] == 'T' || buff[st] == 'F') {
		en = st;
		return buff[st] == 'T';
	}
	int ret = depth, i, n;
	for(i = st + 1; buff[i] != ')'; i++) {
		if(depth) ret &= go(i, n, depth^1);
		else ret |= go(i, n, depth^1);
		i = n;
	}
	en = i;
	return ret;
}

int main() {
	int depth, mxdepth, i, res, cs = 1;
	while(gets(buff) && strcmp("()", buff)) {
		depth = mxdepth = 0;
		for(i = 0; buff[i]; i++) {
			if(buff[i] == '(') {
				depth++;
				if(depth > mxdepth) mxdepth = depth;
			}
			else if(buff[i] == ')') depth--;
		}
		res = go(0, i, mxdepth & 1);
		printf("%d. %s\n", cs++, (res ? "true" : "false"));
	}
	return 0;
}