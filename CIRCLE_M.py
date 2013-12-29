# USER: zobayer
# TASK: CIRCLE_M
# ALGO: math, algebra

import sys
from decimal import *

def main():
    getcontext().prec = 80
    getcontext().rounding = ROUND_DOWN
    test = int(sys.stdin.readline())
    for cs in range(test):
        r1,r2,r3 = [Decimal(x) for x in sys.stdin.readline().split()]
        rsum = r1+r2+r3
        rmul = r1*r2*r3
        rpre = r1*r2 + r2*r3 + r3*r1
        res = str(rmul / (rpre + Decimal(2.0) * rsum.sqrt() * rmul.sqrt()))
        try:
        	cnt = len(res) - res.index('.') + 1
        	if cnt > 0:
        		for x in range(cnt):
        			res += '0'
        except:
        	cnt = 50
        	res += '.'
        	for x in range(cnt):
        		res += '0'
        print(res[:res.index('.') + 51])

if __name__=="__main__":
    main()
