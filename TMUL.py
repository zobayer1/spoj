"""
USER: zobayer
TASK: TMUL
ALGO: ad-hoc, big intiger
"""
t=input()
for i in range(0,t):
        s=raw_input()
        str=s.split(' ')
        b=int(str[0])
        c=int(str[1])
        a=int(b*c)
        print(a)