num = 123
ans = 0

while num>0:
    digit = num%10
    num = num//10
    ans = ans*10 + digit

print(ans)