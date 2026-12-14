class Solution {
public:
    long long count(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        vector<vector<int>> dp = grid;
        long long ans = 0;

        for (int r = m - 2; r >= 0; --r) {
            for (int c = 1; c < n - 1; ++c) {
                if (grid[r][c]) {
                    dp[r][c] = 1 + min({
                        dp[r + 1][c - 1],
                        dp[r + 1][c],
                        dp[r + 1][c + 1]
                    });
                    ans += dp[r][c] - 1;
                }
            }
        }

        return ans;
    }

    int countPyramids(vector<vector<int>>& grid) {
        long long ans = count(grid);

        reverse(grid.begin(), grid.end());   // count inverse pyramids
        ans += count(grid);

        return (int)ans;
    }
};