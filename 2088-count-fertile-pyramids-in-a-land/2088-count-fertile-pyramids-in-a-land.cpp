class Solution {
    int count(vector<vector<int>>& g) {
        int m = g.size(), n = g[0].size();
        vector<vector<int>> dp(m + 1, vector<int>(n + 2, 0));
        int total = 0;
        for (int i = m - 1; i >= 0; i--) {
            for (int j = 0; j < n; j++) {
                if (!g[i][j]) continue;
                // columns shifted by 1 so j-1 and j+1 are always valid
                int v = 1 + min({dp[i + 1][j], dp[i + 1][j + 1], dp[i + 1][j + 2]});
                dp[i][j + 1] = v;
                total += v - 1;
            }
        }
        return total;
    }

public:
    int countPyramids(vector<vector<int>>& grid) {
        int res = count(grid);
        reverse(grid.begin(), grid.end());
        res += count(grid);
        return res;
    }
};