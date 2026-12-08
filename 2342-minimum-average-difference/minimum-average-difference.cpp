class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        vector<long long> prefix(n);
        vector<long long> suffix(n);

        prefix[0] = nums[0];
        for (int i = 1; i < n; i++) {
            prefix[i] = prefix[i-1] + nums[i];
        }
        suffix[n-1] = nums[n-1];
        for (int i = n-2; i >= 0; i--) {
            suffix[i] = suffix[i+1] + nums[i];
        }

        long long minDiff = LLONG_MAX;
        long long d;
        int ind = 0;
        for (int i = 0; i < n; i++) {
            if (i < n-1) {
                d = abs(prefix[i] / (i+1) - suffix[i+1] / (n-i-1));
            } else {
                d = prefix[i] / (i+1);
            }

            if (d < minDiff) {
                minDiff = d;
                ind = i;
            }
        }

        return ind;
    }
};