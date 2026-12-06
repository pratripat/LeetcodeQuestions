class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        int n = pairs.size();

        unordered_map<int, deque<int>> adj;
        unordered_map<int, int> indegree, outdegree;

        for (const auto& pair : pairs) {
            adj[pair[0]].push_back(pair[1]);
            indegree[pair[1]]++;
            outdegree[pair[0]]++;
        }

        vector<int> eulerian;

        function<void(int)> visit = [&](int node) {
            while (!adj[node].empty()) {
                int adjnode = adj[node].front();
                adj[node].pop_front();
                visit(adjnode);
            }
            eulerian.push_back(node);
        };

        int startnode = -1;
        for (const auto& [node, od] : outdegree) {
            if (od - indegree[node] == 1) {
                startnode = node;
                break;
            }
        }

        if (startnode == -1) {
            startnode = pairs[0][0];
        }

        visit(startnode);

        reverse(eulerian.begin(), eulerian.end());

        vector<vector<int>> ans;
        for (int i = 1; i < eulerian.size(); i++) {
            ans.push_back({eulerian[i-1], eulerian[i]});
        }

        return ans;
    }
};