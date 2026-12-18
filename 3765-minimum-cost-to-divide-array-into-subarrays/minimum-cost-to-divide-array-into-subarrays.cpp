class Solution {
public:
    long long divide(vector<int>& pre, vector<int>& prec, int l, int r, int i, int k) {
        return 1LL * (pre[r] + 1LL*k*(i+1)) * (prec[r] - (l > 0 ? prec[l-1] : 0));
    }

    long long f(vector<int>& pre, vector<int>& prec, vector<vector<vector<int>>>& dp, int l, int r, int i, int k) {
        if (r == pre.size()) return divide(pre, prec, min(l, (int)pre.size()-1), r-1, i, k);

        if (dp[l][r][i] != -1) return dp[l][r][i];

        long long div = divide(pre, prec, l, r, i, k) + f(pre, prec, dp, r+1, r+1, i+1, k);
        long long lev = f(pre, prec, dp, l, r+1, i, k);

        return dp[l][r][i] = min(div, lev);
    }

    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        
        vector<long long> s(n+1, 0), c(n+1, 0);
        for (int i = 0; i < n; i++) {
            s[i+1] = s[i] + nums[i];
            c[i+1] = c[i] + cost[i];
        }

        vector<long long> f(n+1, LLONG_MAX);
        f[0] = 0;
        for (int i = 1; i <= n; i++) {
            for (int j = 0; j < i; j++) {
                long long val = f[j] + s[i] * (c[i] - c[j]) + 1LL * k * (c[n] - c[j]);
                f[i] = min(f[i], val);
            }
        }

        return f[n];
    }
};