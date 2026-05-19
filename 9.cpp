#include<iostream>
#include<vector>
#include<set>
#include<map>
#include<unordered_map>
#include<algorithm>
#include<climits>
#include<unordered_set>
using namespace std;

double MedianOf2SortedArrays(vector<int>& nums1, vector<int>& nums2) {
    // Always binary search on the smaller array for efficiency.
    // If nums1 is larger, swap roles so nums1 is always the smaller one.
    if (nums2.size() < nums1.size())
        return MedianOf2SortedArrays(nums2, nums1);

    int n1 = nums1.size();
    int n2 = nums2.size();

    // 'half' is the total number of elements that should sit in the
    // combined left partition. For even totals this is exactly n/2;
    // for odd totals the left partition gets the smaller half, and
    // the median will be the first element of the right partition.
    int half = (n1 + n2) / 2;

    int low = 0, high = n1;   // cut1 can range from 0 (take nothing from nums1)
                // to n1 (take everything from nums1)

    while (low <= high) {
        // cut1 : number of elements taken from nums1 into the left partition
        // cut2 : number of elements taken from nums2 into the left partition
        // Together they must satisfy  cut1 + cut2 == half
        int cut1 = low + (high - low) / 2;
        int cut2 = half - cut1;

        // left1 / left2  : largest elements on the LEFT  side of each partition
        // right1 / right2: smallest elements on the RIGHT side of each partition
        //
        // Boundary guards:
        //   cut == 0  → nothing taken from this array on the left  → -∞
        //   cut == n  → nothing left in this array on the right    → +∞
        int left1  = (cut1 == 0)  ? INT_MIN : nums1[cut1 - 1];
        int left2  = (cut2 == 0)  ? INT_MIN : nums2[cut2 - 1];
        int right1 = (cut1 == n1) ? INT_MAX : nums1[cut1];
        int right2 = (cut2 == n2) ? INT_MAX : nums2[cut2];

        // ── Correct partition found ──────────────────────────────────────────
        // A valid partition requires every left element ≤ every right element.
        // Because both arrays are sorted internally, we only need to check the
        // two cross conditions: left1 ≤ right2  AND  left2 ≤ right1.
        if (left1 <= right2 && left2 <= right1) {

            // Even total: median = average of the largest-left and smallest-right
            if ((n1 + n2) % 2 == 0)
                return (max(left1, left2) + min(right1, right2)) / 2.0;

            // Odd total: left partition is the smaller half, so the median is
            // the first (smallest) element of the right partition.
            else
                return min(right1, right2);

        }
        // ── Adjust the partition ─────────────────────────────────────────────
        // left1 > right2 : we took too many elements from nums1 → shrink cut1
        else if (left1 > right2) {
            high = cut1 - 1;
        }
        // left2 > right1 : we took too few elements from nums1  → grow  cut1
        else {
            low = cut1 + 1;
        }
    }

    // Unreachable for valid (non-empty) sorted input, satisfies return type.
    return 0.0;
    // ── Complexity ───────────────────────────────────────────────────────────────
// Time  : O(log(min(n1, n2)))
//         Binary search is performed only over the smaller array (nums1 after
//         the swap guard), halving the search space each iteration.
//
// Space : O(1)  [iterative work variables only]
//         The recursive swap call at the top adds one extra frame on the stack,
//         but it returns immediately after a single tail call, so at most 2
//         frames are live at once → effectively O(1) extra space.
//         (Can be made fully iterative by replacing the recursive call with
//          std::swap(nums1, nums2) before the rest of the logic.)

}

int lowerBound(vector<int>& arr,int x){
    int n=arr.size();
    int s=0;
    int e=n-1;
    int ansInd=n;
    while(s<=e){
        int mid=s+(e-s)/2;
        
        if(arr[mid]==x){
            ansInd=mid;
            e=mid-1;
        }else{
            s=mid+1;
        }
    }
    return ansInd;
}

int rowWithMax1s(vector<vector<int>>& mat){
    int n=mat.size();
    int m=mat[0].size();
    int ans=0;
    int rowInd=-1;

    for(int i=0;i<n;i++){
        int ind=lowerBound(mat[i],1);
        int noOf1s=m-ind;

        if(noOf1s>ans){
            rowInd=i;
            ans=noOf1s;
        }
    }
    return rowInd;
}

bool searchInA2DMatrixGFG(vector<vector<int>>& mat, int target) {
    int n = mat.size();
    int m = mat[0].size();
    int i = 0, j = m - 1;   // start from top-right corner

    while (i < n && j >= 0) {
        if (mat[i][j] == target) {                              // ✅ compare with target
            cout << "element found at index [" << i << "][" << j << "]\n";
            return true;
        }
        if (mat[i][j] > target) {
            j--;    // current element too large → move left
        } else {
            i++;    // current element too small → move down
        }
    }

    return false;   // ✅ target not found
    // Time  : O(n + m) — at most n steps down and m steps left
// Space : O(1)
}

bool searchInA2DMatrixLeetcode(vector<vector<int>>& mat,int target){
    if(mat.empty()) return false;

    int n=mat.size();
    int m=mat[0].size();

    int low=0;
    int high=(n*m)-1;

    while(low<=high){
        int mid=low+(high-low)/2;
        int rowNo=mid/m;
        int colNo=mid%m;

        if(mat[rowNo][colNo]==target){
            return 1;
        }else if(mat[rowNo][colNo]<target){
            low=mid+1;
        }else{
            high=mid-1;
        }
    }
    return 0;
    // Time  : O(log(n*m)) — single binary search over the flattened matrix
    // Space : O(1)
}

bool searchInA2DMatrix2Leetcode(vector<vector<int>>& mat, int target) {
    int n = mat.size();
    int m = mat[0].size();
    int i = 0, j = m - 1;   // start from top-right corner

    while (i < n && j >= 0) {
        if (mat[i][j] == target) {                              // ✅ compare with target
            cout << "element found at index [" << i << "][" << j << "]\n";
            return true;
        }
        if (mat[i][j] > target) {
            j--;    // current element too large → move left
        } else {
            i++;    // current element too small → move down
        }
    }

    return false;   // ✅ target not found
    // Time  : O(n + m) — at most n steps down and m steps left
// Space : O(1)
}

class Solution {
private:
    int maxInd(vector<vector<int>>& mat, int mid) {
        int n = mat.size();
        int maxVal = 0, maxRow = 0;
        for (int i = 0; i < n; i++) {
            if (mat[i][mid] > maxVal) {
                maxRow = i;
                maxVal = mat[i][mid];
            }
        }
        return maxRow;
    }

public:
    vector<int> findPeakGrid(vector<vector<int>>& mat) {
        int m = mat[0].size();

        int low = 0, high = m - 1;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            int maxRowInd = maxInd(mat, mid);

            int left  = mid > 0   ? mat[maxRowInd][mid-1] : -1;  // ✅ column guard
            int right = mid < m-1 ? mat[maxRowInd][mid+1] : -1;  // ✅ column guard

            if (mat[maxRowInd][mid] > left && mat[maxRowInd][mid] > right) {
                return {maxRowInd, mid};
            } else if (mat[maxRowInd][mid] < left) {
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }
        return {-1, -1};
    }
};

