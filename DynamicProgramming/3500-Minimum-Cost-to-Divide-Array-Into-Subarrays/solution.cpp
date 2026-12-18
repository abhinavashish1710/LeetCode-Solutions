class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        vector<long long> prefixNums(n + 1, 0);
        vector<long long> prefixCost(n + 1, 0);

        // Calculate prefix sums
        for (int i = 0; i < n; i++) {
            prefixNums[i + 1] = prefixNums[i] + nums[i];
            prefixCost[i + 1] = prefixCost[i] + cost[i];
        }

        // dp[i] = minimum cost to divide suffix starting at i
        vector<long long> dp(n + 1, LLONG_MAX);

        dp[n] = 0;

        // Process from right to left
        for (int i = n - 1; i >= 0; i--) {

            for (int j = i; j < n; j++) {

                long long numSum = prefixNums[j + 1];

                long long costSum =
                    prefixCost[j + 1] - prefixCost[i];

                long long extraCost =
                    k * (prefixCost[n] - prefixCost[i]);

                long long total =
                    numSum * costSum + extraCost + dp[j + 1];

                dp[i] = min(dp[i], total);
            }
        }

        return dp[0];
    }
};
