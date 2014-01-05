l=[0]*25
l[0]=1
l[1]=3
for i in range(2,25):
	l[i]=2*l[i-1]+l[i-2]
print(l[input()])