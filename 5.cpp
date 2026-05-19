#include<iostream>
#include<vector>
#include<map>
#include<unordered_map>
#include<algorithm>
#include<climits>
#include<unordered_set>
using namespace std;

//best time to buy and sell a stock
int maxProfit(vector<int>& prices) {
    int min=INT_MAX;
    int profit=0;
    for(int i=0;i<prices.size();i++){
        if(prices[i]<min){
            min=prices[i];
        }else{
            int currProfit=prices[i]-min;
            profit=max(currProfit,profit);
        }
    }
    return profit;
}

vector<int> leaderInArray(vector<int> arr,int n){
    vector<int> ans;
    ans.push_back(arr[n-1]);
    int maxi=arr[n-1];
    for(int i=n-2;i>=0;i--){
        if(arr[i]>maxi){
            maxi=arr[i];
            ans.push_back(arr[i]);
        }
    }
    return ans;
}

vector<int> rearrangeArrayEle(vector<int>& arr,int n){
    int posInd=0;
    int negInd=1;
    vector<int> ans(n,0);
    for(int i=0;i<n;i++){
        if(arr[i]>0){
            ans[posInd]=arr[i];
            posInd=posInd+2;
        }else{
            ans[negInd]=arr[i];
            negInd=negInd+2;
        }
    }
    return ans;
}
//if positives and negatives are not equal then we fall back to brute force and thus make two arrays pos[] and neg[] storing positive and negative elements and then join them into another answer array

void nextPermutation(vector<int>& nums) {
        int ind=-1;
        int n=nums.size();
        for(int i=n-2;i>=0;i--){
            if(nums[i]<nums[i+1]){
                ind=i;
                break;
            }
        }

        if(ind==-1){
            reverse(nums.begin(),nums.end());
            return;
        }
        for(int i=n-1;i>=ind;i--){
            if(nums[i]>nums[ind]){
                swap(nums[i],nums[ind]);
                break;
            }
        }

        reverse(nums.begin()+ind+1,nums.end());
}

int longestConsecutiveSequence(vector<int>& arr,int n){
    if(n==0) return 0;

    int longest=1;
    unordered_set<int> st;
    for(int i=0;i<n;i++){
        st.insert(arr[i]);
    }

    for(auto it:st){
        if(st.find(it-1) == st.end()){
            int cnt=1;
            int x=it;
            while(st.find(x+1)!=st.end()){
                x=x+1;
                cnt++;
            }
            longest=max(cnt,longest); 
        }
    }
    return longest;
}

void rotateMatrix90(vector<vector<int>>& mat){
    int n=mat.size();
    int m=mat[0].size();
    for(int i=0;i<n;i++){
        for(int j=i;j<m;j++){
            swap(mat[i][j],mat[j][i]);
        }
    }
    for(int i=0;i<n;i++){
        reverse(mat[i].begin(),mat[i].end());
    }
}

void markRow(vector<vector<int>>& mat, int i,int m){
    for(int j=0;j<m;j++){
        if(mat[i][j]!=0){
            mat[i][j]=-1;
        }
    }
}
void markCol(vector<vector<int>>& mat, int j,int n){
    for(int i=0;i<n;i++){
        if(mat[i][j]!=0){
            mat[i][j]=-1;
        }
    }
}

void SetMat0Brute(vector<vector<int>>& mat){
    int n=mat.size();
    int m=mat[0].size();
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(mat[i][j]==0){
                markRow(mat,i,m);
                markCol(mat,j,n);
            }
        }
    }

    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(mat[i][j]==-1){
                mat[i][j]=0;
            }
        }
    }
}

void setMatrix0Optimal(vector<vector<int>>& mat){
    int n=mat.size();
    int m=mat[0].size();
    int colMark0=1;
    // int col[m]; matrix[0][....]
    // int row[n]; matrix[...][0]
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(mat[i][j]==0){
                //set Ith row to 0 and Jth col to 0

                //set jth col
                if(j==0){
                    colMark0=0;
                }else{
                    mat[0][j]=0;
                }

                //set ith row
                mat[i][0]=0;
            }
        }
    }

    for(int i=1;i<n;i++){
        for(int j=1;j<m;j++){
            if(mat[i][j]!=0){
                //check for col & row
                if(mat[0][j]==0 || mat[i][0]==0){
                    mat[i][j]=0;
                }
            }
        }
    }

    if(mat[0][0]==0){
        for(int j=0;j<m;j++){
            mat[0][j]=0;
        }
    }

    if(colMark0==0){
        for(int i=0;i<n;i++){
            mat[i][0]=0;
        }
    }
}

vector<int> spiralOrder(vector<vector<int>>& matrix) {
        int n=matrix.size();
        int m=matrix[0].size();
        vector<int> ans;
        int top=0;
        int bottom=n-1;
        int left=0;
        int right=m-1;

        while(top<=bottom && left<=right){
            for(int j=left;j<=right;j++){
                ans.push_back(matrix[top][j]);
            }
            top++;

            for(int i=top;i<=bottom;i++){
                ans.push_back(matrix[i][right]);
            }
            right--;

            if(top<=bottom){
                for(int j=right;j>=left;j--){
                    ans.push_back(matrix[bottom][j]);
                }
                bottom--;
            }

            if(left<=right){
                for(int i=bottom;i>=top;i--){
                    ans.push_back(matrix[i][left]);
                }
                left++;
            }
        }
        return ans;
}

class Solution {
public:
    bool check(vector<int>& nums) {
        int n = nums.size();
        int dropCount = 0;

        for (int i = 1; i < n; i++) {
            if (nums[i] < nums[i - 1]) {
                dropCount++;
            }
        }

        // Also check the wrap-around (last element vs first)
        if (nums[n - 1] > nums[0]) {
            dropCount++;
        }

        // A valid rotated sorted array has at most 1 drop point
        return dropCount <= 1;
    }
};