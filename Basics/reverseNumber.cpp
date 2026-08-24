#include <bits/stdc++.h>
using namespace std;

int main() {
    
    int num = 123;
    int ans = 0;
    
    while(num>0){

        int digit = num%10;
        num = num/10;
        ans = ans*10+digit;
    }

    cout<<ans;

    return 0;
}