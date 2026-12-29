class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> pre(n, 0);

        for (const auto& e : edges)
            pre[e[1]] |= 1 << e[0];

        if (edges.empty()) {
            sort(score.begin(), score.end());
            int ans = 0;
            for (int i = 0; i < n; ++i)
                ans += score[i] * (i + 1);
            return ans;
        }

        const int full = (1 << n) - 1;
        vector<int> dp(full + 1, -1);
        dp[0] = 0;

        for (int mask = 0; mask < full; ++mask) {
            if (dp[mask] < 0)
                continue;

            int pos = __builtin_popcount(mask) + 1;
            int remaining = full ^ mask;
            int curr = dp[mask];

            while (remaining) {
                int bit = remaining & -remaining;
                remaining ^= bit;

                int i = __builtin_ctz(bit);

                if ((mask & pre[i]) == pre[i]) {
                    int next = mask | bit;
                    int profit = curr + score[i] * pos;

                    if (profit > dp[next])
                        dp[next] = profit;
                }
            }
        }

        return dp[full];
    }
};