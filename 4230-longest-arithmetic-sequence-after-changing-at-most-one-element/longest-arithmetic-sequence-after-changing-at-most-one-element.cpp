class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        
        vector<vector<int>> pre(n, vector<int>(2));
        vector<vector<int>> suf(n, vector<int>(2));

        pre[0] = {1, 0};
        int ans = 1, diff;
        for (int i = 1; i < n; i++) {
            diff = nums[i] - nums[i-1];

            if (i > 1 && pre[i-1][1] == diff) {
                pre[i] = {pre[i-1][0]+1, diff};
            } else {
                pre[i] = {2, diff};
            }
        
            ans = max(ans, pre[i][0]);
        }

        if (ans == n) return n;

        ans++;

        suf[n-1] = {1, 0};
        for (int i = n-2; i >= 0; i--) {
            diff = nums[i+1] - nums[i];

            if (i < n-2 && suf[i+1][1] == diff) {
                suf[i] = {suf[i+1][0]+1, diff};
            } else {
                suf[i] = {2, diff};
            }
        }

        for (int i = 1; i < n-1; i++) {
            diff = nums[i+1] - nums[i-1];

            if (diff % 2) continue;

            int d = diff / 2;

            if (pre[i-1][1] == d) {
                ans = max(ans, pre[i-1][0] + 2);
            }

            if (suf[i+1][1] == d) {
                ans = max(ans, suf[i+1][0] + 2);
            }

            if (pre[i-1][1] == d && suf[i+1][1] == d) {
                ans = max(ans, pre[i-1][0] + suf[i+1][0] + 1);
            }   
        }

        return ans;
    }
};