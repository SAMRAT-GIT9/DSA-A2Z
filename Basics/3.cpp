#include<iostream>
#include<vector>
#include<climits>
using namespace std;

int greatestEle(int arr[],int n){
    int ans=arr[0];
    for(int i=0;i<n;i++){
        if(arr[i]>ans){
            ans=arr[i];
        }
    }
    return ans; 
}

int secondGreatestEle(int arr[],int n){
    int ans=INT_MIN;
    int great=arr[0];
    for(int i=0;i<n;i++){
        if(arr[i]>great){
            ans=great;
            great=arr[i];
        }
        else if(arr[i]<great && arr[i]>ans){
            ans=arr[i];
        }
    }
    return ans;

}

bool checkSorted(int arr[],int n){
    for(int i=0;i<n-1;i++){
        if(arr[i+1]<arr[i]){
            return false;
        }
    }
    return true;
}

int RemoveDuplicates(int arr[],int n){
    if(n==0) return 0;

    int k=0;
    for(int i=1;i<n;i++){
        if(arr[i]!=arr[i-1]){
            k++;
            arr[k]=arr[i];            
        }
    }
    return k+1;
}

void rotateByOne(int arr[],int n){
    int temp=arr[0];
    for(int i=1;i<n;i++){
        arr[i-1]=arr[i];
    }
    arr[n-1]=temp;
}

void rotateByK(int arr[],int n,int k){
    vector<int> temp;
    k=k%n;
    //store first k elements
    for(int i=0;i<k;i++){
        temp.push_back(arr[i]);
    }

    //shift remaining elements
    for(int i=k;i<n;i++){
        arr[i-k]=arr[i];
    }

    //copy temp elements
    for(int i=0;i<k;i++){
        arr[n-k+i]=temp[k];
    }
}

void reverse(int arr[],int start,int end){
    while(start<=end){
        swap(arr[start],arr[end]);
        start++;
        end--;
    }
}

void rotateByKOptimal(int arr[],int n,int k){
    k=k%n;
    //this is for left rotation
    reverse(arr,0,k-1);
    reverse(arr,k,n-1);
    reverse(arr,0,n-1);

}

void rotateRightOptimal(int arr[], int n, int k) {
    k = k % n;
    reverse(arr, 0, n - 1);   // Step 1
    reverse(arr, 0, k - 1);   // Step 2
    reverse(arr, k, n - 1);   // Step 3
}

void moveZeroesToEnd(int arr[],int n){
    if(n==0) return;
    int ind=0;
    for(int i=0;i<n;i++){
        if(arr[i]!=0){
            arr[ind]=arr[i];
            ind++;
        }
    }

    for(int i=ind;i<n;i++){
        arr[i]=0;
    }   
}

int linearSearch(int arr[],int key,int n){
    if(n==0) return -1;

    for(int i=0;i<n;i++){
        if(arr[i]==key){
            return i;
        }
    }
    return -1;
}  

void UnionOfTwoSortedArray(int arr1[],int n,int arr2[],int m,vector<int>& unionn){
    int ind1=0;
    int ind2=0;
    while(ind1<n && ind2<m){
        if(arr1[ind1]<=arr2[ind2]){
            if(unionn.size()==0 || unionn.back()!=arr1[ind1]){
                unionn.push_back(arr1[ind1]);
            }
            ind1++;
        }else{
            if(unionn.size()==0 || unionn.back()!=arr2[ind2]){
                unionn.push_back(arr2[ind2]);
            }
            ind2++;
        }
    }

    while(ind2<m){
        if(unionn.size()==0 || unionn.back()!=arr2[ind2]){
                unionn.push_back(arr2[ind2]);
            }
        ind2++;
    }

    while(ind1<n){
        if(unionn.size()==0 || unionn.back()!=arr1[ind1]){
                unionn.push_back(arr1[ind1]);
            }
        ind1++;
    }
}

int MissingNumber(int arr[],int n){
    long long expSum=(n*(n+1))/2;
    long long actualSum=0;
    for(int i=0;i<n;i++){
        actualSum+=arr[i];
    }

    return (expSum-actualSum);
}

int maxNoOfConsecutiveOnes(int arr[],int n){
    int ans=0;
    int maxi=0;
    for(int i=0;i<n;i++){
        if(arr[i]==1){
            ans++;
        }else{
            ans=1;
        }

        maxi=max(ans,maxi);
    }
    return maxi;
}

int NoApperaingonce(int arr[],int n){
    if(n==0) return -1;

    int ans=0;
    for(int i=0;i<n;i++){
        ans=ans^arr[i];
    }

    return ans;
}

int main(){
    int arr[]={1,2,3,45,6};
    cout<<secondGreatestEle(arr,5)<<endl;
    cout<<checkSorted(arr,5);
    return 0;
}