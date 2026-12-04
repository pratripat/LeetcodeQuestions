class UnionFind {
public:
    vector<int> parent, rank;

    UnionFind(int n) : parent(n), rank(n, 0) {
        iota(parent.begin(), parent.end(), 0);
    }

    int getparent(int u) {
        if (parent[u] == u) return u;
        return parent[u] = getparent(parent[u]);
    }

    void merge(int u, int v) {
        int pu = getparent(u);
        int pv = getparent(v);
        if (pu == pv) return;

        if (rank[pu] > rank[pv]) {
            parent[pv] = pu;
        } else if (rank[pu] < rank[pv]) {
            parent[pu] = pv;
        } else {
            parent[pv] = pu;
            rank[pu]++;
        }
    }
};

class Solution {
public:
    int minimumHammingDistance(vector<int>& source, vector<int>& target, vector<vector<int>>& allowedSwaps) {
        int n = source.size();
        UnionFind uf(n);

        for (const auto& pair : allowedSwaps) {
            uf.merge(pair[0], pair[1]);
        }

        unordered_map<int, unordered_map<int, int>> groups;
        for (int i = 0; i < n; i++) {
            groups[uf.getparent(i)][source[i]]++;
        }

        int hd = 0;
        for (int i = 0; i < n; i++) {
            int root = uf.getparent(i);

            if (groups[root][target[i]] > 0) {
                groups[root][target[i]]--;
            } else {
                hd++;
            }
        }

        return hd;
    }
};
