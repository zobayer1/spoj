import sys

def main():
    data = sys.stdin.readlines()
    test, cs = int(data[0]), 1
    while cs <= test:
        x, n = [int(a) for a in data[cs].split()]
        cs, sum = cs+1, x
        while n <= x:
            div, mod = divmod(x, n)
            sum, x = sum + div, mod + div
        print(sum)

if __name__=="__main__":
    main()