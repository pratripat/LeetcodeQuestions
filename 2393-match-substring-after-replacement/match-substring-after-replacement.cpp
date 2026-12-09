class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int n = s.size();
        int m = sub.size();

        unordered_map<char, unordered_set<char>> mps;
        for (const auto& mapping : mappings) {
            mps[mapping[0]].insert(mapping[1]);
        }

        for (int i = 0; i < n-m+1; i++) {
            for (int j = i; j < i+m; j++) {
                if (s[j] != sub[j-i] && mps[sub[j-i]].find(s[j]) == mps[sub[j-i]].end()) {
                    break;
                }
                if (j == i+m-1) return true;
            }
        }

        return false;
    }
}; 