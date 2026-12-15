class Solution {
public:
    int r(vector<vector<int>>& land, int i, int j) {
        if (j == land[0].size() || !land[i][j]) return j-1;

        land[i][j] = 0;
        return r(land, i, j+1);
    }

    int b(vector<vector<int>>& land, int i, int j) {
        if (i == land.size() || !land[i][j]) return i-1;

        land[i][j] = 0;
        return b(land, i+1, j);
    }

    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int n = land.size();
        int m = land[0].size();

        vector<vector<int>> rects;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (land[i][j]) {
                    int right = r(land, i, j+1);
                    int bottom = b(land, i+1, j);
                    rects.push_back({i, j, bottom, right});
                    for (int y = i+1; y <= bottom; y++) {
                        for (int x = j+1; x <= right; x++) {
                            land[y][x] = 0;
                        }
                    }
                }
            }
        }

        return rects;
    }
};