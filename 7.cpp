#include<iostream>
#include<vector>
#include<set>
#include<map>
#include<unordered_map>
#include<algorithm>
#include<climits>
#include<unordered_set>
using namespace std;

int binarySearch(vector<int>& arr,int target){
    int n=arr.size();
    int s=0;
    int e=n-1;
    sort(arr.begin(),arr.end());
    while(s<=e){
        int mid=s+(e-s)/2;
        if(arr[mid]==target){
            return mid;
        }else if(arr[mid]<target){
            s=mid+1;
        }else{
            e=mid-1;
        }
    }
    return -1;
}

int lowerBound(vector<int>& arr,int x){
    int n=arr.size();
    int s=0;
    int e=n-1;
    int ans=n;
    while(s<=e){
        int mid=s+(e-s)/2;

        if(arr[mid]>=x){
            ans=mid;
            e=mid-1;
        }else{
            s=mid+1;
        }
    }
    return ans;
}

int upperBound(const vector<int>& arr, int x) {
    int s = 0;
    int e = arr.size() - 1;
    int ans = arr.size(); // sentinel: "no element > x exists"

    while (s <= e) {
        int mid = s + (e - s) / 2;

        if (arr[mid] > x) {
            ans = mid;       // valid candidate, record it
            e = mid - 1;     // search left for an earlier one
        } else {
            s = mid + 1;     // arr[mid] <= x, discard left half
        }
    }

    return ans;
}

// Lower Bound
// First index where arr[i] >= x

// Upper Bound
// First index where arr[i] > x

// The only difference — lower includes equal, upper doesn't.
int SearchInsertPos(vector<int>& arr,int target){
    //it is the same thing as lower bound
    return lower_bound(arr.begin(),arr.end(),target) - arr.begin();
    // we have to subtract arr.begin() beacuse lower_bound returns an iterator thus after subtracting it we get an index
}

int floor(vector<int>& arr,int num){
    int n=arr.size();
    int s=0;
    int e=n-1;
    int floorVal;
    while(s<=e){
        int mid=s+(e-s)/2;

        if(arr[mid]<=num){
            floorVal=arr[mid];
            s=mid+1;        
        }else{
            e=mid-1;
        }
    }
    return floorVal;
}

int ceil(vector<int>& arr,int num){
    int n=arr.size();
    int s=0;
    int e=n-1;
    int ceilVal;
    while(s<=e){
        int mid=s+(e-s)/2;

        if(arr[mid]>=num){
            ceilVal=arr[mid];
            e=mid-1;        
        }else{
            s=mid+1;
        }
    }
    return ceilVal;
}

vector<int> floorAndCeil(vector<int>& arr,int num){
    int n=arr.size();
    int floorVal=floor(arr,num);
    int ceilVal=ceil(arr,num);
    return{floorVal,ceilVal};
}

int lastOcuur(vector<int>& arr,int key){
    int n=arr.size();
    int s=0;
    int e=n-1;
    int ans=-1;
    while(s<=e){
        int mid=s+(e-s)/2;

        if(key==arr[mid]){
            ans=mid;
            s=mid+1;
        }else if(arr[mid]<key){
            s=mid+1;
        }else{
            e=mid-1;
        }
    }
    return ans;
}

int firstOcuur(vector<int>& arr,int key){
    int n=arr.size();
    int e=n-1;
    int s=0;
    int ind=-1;

    while(s<=e){
        int mid=s+(e-s)/2;

        if(arr[mid]==key){
            ind=mid;
            e=mid-1;
        }else if(arr[mid]<key){
            s=mid+1;
        }else{
            e=mid-1;
        }
    }
    return ind;
}

int countOccur(vector<int>& arr,int key){
    int first=firstOcuur(arr,key);
    int last=lastOcuur(arr,key);
    return first-last+1;
}

int searchInRotatedSortedArrayUniq(vector<int>& arr, int key) {
    int n = arr.size();
    int s = 0;
    int e = n - 1;

    while (s <= e) {
        int mid = s + (e - s) / 2;

        // Key found
        if (arr[mid] == key)
            return mid;

        // Check which half is sorted
        if (arr[s] <= arr[mid]) {
            // Left half [s...mid] is sorted
            if (key >= arr[s] && key <= arr[mid])
                e = mid - 1;  // Key lies in left half, discard right
            else
                s = mid + 1;  // Key lies in right half, discard left
        } else {
            // Right half [mid...e] is sorted
            if (key >= arr[mid] && key <= arr[e])
                s = mid + 1;  // Key lies in right half, discard left
            else
                e = mid - 1;  // Key lies in left half, discard right
        }
    }

    // Key not found
    return -1;
}

int searchInRotatedSortedArray(vector<int>& arr, int key) {
    int n = arr.size();
    int s = 0;
    int e = n - 1;

    while (s <= e) {
        int mid = s + (e - s) / 2;

        // Key found
        if (arr[mid] == key)
            return mid;

        if(arr[s]==arr[mid] && arr[e]==arr[mid]){
            s++;e--;
            //in case of duplicates we skip until we can finally determine whether if left half is sorted or not
            continue;
        }

        // Check which half is sorted
        if (arr[s] <= arr[mid]) {
            // Left half [s...mid] is sorted
            if (key >= arr[s] && key <= arr[mid])
                e = mid - 1;  // Key lies in left half, discard right
            else
                s = mid + 1;  // Key lies in right half, discard left
        } else {
            // Right half [mid...e] is sorted
            if (key >= arr[mid] && key <= arr[e])
                s = mid + 1;  // Key lies in right half, discard left
            else
                e = mid - 1;  // Key lies in left half, discard right
        }
    }

    // Key not found
    return -1;
}

int findMinInRotatedSortedArray(vector<int>& nums) {
    int start = 0;
    int end = nums.size() - 1;

    while (start < end) {
        int mid = start + (end - start) / 2;

        if (nums[mid] > nums[end])
            start = mid + 1;  // Min lies in right half
        else
            end = mid;        // Mid could be min, so don't exclude it
    }

    return nums[start];
}

//index of minimum element is same as number of rotations
int NoOfRotation(vector<int>& nums) {
    int start = 0;
    int end = nums.size() - 1;

    while (start < end) {
        int mid = start + (end - start) / 2;

        if (nums[mid] > nums[end])
            start = mid + 1;  // Min lies in right half
        else
            end = mid;        // Mid could be min, so don't exclude it
    }

    return start;
}

int singleEleBrute(vector<int>& arr){
    int n=arr.size();
    if(n==1) return arr[0];

    for(int i=0;i<n;i++){
        if(i==0){
            if(arr[i]!=arr[i+1]){
                return arr[i];
            }
        }else if(i==n-1){
            if(arr[i]!=arr[i-1]){
                return arr[i];
            }
        }else{
            if(arr[i]!=arr[i-1] && arr[i]!=arr[i+1]){
                return arr[i];
            }
        }
    }
    return -1;
}

int singleEleOptimal(vector<int>& arr){
    int n = arr.size();

    // Single element edge case
    if(n == 1) return arr[0];

    // Single element at the start
    if(arr[0] != arr[1])
        return arr[0];

    // Single element at the end
    if(arr[n-1] != arr[n-2])
        return arr[n-1];

    // Search in middle, boundaries already handled above
    // low=1 and high=n-2 keeps mid away from boundaries
    // so mid-1 and mid+1 are always safe to access
    int low = 1;
    int high = n - 2;

    while(low <= high){
        int mid = low + (high - low) / 2;

        // mid itself is the single element
        if(arr[mid] != arr[mid-1] && arr[mid] != arr[mid+1])
            return arr[mid];

        // Before single element: pairs sit at (even, odd) indices
        // After  single element: pairs sit at (odd, even) indices
        // If mid is odd and pairs with left neighbor → we're still
        // on the left side of single element, so search left half
        if(mid % 2 == 1 && arr[mid] == arr[mid-1])
            high = mid - 1;
        else
            low = mid + 1;  // Single element is in right half
    }

    return -1;  // Should never reach here for valid input
}

int peakEleInd(vector<int>& arr){
    int n = arr.size();
    int low = 0;
    int high = n - 1;

    while(low < high){
        int mid = low + (high - low) / 2;

        if(arr[mid] < arr[mid+1])
            low = mid + 1;  // Ascending slope, peak is on right
        else
            high = mid;     // Descending slope, peak is on left (mid included)
    }

    // low == high, both pointing at peak
    return low;
}