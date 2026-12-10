class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> mpp;
        for (int i = 0; i < nums.size(); i++) {
            mpp[nums[i]] = i;
        }

        for (const auto& op : operations) {
            mpp[op[1]] = mpp[op[0]];
            mpp.erase(op[0]);
            nums[mpp[op[1]]] = op[1];   
        }

        return nums;

        // vector<int> ans(nums.size());
        // for (const auto& [n, i] : mpp) {
        //     ans[i] = n;
        // }

        // return ans;
    }
};