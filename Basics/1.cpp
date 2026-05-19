#include<iostream>
using namespace std;

int main(){
    for(int i=0;i<4;i++){
        for(int j=0;j<4;j++){
            // cout<<"*";
        }
        // cout<<endl;
    }

    for(int i=1;i<=4;i++){
        for(int j=0;j<i;j++){
            // cout<<"*";
        }
        // cout<<endl;
    }
    for(int i=1;i<=4;i++){
        for(int j=1;j<=i;j++){
            // cout<<j;
        }
        // cout<<endl;
    }

    for(int i=1;i<=4;i++){
        for(int j=0;j<i;j++){
            // cout<<i;
        }
        // cout<<endl;
    }

    for(int i=0;i<4;i++){
        for(int j=4-i;j>0;j--){
            // cout<<"*";
        }
        // cout<<endl;
    }
    for(int i=1;i<=4;i++){
        for(int j=0;j<=4-i;j++){
            // cout<<j;
        }
        // cout<<endl;
    }
    int n=1;
    for(int i=1;i<=5;i++){
        for(int j=1;j<=i;j++){
            // cout<<n<<" ";
            n=n+1;
        }
        // cout<<endl;
    }

    for(int i=1;i<=5;i++){
        for(int j=1;j<=i;j++){
            if((i+j)%2==0){
                // cout<<1<<" ";
            }else{
                // cout<<0<<" ";
            }
        }
        // cout<<endl;
    }

    for(int i=1;i<=4;i++){
        for(int j=1;j<=i;j++){
            // cout<<j;
        }

        for(int k=0;k<(4-i)*2;k++){
            // cout<<" "; 
        }

        for(int l=i;l>=1;l--){
            // cout<<l;
        }
        // cout<<endl;
    }

   for(int i = 1; i <= 4; i++){
        for(int j = 0; j < i; j++){
            // cout << char('A' + j);
        }
        // cout << endl;
    }

    for(int i=1;i<=4;i++){
        if(i==1|| i==4){
            for(int j=1;j<=4;j++){
                // cout<<"*";
            }
        }else{
            // cout<<"*";
            for(int j=1;j<=2;j++){
                // cout<<" ";
            }
            // cout<<"*";
        }
        // cout<<endl;
    }

    return 0;
}