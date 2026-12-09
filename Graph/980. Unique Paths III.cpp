class Solution {
public:
    int n, m;
    int result = 0;
    int nonObstacles = 0;

    vector<vector<int>> directions{{1,0}, {-1,0}, {0,-1}, {0,1}};

    void backTrack(vector<vector<int>>& grid, int count, int i, int j) {

        // Check boundaries, obstacles and already visited cells
        if(i < 0 || i >= n || j < 0 || j >= m || grid[i][j] == -1) {
            return;
        }

        // On reaching the destination, check if all required cells are visited
        if(grid[i][j] == 2) {
            if(count == nonObstacles) {
                result++;
            }
            return;
        }

        // mark current cell as visited
        grid[i][j] = -1;

        // Explore all four adjacent directions
        for(auto& dir : directions) {
            int new_i = i + dir[0];
            int new_j = j + dir[1];

            backTrack(grid, count + 1, new_i, new_j);
        }

        // Backtrack: restore the original cell value
        grid[i][j] = 0;
    }

    int uniquePathsIII(vector<vector<int>>& grid) {
        n = grid.size();
        m = grid[0].size();

        int start_x = 0, start_y = 0;

        for(int i = 0; i < n; i++) {
            for(int j = 0; j < m; j++) {

                // Count all empty cells
                if(grid[i][j] == 0) {
                    nonObstacles++;
                }

                // Find the starting cell
                if(grid[i][j] == 1) {
                    start_x = i;
                    start_y = j;
                }
            }
        }

        nonObstacles++; // Include the starting cell

        backTrack(grid, 0, start_x, start_y);

        return result;
    }
};
