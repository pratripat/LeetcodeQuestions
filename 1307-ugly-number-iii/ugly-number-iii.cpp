class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long lab = lcm((long long) a, (long long) b);
        long long lbc = lcm((long long) b, (long long) c);
        long long lca = lcm((long long) c, (long long) a);
        long long labc = lcm(lab, (long long) c);

        auto countUgly = [&](long long x) -> long long {
            return x / a + x / b + x / c - x / lab - x / lbc - x / lca + x / labc;
        };

        long long mid;
        long long low = 1; long long high = 2000000000LL;
        while (low < high) {
            mid = low + (high - low) / 2;
            if (countUgly(mid) >= n) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return (int)low;
    }
};