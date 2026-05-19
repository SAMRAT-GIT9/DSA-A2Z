#include<iostream>
#include<cmath>
#include<vector>
using namespace std;

int countDigits(int n){
    if(n == 0) return 1;
    int digits=0;
    while(n>0){
        digits++;
        n=n/10;
    }
    return digits;
}

int countDigits2(int n){
    if(n == 0) return 1;
    return (int)(log10(n)+1);
}

int reverseNo(int n){
    int revNo=0;
    while(n>0){
        int dig=n%10;
        n=n/10;
        revNo=revNo*10+dig;
    }
    return revNo;
}

//recuresion
void rec1(int cnt,int n){
    if(cnt>n){
        return;
    }
    cout<<cnt;
    rec1(cnt+1,n);
}

void rec2(int cnt,int n){
    if(cnt<1){
        return;
    }
    cout<<cnt;
    rec2(cnt-1,n);
}

int recsum(int i,int sum,int n){
    if(i>n){
        return sum;
    }
    sum=sum+i;
    recsum(i+1,sum,n);
}

int factorial(int fact,int n){
    if(n<1){
        return fact;
    }
    factorial(fact*n,n-1);
}

void revArr(vector<int> &arr,int i,int j){
    if(i>=j){
        return;
    }
    swap(arr[i],arr[j]);
    revArr(arr,i+1,j-1);
}

bool checkPalindrome(string s,int i,int j){
    if(s[i]!=s[j]){
        return false;
    }
    if(i>=j){
        return true;
    }
    return checkPalindrome(s,i+1,j-1);
}

int fibonnaci(int n){
    if(n<=1){
        return 1;
    }
    return fibonnaci(n-1)+fibonnaci(n-2);
}

int main(){
    int fact=factorial(1,5);
    cout<<fact;
    return 0;
}