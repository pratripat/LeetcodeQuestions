class Solution {
public:
    string resultingString(string s) {
        stack<int> st;
        for (char c : s) {
            int a = c - 'a';
            if (!st.empty()) {
                int b = st.top();
                if (abs(b - a) == 1 || abs(b - a) == 25) {
                    st.pop();
                    continue;
                }
            }
            st.push(a);
        }
        string ans(st.size(), '.');
        int i = st.size() - 1;
        while (!st.empty()) {
            ans[i--] = 'a'+st.top();
            st.pop();
        }
        return ans;
    }
};