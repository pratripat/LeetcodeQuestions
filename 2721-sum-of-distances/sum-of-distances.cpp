class Solution {
public:
    vector<long long> distance(vector<int>& nums) {
        unordered_map<int, vector<long long>> mpp;

        for (int i = 0; i < nums.size(); i++) {
            if (mpp[nums[i]].size() > 0) mpp[nums[i]].push_back(mpp[nums[i]].back() + i);
            else mpp[nums[i]].push_back(i);
        }

        vector<long long> ans(nums.size());
        for (const auto& [num, prefix] : mpp) {
            int n = prefix.size();
            for (int i = 0; i < n; i++) {
                long long x = 0;
                long long ind = prefix[i];
                if (i > 0) {
                    ind -= prefix[i-1];
                    x += i*ind - prefix[i-1];
                } 
                if (i < n-1) {
                    x += (prefix[n-1] - prefix[i]) - (n - i - 1)*ind;
                }
                ans[ind] = x;
            }

        }

        return ans;
    }
};