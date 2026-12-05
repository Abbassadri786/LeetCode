class Solution {
public:
    int Row, Col;
    vector<vector<int>> directions{{0,1}, {1,0}, {0,-1}, {-1,0}};

    bool dfs(int i, int j, vector<vector<int>>& mat) {
        // Check boundaries, flooded or already visited cells
        if(i < 0 || i >= Row || j < 0 || j >= Col || mat[i][j] == 1) {
            return false;
        }

        // Successfully reached the bottom row
        if(i == Row - 1) {
            return true;
        }

        mat[i][j] = 1; // Mark as visited

        // Explore all four directions
        for(auto &dir : directions) {
            int new_i = i + dir[0];
            int new_j = j + dir[1];

            if(dfs(new_i, new_j, mat)) {
                return true;
            }
        }

        return false;
    }

    bool canCross(vector<vector<int>>& cells, int mid) {
        vector<vector<int>> mat(Row, vector<int>(Col, 0));

        // Flood all cells up to day mid + 1
        for(int i = 0; i <= mid; i++) {
            int x = cells[i][0] - 1;
            int y = cells[i][1] - 1;
            mat[x][y] = 1;
        }

        // Try crossing from every available cell in the top row
        for(int j = 0; j < Col; j++) {
            if(mat[0][j] == 0 && dfs(0, j, mat)) {
                return true;
            }
        }

        return false;
    }

    int latestDayToCross(int row, int col, vector<vector<int>>& cells) {
        Row = row;
        Col = col;

        int l = 0;
        int r = cells.size() - 1;
        int lastDay = 0;

        // Binary search for the latest possible crossing day
        while(l <= r) {
            int mid = l + (r - l) / 2;

            if(canCross(cells, mid)) {
                lastDay = mid + 1; // Convert index to actual day
                l = mid + 1;       // Try crossing on a later day
            }
            else {
                r = mid - 1;       // Try crossing on an earlier day
            }
        }

        return lastDay;
    }
};



//Time complexity: O(R × C × log(R × C))
// Space complexity: O(R × C)
