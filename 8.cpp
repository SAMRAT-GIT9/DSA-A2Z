#include<iostream>
#include<vector>
#include<set>
#include<map>
#include<unordered_map>
#include<algorithm>
#include<climits>
#include<unordered_set>
using namespace std;

int sqrtOfNo(int n){
    if(n<2){
        return n;
    }

    int low=1;
    int high=n/2;
    int ans=0;
    while(low<=high){
        int mid=low+(high-low)/2;
        
        if((long long)mid * mid <= n){ // ✅ safe for all int values
            ans=mid;
            low=mid+1;
        }else{
            high=mid-1;
        }
    }
    return ans;
}

int NthRoot(int n, int x){
    int s = 1;
    int e = x;

    while(s <= e){
        int mid = s + (e - s) / 2;
        long long ans = 1;          // ✅ avoid overflow
        bool exceeded = false;

        for(int i = 0; i < n; i++){
            ans *= mid;
            if(ans > x){            // ✅ early exit
                exceeded = true;
                break;
            }
        }

        if(exceeded)
            e = mid - 1;            // mid^n > x, search left
        else if(ans == x)
            return mid;             // found exact nth root
        else
            s = mid + 1;            // mid^n < x, search right
    }

    return -1;  // no integer nth root exists
}

int calculateHours(vector<int>& arr, int a) {
    int hours = 0;
    for (int i = 0; i < arr.size(); i++) {
        hours += (arr[i] + a - 1) / a;  // integer ceiling
    }
    return hours;
}

int kokoEatingBananas(vector<int>& arr, int h) {
    int s = 1;  // minimum speed is 1, not 0 (avoid division by zero)
    int e = *max_element(arr.begin(), arr.end());
    int ans = e;

    while (s <= e) {
        int mid = s + (e - s) / 2;  // safer midpoint (avoids overflow)

        if (calculateHours(arr, mid) <= h) {
            ans = mid;
            e = mid - 1;
        } else {
            s = mid + 1;
        }
    }
    return ans;
}

bool checkBloom(vector<int>& a,int mid,int m,int k){
    int n=a.size();
    int cnt=0;
    int totalBoquet=0;
    for(int i=0;i<n;i++){
        if(a[i]-mid<=0){
            cnt++;
        }else{
            cnt=0;
        }
        if(cnt==k){
            totalBoquet++;
            cnt=0;
        }
    }
    return (totalBoquet==m)?1:0;
}

int minNoOfDays(vector<int>& a,int m,int k){
    int n=a.size();
    if((long long)n<(long long)(m*k)){
        return -1;
    }

    int s=*min_element(a.begin(),a.end());
    int e=*max_element(a.begin(),a.end());
    int ans=e;

    while(s<=e){
        int mid=(s+e)/2;
        
        int ifPossible=checkBloom(a,mid,m,k);
        if(ifPossible==1){
            ans=mid;
            e=mid-1;
        }else{
            s=mid+1;
        }
    }
    return ans;
}

int daysNeeded(vector<int>& a, int mid) {   // ✅ reference, not pointer
    int n = a.size();
    int tDays = 0;
    int sum = 0;
    for (int i = 0; i < n; i++) {           // ✅ i < n, not i < n-1
        if (sum + a[i] > mid) {             // ✅ a[i], not a[n+1]
            sum = 0;
            tDays++;
        }
        sum = sum + a[i];
    }
    return tDays + 1;                       // ✅ count the last batch
}

int summ(vector<int>& a){
    int sum=0;
    int n=a.size();
    for(int i=0;i<n;i++){
        sum+=a[i];
    }
    return sum;
}

int shipWithinDays(vector<int>& arr, int d) {
    int n = arr.size();
    int s = *max_element(arr.begin(), arr.end());
    int e = summ(arr);  // ✅ initial value 0
    int ans = s;

    while (s <= e) {
        int mid = s + (e - s) / 2;

        int needed = daysNeeded(arr, mid);

        if (needed <= d) {
            ans = mid;
            e = mid - 1;
        } else {
            s = mid + 1;
        }
    }
    return ans;
}


//aggressive cows problem
bool canPlaceCows(vector<int>& stalls, int mid, int cow) {
    int n = stalls.size();
    
    int cntCows = 1;        // Place first cow in the first stall
    int lastCord = stalls[0];  // Track position of last placed cow
    
    // Try to place remaining cows greedily
    for (int i = 1; i < n; i++) {
        // Place a cow here if distance from last placed cow >= mid (minimum distance)
        if (stalls[i] - lastCord >= mid) {
            cntCows++;
            lastCord = stalls[i];  // Update last placed position
        }
    }
    
    // Valid if we could place all required cows (or more) with this minimum distance
    return cntCows >= cow;
}

int aggressiveCows(vector<int>& stalls, int cow) {
    sort(stalls.begin(), stalls.end());  // Sort stalls to enable binary search
    int n = stalls.size();
    
    int s = 1;                         // Min possible distance between any two cows
    int e = stalls[n-1] - stalls[0];  // Max possible distance (first to last stall)
    int ans = -1;
    
    // Binary search on the answer (minimum distance between cows)
    while (s <= e) {
        int mid = s + (e - s) / 2;  // Candidate minimum distance
        
        if (canPlaceCows(stalls, mid, cow)) {
            ans = mid;       // mid is achievable, save it
            s = mid + 1;     // Try to maximize → search larger distances
        } else {
            e = mid - 1;     // mid too large, cows can't be placed → search smaller
        }
    }
    
    return ans;  // Largest minimum distance at which all cows can be placed
}

bool assignBooks(vector<int>& shelfs, int mid, int s) {
    int n = shelfs.size();
    int currPages = 0;
    int studs = 1;          // ✅ first student starts assigned

    for (int i = 0; i < n; i++) {
        if (currPages + shelfs[i] <= mid) {
            currPages += shelfs[i];
        } else {
            studs++;                  // ✅ new student needed
            currPages = shelfs[i];   // ✅ assign current book to new student
        }
    }

    return studs <= s;  // ✅ valid if students needed <= available students
}

int bookAllocation(vector<int>& shelfs, int s) {  // ✅ removed redundant param
    int n = shelfs.size();
    int low = 1;
    int high = summ(shelfs);  // sum of all books (one student reads everything)
    int ans = high;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (assignBooks(shelfs, mid, s)) {
            ans = mid;        // mid is valid, save and try smaller
            high = mid - 1;
        } else {
            low = mid + 1;    // mid too small, need larger page limit
        }
    }

    return ans;
}

//split largest array sum 
//painter problem
//both based on book allocation problem
class Solution {
private:
bool splitPossible(vector<int>& nums,int mid,int k){
    int n=nums.size();
    int prevSum=0;
    int noOfSubs=1;
    for(int i=0;i<n;i++){
        if(prevSum+nums[i]<=mid){
            prevSum+=nums[i];
        }else{
            noOfSubs++;
            prevSum=nums[i];
        }
    }
    return noOfSubs<=k;
}
public:
    int splitArray(vector<int>& nums, int k) {
        int n=nums.size();
        int s=*max_element(nums.begin(),nums.end());
        int e=summ(nums);   //e=accumulate(nums.begin(),nums.end(),0);
        int ans=e;
        while(s<=e){
            int mid=s+(e-s)/2;

            if(splitPossible(nums,mid,k)==1){
                ans=mid;
                e=mid-1;
            }else{
                s=mid+1;
            }
        }
        return ans;
    }
};




