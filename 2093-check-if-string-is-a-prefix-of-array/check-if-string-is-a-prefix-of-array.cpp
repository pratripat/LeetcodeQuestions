class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string s2;
        for (string word : words) {
            s2 += word;
            if (s == s2) return true;
        }
        return false;
    }
};