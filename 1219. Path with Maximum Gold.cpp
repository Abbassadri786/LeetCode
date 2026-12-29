class Solution {
public:
    int n, m;

    vector<vector<int>> directions = {{0,-1}, {0,1}, {-1,0}, {1,0}};

    int dfs(int i, int j, vector<vector<int>>& grid) {

        // Invalid cell or no gold available
        if(i < 0 || i >= n || j < 0 || j >= m || grid[i][j] == 0) {
            return 0;
        }

        // Store current gold and mark cell visited
        int gold = grid[i][j];
        grid[i][j] = 0;

        int maxi = 0;

        // Explore all four directions
        for(auto &dir : directions) {
            int new_i = i + dir[0];
            int new_j = j + dir[1];

            maxi = max(maxi, dfs(new_i, new_j, grid));
        }

        // Backtrack: restore original gold
        grid[i][j] = gold;

        // Return current gold + best possible next path
        return gold + maxi;
    }

    int getMaximumGold(vector<vector<int>>& grid) {
        n = grid.size();
        m = grid[0].size();

        int maxSum = 0;

        // Try every cell as a starting point
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < m; j++) {

                if(grid[i][j] != 0) {
                    maxSum = max(maxSum, dfs(i, j, grid));
                }
            }
        }

        return maxSum;
    }
};
