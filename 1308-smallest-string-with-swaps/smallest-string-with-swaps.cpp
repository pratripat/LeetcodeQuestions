class UnionFind {
public:
    vector<int> parent;
    vector<int> rank;
    int totalsets;
    int n;

    // O(N)
    UnionFind(int n) {
        this->n = n;
        totalsets = n;
        parent.resize(n);
        rank.resize(n, 0);

        for (int i = 0; i < n; i++) parent[i] = i;
    }

    // O(a(N))
    int getparent(int u) {
        if (parent[u] == u) return u;
        return parent[u] = getparent(parent[u]);
    }

    // O(a(N))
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

    // O(N + NlogN) -> O(NlogN)
    unordered_map<int, string> getsets(string& s) {
        unordered_map<int, string> sets;

        for (int i = 0; i < n; i++) {
            sets[getparent(i)].push_back(s[i]);
        }

        for (int i = 0; i < sets.size(); i++) {
            sort(sets[i].begin(), sets[i].end());
        }

        return sets;
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        // O(N)
        UnionFind uf(n);

        // O(Ma(N))
        for (vector<int> pair : pairs) {
            uf.merge(pair[0], pair[1]);
        }

        // O(NlogN)
        unordered_map<int, string> sets = uf.getsets(s);
        string ans = s;
        int p;

        // O(N)
        for (int i = n-1; i >= 0; i--) {
            p = uf.getparent(i);
            ans[i] = sets[p].back();
            sets[p].pop_back();
        }

        return ans;
    }
};