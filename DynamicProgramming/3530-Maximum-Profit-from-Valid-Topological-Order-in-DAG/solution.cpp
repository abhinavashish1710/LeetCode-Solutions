class Solution {
public:
    long long maxProfit(int n, vector<vector<int>>& edges,
                        vector<int>& score) {

        // Store prerequisites of every node
        vector<int> pre(n, 0);

        for (auto& e : edges) {
            int u = e[0];
            int v = e[1];

            pre[v] |= (1 << u);
        }

        int total = 1 << n;

        // dp[mask] = maximum profit for processed nodes
        vector<long long> dp(total, -1);

        dp[0] = 0;

        // Explore all possible subsets
        for (int mask = 0; mask < total; mask++) {

            if (dp[mask] == -1) {
                continue;
            }

            int position = __builtin_popcount(
                (unsigned int)mask
            ) + 1;

            // Try processing every unprocessed node
            for (int i = 0; i < n; i++) {

                // Skip already processed nodes
                if (mask & (1 << i)) {
                    continue;
                }

                // Check whether all prerequisites are processed
                if ((mask & pre[i]) == pre[i]) {

                    int newMask = mask | (1 << i);

                    long long profit =
                        dp[mask] + 1LL * score[i] * position;

                    dp[newMask] = max(dp[newMask], profit);
                }
            }
        }

        return dp[total - 1];
    }
};
