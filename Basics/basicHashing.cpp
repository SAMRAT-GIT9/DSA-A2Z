#include<iostream>
#include<map>
using namespace std;

int main(){
    int n;
    cin>>n;

    int arr[n];
    for(int i=0;i<n;i++){
        cin>>arr[i];
    }

    //pre compute
    map<int,int> mpp;
    for(int i=0;i<n;i++){
        mpp[arr[i]]++;
    }

    for(auto it:mpp){
        cout<<it.first<<"->"<<it.second;
    }

    int q;
    cin>>q;
    while(q--){
        int number;
        cin>>number;

        cout<<mpp[number];
    }

    //for character hashing we will declare map<char,int> mpp

    return 0;
}