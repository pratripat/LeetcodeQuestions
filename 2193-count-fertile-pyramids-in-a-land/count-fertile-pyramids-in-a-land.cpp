class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();

        vector<int> next = grid[n-1];
        vector<int> curr(m);

        int c = 0;

        for (int i = n-2; i >= 0; i--) {
            for (int j = 0; j < m; j++) {
                if (j == m-1 || j == 0 || !grid[i][j]) curr[j] = grid[i][j];
                else {
                    curr[j] = 1 + min({
                        next[j-1], next[j], next[j+1]
                    });
                    c += curr[j]-1;
                }
            }
            next = curr;
        }

        next = grid[0];
        for (int i = 1; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (j == m-1 || j == 0 || !grid[i][j]) curr[j] = grid[i][j];
                else {
                    curr[j] = 1 + min({
                        next[j-1], next[j], next[j+1]
                    });
                    c += curr[j] - 1;
                }
            }
            next = curr;
        }

        return c;
    }
};