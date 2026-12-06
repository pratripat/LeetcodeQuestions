class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> deg;
        
        for (const auto& pair : pairs) {
            adj[pair[0]].push_back(pair[1]);
            deg[pair[0]]++;
            deg[pair[1]]--;
        }

        int startnode = pairs[0][0];
        for (const auto& [node, d] : deg) {
            if (d == 1) {
                startnode = node;
                break;
            }
        }

        vector<int> eulerian;
        vector<int> st;
        st.push_back(startnode);
        while (!st.empty()) {
            int node = st.back();
            auto& out = adj[node];
            if (!out.empty()) {
                int adjnode = out.back();
                out.pop_back();
                st.push_back(adjnode);
            } else {
                eulerian.push_back(node);
                st.pop_back();
            }
        }

        vector<vector<int>> ans;
        for (int i = eulerian.size()-1; i > 0; i--) {
            ans.push_back({eulerian[i], eulerian[i-1]});
        }

        return ans;
    }
};