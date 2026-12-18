class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        vector<long long> preNum(n + 1, 0);
        vector<long long> preCost(n + 1, 0);

        for (int i = 0; i < n; i++) {
            preNum[i + 1] = preNum[i] + nums[i];
            preCost[i + 1] = preCost[i] + cost[i];
        }

        vector<long long> dp(n + 1, LLONG_MAX);
        dp[0] = 0;

        long long totalCost = preCost[n];

        for (int i = 1; i <= n; i++) {
            for (int j = 0; j < i; j++) {

                long long subCost =
                    preNum[i] * (preCost[i] - preCost[j]);

                long long extraCost = 0;

                if (j > 0) {
                    extraCost = 1LL * k * (totalCost - preCost[j]);
                }

                dp[i] = min(dp[i],
                            dp[j] + subCost + extraCost);
            }
        }

        return dp[n] + 1LL * k * totalCost;
    }
};