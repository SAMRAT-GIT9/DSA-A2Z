#include<iostream>
#include<vector>
#include<set>
#include<map>
#include<unordered_map>
#include<algorithm>
#include<climits>
#include<unordered_set>
using namespace std;

int countSubarrayWithSumK(vector<int>& arr,int k){
    int n=arr.size();
    unordered_map<int,int> mpp;
    mpp[0]=1;
    int summ=0;
    int ans=0;
    for(int i=0;i<n;i++){
        summ=summ + arr[i];
        int more=summ-k;
        if(mpp.find(more)!=mpp.end()){
            ans=ans+mpp[summ];
        }
        mpp[summ]++;
    }
    return ans;
}
//MOORE'S VOTING ALGO
// int cnt=0;
//     int maxEle;
//     for(int i=0;i<n;i++){
//         if(cnt==0){
//             maxEle=arr[i];
//             cnt++;
//         }else if(arr[i]==maxEle){
//             cnt++;
//         }else{
//             cnt--;
//         }
//     }
//     return maxEle;

//GENERALISED FORM OF MOORE'S VOTING ALGO FOR FINDING ELE THAT OCCURES MORE THAN N/3 TIMES IN AN ARRAY
vector<int> MajiorityEle2(vector<int>& arr){
    int cnt1=0;
    int cnt2=0;
    int maxEle1;
    int maxEle2;
    for(int i=0;i<arr.size();i++){
        if(cnt1==0 && arr[i]!=maxEle2){
            maxEle1=arr[i];
            cnt1++;
        }else if(cnt2==0 && arr[i]!=maxEle1){
            maxEle2=arr[i];
            cnt2++;
        }else if(arr[i]==maxEle1){
            cnt1++;
        }else if(arr[i]==maxEle2){
            cnt2++;
        }else{
            cnt1--;
            cnt2--;
        }
    }


     // Step 2: Verify frequency
        cnt1 = 0;
        cnt2 = 0;

        for(int i = 0; i < arr.size(); i++) {
            if(arr[i] == maxEle1) cnt1++;
            else if(arr[i] == maxEle2) cnt2++;
        }

        vector<int> ans;

        if(cnt1 > arr.size()/3)
            ans.push_back(maxEle1);

        if(cnt2 > arr.size()/3)
            ans.push_back(maxEle2);

        return ans;
}

vector<vector<int>> ThreeSumBetter(vector<int>& arr){

    
    set<vector<int>> uniqTriplet;
    for(int i=0;i<arr.size();i++){
        set<int> hashSet;
        for(int j=i+1;j<arr.size();j++){
            int third=-(arr[i]+arr[j]);
            if(hashSet.find(third)!=hashSet.end()){
                vector<int> temp={arr[i],arr[j],third};
                sort(temp.begin(),temp.end());
                uniqTriplet.insert(temp);
            }

            hashSet.insert(arr[j]);
        }
    }

    return vector<vector<int>>(uniqTriplet.begin(),uniqTriplet.end());;
}

vector<vector<int>> threeSumOptimal(vector<int>& arr){

    vector<vector<int>> ans;
    sort(arr.begin(),arr.end());
    for(int i=0;i<arr.size();i++){
        if(i>0 && arr[i]==arr[i-1]) continue;//skipping dups
        int j=i+1;
        int k=arr.size()-1;

        while(j<k){
            int currSum=arr[i]+arr[j]+arr[k];
            if(currSum==0){
                vector<int> temp={arr[i],arr[j],arr[k]};
                ans.push_back(temp);
                j++;
                k--;

                while(j<k && arr[j]==arr[j-1]) j++; //skipping dupes
                while(j<k && arr[k]==arr[k+1]) k--; //skipping dupes
            }else if(currSum<0){
                j++;
            }else{
                k--;
            }
        }

    }
    return ans;
}

vector<vector<int>> fourSumBetter(vector<int>& arr){
    set<vector<int>> uniqQuad;
    int n=arr.size();
    for(int i=0;i<n;i++){
        for(int j=i+1;j<n;j++){
            set<int> hashSet;
            for(int k=j+1;k<n;k++){
                int four=-(arr[i]+arr[j]+arr[k]);
                if(hashSet.find(four)!=hashSet.end()){
                    vector<int> temp={arr[i],arr[j],arr[k],four};
                    sort(temp.begin(),temp.end());
                    uniqQuad.insert(temp);
                }
                hashSet.insert(arr[k]);
            }
        }
    }
    return vector<vector<int>>(uniqQuad.begin(),uniqQuad.end());
}   

vector<vector<int>> fourSumOptimal(vector<int>& arr, int target = 0) {
    int n = arr.size();
    sort(arr.begin(), arr.end());
    vector<vector<int>> ans;

    for (int i = 0; i < n; i++) {
        if (i > 0 && arr[i] == arr[i-1]) continue;       // ✅ guarded

        for (int j = i+1; j < n; j++) {
            if (j > i+1 && arr[j] == arr[j-1]) continue; // ✅ guarded

            int s = j+1, e = n-1;
            while (s < e) {
                long long sum = (long long)arr[i] + arr[j] + arr[s] + arr[e];
                if (sum == target) {
                    ans.push_back({arr[i], arr[j], arr[s], arr[e]});
                    while (s < e && arr[s] == arr[s+1]) s++; // ✅ inward compare
                    while (s < e && arr[e] == arr[e-1]) e--; // ✅ inward compare
                    s++; e--;
                } else if (sum < target) s++;
                else e--;
            }
        }
    }
    return ans;
}

int LongestSubarraySum0(vector<int>& arr) {
    int n = arr.size();

    // KEY INSIGHT: if prefixSum[i] == prefixSum[j], then subarray (i+1, j) sums to 0
    // Store: { prefixSum → earliest index it occurred }
    unordered_map<int, int> mpp;

    int sum = 0;
    int maxi = 0; // 0 = "no zero-sum subarray found"

    for (int i = 0; i < n; i++) {
        sum += arr[i];

        if (sum == 0) {
            // Entire prefix arr[0..i] sums to 0
            maxi = i + 1;

        } else if (mpp.find(sum) != mpp.end()) {
            // Same prefix sum seen before at index mpp[sum]
            // → subarray (mpp[sum]+1, i) sums to 0
            // → length = i - mpp[sum]
            maxi = max(maxi, i - mpp[sum]);

        } else {
            // First time seeing this prefix sum — store earliest index
            // (never overwrite — earlier index always gives longer subarray)
            mpp[sum] = i;
        }
    }
    return maxi;
}

int subarrayWithXORK(vector<int>& arr, int k) {

    // KEY INSIGHT: if prefixXOR[i] ^ prefixXOR[j] == k
    //              then subarray (j+1, i) has XOR == k
    // Rearranged:  prefixXOR[j] == prefixXOR[i] ^ k
    // So for each i, count how many previous prefix XORs equal (xr ^ k)

    // Store: { prefixXOR → how many times it has occurred }
    unordered_map<int, int> mpp;

    int xr  = 0;   // running prefix XOR
    int cnt = 0;   // number of subarrays with XOR == k

    mpp[0]++;      // empty prefix (XOR = 0) seen once before loop starts
                   // handles subarrays starting from index 0

    for (int i = 0; i < arr.size(); i++) {
        xr = xr ^ arr[i];   // extend prefix XOR to index i

        int x = xr ^ k;     // we need this value to have appeared before
                             // because: (previous prefixXOR) ^ (current prefixXOR) == k
                             // →         previous prefixXOR  == xr ^ k

        cnt += mpp[x];       // each past occurrence gives one valid subarray ending at i

        mpp[xr]++;           // record current prefix XOR for future iterations
    }
    return cnt;
}

vector<vector<int>> mergeOverlappingIntervalsBetter(vector<vector<int>>& arr) {
    int n = arr.size();

    // KEY INSIGHT: after sorting by start time, overlapping intervals are adjacent
    // An interval overlaps with current if its start <= current end
    // Merge by extending end = max(end, next.end)
    sort(arr.begin(), arr.end());

    vector<vector<int>> ans;

    for (int i = 0; i < n; i++) {
        int start = arr[i][0];
        int end   = arr[i][1];

        // Current interval is fully contained in last merged interval → skip
        // (its end can't extend anything, start is already covered)
        if (!ans.empty() && end <= ans.back()[1]) continue;

        // Greedily merge all following intervals that overlap with current end
        for (int j = i + 1; j < n; j++) {
            if (arr[j][0] <= end) {
                end = max(end, arr[j][1]); // extend end, never shrink
            } else {
                break; // sorted → no further interval can overlap
            }
        }

        ans.push_back({start, end});
    }
    return ans;
}

vector<vector<int>> mergeOverlappingIntervalsOptimal(vector<vector<int>>& arr) {
    int n = arr.size();

    // KEY INSIGHT: after sorting by start, only need to compare each interval
    // against the LAST merged interval — no need to rescan previous ones
    // Two cases:
    //   gap     → arr[i].start > last.end  : no overlap, push new interval
    //   overlap → arr[i].start <= last.end : extend last.end if needed
    sort(arr.begin(), arr.end());

    vector<vector<int>> ans;

    for (int i = 0; i < n; i++) {
        if (ans.empty() || arr[i][0] > ans.back()[1]) {
            // No overlap with last merged interval → start a new one
            ans.push_back(arr[i]);
        } else {
            // Overlap → greedily extend the end of last merged interval
            ans.back()[1] = max(ans.back()[1], arr[i][1]);
        }
    }
    return ans;
}

// KEY INSIGHT: nums1 has extra space at the end (indices validInd+1 to n-1)
// Fill nums1 from the BACK to avoid overwriting unprocessed elements
// Compare nums1[i] (last valid) and nums2[j] (last) → place larger at nums1[k]
// This avoids needing extra space — merge in-place using the gap at the end

void Merge2SortedArrays(vector<int>& nums1, vector<int>& nums2, int validInd) {
    int n = nums1.size(); // total size including empty slots
    int m = nums2.size();

    if (m == 0 || n == 0) return;

    int i = validInd; // last valid element in nums1
    int j = m - 1;   // last element in nums2
    int k = n - 1;   // last slot in nums1 (fill from here backwards)

    // Place larger of nums1[i] vs nums2[j] at the back of nums1
    while (i >= 0 && j >= 0) {
        if (nums2[j] > nums1[i]) {
            nums1[k--] = nums2[j--]; // nums2 element is larger → place it
        } else {
            nums1[k--] = nums1[i--]; // nums1 element is larger → shift it right
        }
    }

    // nums2 has leftover elements → copy them in (already in order)
    // If nums1 runs out first, remaining nums2 elements belong at the front
    while (j >= 0) {
        nums1[k--] = nums2[j--];
    }

    // No need to handle leftover nums1 elements
    // they are already in place at the front of nums1
}

class Solution {
public:
    int maxProduct(vector<int>& nums) {
        int curMax = nums[0];  // max product ending at current index
        int curMin = nums[0];  // min product ending at current index (for negatives)
        int result = nums[0];

        for (int i = 1; i < nums.size(); i++) {
            // When multiplied by a negative, max becomes min and vice versa
            if (nums[i] < 0) swap(curMax, curMin);

            // Either extend the subarray or start fresh from nums[i]
            curMax = max(nums[i], curMax * nums[i]);
            curMin = min(nums[i], curMin * nums[i]);

            result = max(result, curMax);
        }

        return result;
    }
};
