class Solution {
public:
    int r(vector<vector<int>>& land, vector<vector<int>>& vis, int i, int j) {
        if (j == land[0].size() || !land[i][j]) return j-1;

        vis[i][j] = 1;
        return r(land, vis, i, j+1);
    }

    int b(vector<vector<int>>& land, vector<vector<int>>& vis, int i, int j) {
        if (i == land.size() || !land[i][j]) return i-1;

        vis[i][j] = 1;
        return b(land, vis, i+1, j);
    }

    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int n = land.size();
        int m = land[0].size();

        vector<vector<int>> vis(n, vector<int>(m, 0));
        vector<vector<int>> rects;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (land[i][j] && !vis[i][j]) {
                    int right = r(land, vis, i, j+1);
                    int bottom = b(land, vis, i+1, j);
                    rects.push_back({i, j, bottom, right});
                    for (int y = i+1; y <= bottom; y++) {
                        for (int x = j+1; x <= right; x++) {
                            vis[y][x] = 1;
                        }
                    }
                }
            }
        }

        return rects;
    }
};