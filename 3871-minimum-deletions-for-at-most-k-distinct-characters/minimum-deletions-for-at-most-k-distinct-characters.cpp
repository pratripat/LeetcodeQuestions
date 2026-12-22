class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> hash(26, 0);
        int ans = 0;
        for (char c : s) {
            if (hash[c - 'a'] == 0) {
                ans++;
            }
            hash[c - 'a']++;
        }
        int removeable = max(ans-k, 0);
        ans = 0;
        sort(hash.begin(), hash.end());
        for (int i = 0; i < 26; i++) {
            if (hash[i] == 0) continue;
            if (removeable > 0) {
                removeable--;
                ans += hash[i];
            } else break;
        }
        return ans;
    }
};