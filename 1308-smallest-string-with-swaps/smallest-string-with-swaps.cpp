class UnionFind {
public:
    vector<int> parent;
    vector<int> rank;
    int totalsets;
    int n;

    UnionFind(int n) {
        this->n = n;
        totalsets = n;
        parent.resize(n);
        rank.resize(n, 0);

        for (int i = 0; i < n; i++) parent[i] = i;
    }

    int getparent(int u) {
        if (parent[u] == u) return u;
        return parent[u] = getparent(parent[u]);
    }

    void merge(int u, int v) {
        int pu = getparent(u);
        int pv = getparent(v);

        if (rank[pu] > rank[pv]) {
            parent[pv] = pu;
            rank[pu]++;
        } else {
            parent[pu] = pv;
            rank[pv]++;
        }

        totalsets--;
    }

    vector<vector<int>> getsets() {
        unordered_map<int, vector<int>> sets;

        for (int i = 0; i < n; i++) {
            sets[getparent(i)].push_back(i);
        }

        vector<vector<int>> vsets;
        for (const auto& [p, nodes] : sets) {
            vsets.push_back(nodes);
        }

        return vsets;
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        UnionFind uf(n);

        for (vector<int> pair : pairs) {
            uf.merge(pair[0], pair[1]);
        }

        vector<vector<int>> sets = uf.getsets();
        string ans = s;
        string cpy;
        for (vector<int> set : sets) {
            cpy.clear();
            for (int i : set) {
                cpy.push_back(s[i]);
            }
            sort(cpy.begin(), cpy.end());

            for (int i = 0; i < set.size(); i++) {
                ans[set[i]] = cpy[i];
            }
        }

        return ans;
    }
};