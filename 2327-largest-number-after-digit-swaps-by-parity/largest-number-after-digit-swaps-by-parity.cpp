class Solution {
public:
    int largestInteger(int num) {
        string mask;
        
        vector<int> odds(5);
        vector<int> evens(5);

        int oi = -1;
        int ei = -1;
        
        int d;
        while (num > 0) {
            d = num % 10;
            mask.push_back('0' + d%2);
            num /= 10;

            if (d%2) {
                odds[d / 2]++;
                oi = max(oi, d/2);
            } else {
                evens[d / 2]++;
                ei = max(ei, d/2);
            }
        }

        int n = mask.size();
        int ans = 0;
        for (int i = 0; i < n; i++) {
            ans *= 10;
            if (mask[n-i-1] == '1') {
                ans += oi*2 + 1;
                odds[oi]--;
                while (oi > 0 && odds[oi] == 0) oi--;
            } else {
                ans += ei*2;
                evens[ei]--;
                while (ei > 0 && evens[ei] == 0) ei--;
            }
        }

        return ans;
        
        return d;
    }
};