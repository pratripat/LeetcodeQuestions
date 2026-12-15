class Solution {
public:
    vector<pair<int, int>> dirs = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};

    bool dfs(vector<vector<int>>& grid1, vector<vector<int>>& grid2, int i, int j) {
        if (i < 0 || j < 0 || i == grid1.size() || j == grid1[0].size() || !(grid2[i][j] == 1)) return true;

        grid2[i][j] = 2;

        bool ans = true;
        for (const auto& [di, dj] : dirs) {
            ans &= dfs(grid1, grid2, i+di, j+dj);
        }

        return ans & grid1[i][j];
    }

    int countSubIslands(vector<vector<int>>& grid1, vector<vector<int>>& grid2) {
        int n = grid1.size();
        int m = grid1[0].size();

        int c = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (grid2[i][j] == 1) {
                    if (dfs(grid1, grid2, i, j)) {
                        c++;
                    }
                }
            }
        }
        
        return c;
    }
};