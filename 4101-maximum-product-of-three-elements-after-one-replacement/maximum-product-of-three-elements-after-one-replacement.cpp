class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long ans = 1;
        int m = abs(nums[0]);
        int sm = abs(nums[1]);
        if (sm > m) {
            swap(m, sm);
        }

        for (int i = 2; i < nums.size(); i++) {
            if (abs(nums[i]) > m) {
                sm = m;
                m = abs(nums[i]);
            } else if (abs(nums[i]) > sm) {
                sm = abs(nums[i]);
            }
        }

        return 1LL * m * sm * 100000;
    }
};