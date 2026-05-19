#include<iostream>
#include<vector>
#include<map>
#include<unordered_map>
#include<algorithm>
#include<climits>
using namespace std;

int longestSubarrayWithSumKOptimal(int arr[],int n,int k){
    unordered_map<int,int> preSumMap;
    int sum=0;
    int maxLen=0;
    for(int i=0;i<n;i++){
        sum=sum+arr[i];
        if(sum==k){
            maxLen=max(maxLen,i+1);
        }
        int rem=sum-k;
        if(preSumMap.find(rem) != preSumMap.end()){
            int len=i-preSumMap[rem];
            maxLen=max(maxLen,len);
        }
        //this is used to handle the edgecase for the array containig zeroes since it will keep on updating the same sum with a new index but since we want the longest subarray hence we store the leftmost occurence of that sum hence we store that sum,index pair in map only if doesnt pre exists in the map that helps us handle our edge case
        if(preSumMap.find(sum) == preSumMap.end()){
            preSumMap[sum]=i;
        }
    }
    return maxLen;
}
//this is a sliding window two pointer approach
int longestSubarrayWithSumKOptimalPositives(int arr[],int n,int k){
    int left=0;
    int right=0;
    int sum=arr[0];
    int maxLen=0;
    while(right<n){
        while(left<=right && sum>k){
            sum=sum-arr[left];
            left++;
        }
        if(sum==k){
            maxLen=max(maxLen,right-left+1);
        }
        right++;
        if(right<n){
            sum=sum+arr[right];
        }
    }
    return maxLen;
}

vector<int> twoSumUsingMap(vector<int>& arr,int n,int target){
    unordered_map<int,int> mpp;
    for(int i=0;i<n;i++){
        int a=arr[i];
        int more=target-a;
        if(mpp.find(more) != mpp.end()){
            return{mpp[more],i};
        }
        mpp[a]=i;
    }
    return {-1,-1};
}

vector<int> twoSum(vector<int>& arr,int n,int target){
    sort(arr.begin(),arr.end());
    int s=0;int e=n-1;
    while(s<e){
        int sum=arr[s]+arr[e];
        if(sum==target){
            return {s,e};
        }
        else if(sum<target) s++;
        else e--;
    }

    return {-1,-1};
}

void Sort012Array(vector<int>& arr,int n){
    //dutch flag algo
    int low=0;
    int mid=0;
    int high=n-1;
    while(mid<=high){
        if(arr[mid]==0){
            swap(arr[low],arr[mid]);
            low++;
            mid++;
        }else if(arr[mid]==1){
            mid++;
        }else{
            swap(arr[high],arr[mid]);
            high--;
        }
    }
}

int majiorityElement(vector<int>& v,int n){
    int cnt=0;
    int el;
    for(int i=0;i<n;i++){
        if(cnt==0){
            cnt=1;
            el=v[i];
        }else if(v[i]==el){
            cnt++;
        }else{
            cnt--;
        }
    }

    int cnt1=0;
    for(int i=0;i<n;i++){
        if(v[i]==el){
            cnt1++;
        }
    }

    if(cnt1>n/2){
        return el;
    }
    return -1;
}

int maxSubarraySum(vector<int>& v, int n){
    int sum=0;
    int maxi=INT_MIN;
    for(int i=0;i<n;i++){
        sum=sum+v[i];
        if(sum>maxi){
            maxi=sum;
        }   
        if(sum<0){
            sum=0;
        }
    }
    return maxi;
}

int printMaxSubarraySum(vector<int>& v, int n) {
    int sum = 0, maxi = INT_MIN;
    int ansStart = -1, ansEnd = -1;
    int start = 0;                    // ✅ initialized to 0

    for (int i = 0; i < n; i++) {
        sum += v[i];

        if (sum > maxi) {
            maxi = sum;
            ansStart = start;         // ✅ tracks current window start
            ansEnd = i;
        }

        if (sum < 0) {
            sum = 0;
            start = i + 1;           // ✅ next element is new potential start
        }
    }

    cout << "Subarray: [";
    for (int i = ansStart; i <= ansEnd; i++)
        cout << v[i] << " ]"[i == ansEnd];
    cout << "\n";

    return maxi;
}



int main(){

    return 0;
}