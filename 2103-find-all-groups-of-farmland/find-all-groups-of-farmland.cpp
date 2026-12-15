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
                    int y = i;
                    int x = j;                    
                    for (y = i; y < n && land[y][j]; y++) {
                        for (x = j; x < m && land[y][x]; x++) {
                            land[y][x] = 0;
                        }
                    }
                    rects.push_back({i, j, y-1, x-1});
                }
            }
        }

        return rects;
    }
};