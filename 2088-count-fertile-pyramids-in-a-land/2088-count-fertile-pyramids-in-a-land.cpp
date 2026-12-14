
class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        auto solve = [&](bool inverse) {
            vector<vector<int>> dp = grid;
            int count = 0;

            if (!inverse) {
                // Normal pyramids: bottom to top
                for (int r = m - 2; r >= 0; r--) {
                    for (int c = 1; c < n - 1; c++) {
                        if (grid[r][c] == 1) {
                            dp[r][c] = 1 + min({
                                dp[r+1][c-1],
                                dp[r+1][c],
                                dp[r+1][c+1]
                            });

                            count += dp[r][c] - 1;
                        }
                    }
                }
            } else {
                // Inverse pyramids: top to bottom
                for (int r = 1; r < m; r++) {
                    for (int c = 1; c < n - 1; c++) {
                        if (grid[r][c] == 1) {
                            dp[r][c] = 1 + min({
                                dp[r-1][c-1],
                                dp[r-1][c],
                                dp[r-1][c+1]
                            });

                            count += dp[r][c] - 1;
                        }
                    }
                }
            }

            return count;
        };

        return solve(false) + solve(true);
    }
};
