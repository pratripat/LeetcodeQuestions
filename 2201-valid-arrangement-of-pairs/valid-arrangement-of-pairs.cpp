class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        int n = pairs.size();

        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> deg;
        adj.reserve(n*2);
        deg.reserve(n*2);
        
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
        eulerian.reserve(n + 1);
        stack<int> st;
        st.push(startnode);
        while (!st.empty()) {
            int node = st.top();
            auto& out = adj[node];
            if (!out.empty()) {
                int adjnode = out.back();
                out.pop_back();
                st.push(adjnode);
            } else {
                eulerian.push_back(node);
                st.pop();
            }
        }

        vector<vector<int>> ans;
        for (int i = eulerian.size()-1; i > 0; i--) {
            ans.push_back({eulerian[i], eulerian[i-1]});
        }

        return ans;
    }
};