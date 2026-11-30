class UnionFind {
public:
    int n;
    vector<int> parent;
    vector<int> size;

    UnionFind(int n) {
        n = n;
        parent.resize(n);
        size.resize(n, 0);

        for (int i = 0; i < n; i++) parent[i] = i;
    }

    int getParent(int u) {
        if (parent[u] == u) return u;
        return parent[u] = getParent(parent[u]);
    }

    void merge(int u, int v) {
        int pu = getParent(u);
        int pv = getParent(v);

        if (pu == pv) return;

        if (size[u] > size[v]) {
            parent[pv] = pu;
            size[u]++;
        } else {
            parent[pu] = pv;
            size[v]++;
        }
    }
};

class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        UnionFind uf(n);
        
        vector<bool> out;
        for (const vector<int> request : requests) {
            int x = uf.getParent(request[0]);
            int y = uf.getParent(request[1]);

            bool check = true;
            if (x != y) {
                for (const vector<int> restriction : restrictions) {
                    int u = uf.getParent(restriction[0]);
                    int v = uf.getParent(restriction[1]);

                    if ((x == u && y == v) || (x == v && y == u)) {
                        check = false;
                        break;
                    }
                }
            }   

            if (check) {
                out.push_back(true);
                uf.merge(x, y);
            } else {
                out.push_back(false);
            }
        }

        return out;
    }
};
