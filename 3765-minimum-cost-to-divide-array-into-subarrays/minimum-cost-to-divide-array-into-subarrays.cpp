class Solution {
public:
    struct Line {
        long long m, b;

        long long query(long long x) {
            return m * x + b;
        }
    };

    bool bad(Line a, Line b, Line c) {
        return (b.b - a.b)*(b.m - c.m) >= (c.b - b.b)*(a.m - b.m);
    }

    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        
        vector<long long> s(n+1, 0), c(n+1, 0);
        for (int i = 0; i < n; i++) {
            s[i+1] = s[i] + nums[i];
            c[i+1] = c[i] + cost[i];
        }

        vector<long long> dp(n+1, 0);
        deque<Line> dq;
        dq.push_back({-c[0], dp[0]});
        for (int i = 1; i <= n; i++) {
            long long x = s[i] + k;

            while (dq.size() > 1 && dq[0].query(x) >= dq[1].query(x)) dq.pop_front();

            dp[i] = s[i]*c[i] + 1LL * k * c[n] + dq.front().query(x);

            Line nw = {-c[i], dp[i]};

            while (dq.size() >= 2 && bad(dq[dq.size() - 2], dq.back(), nw)) {
                dq.pop_back();
            }

            dq.push_back(nw);
        }

        return dp[n];
    }
};