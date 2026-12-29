class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges,
                  vector<int>& score) {

        vector<int> pre(n, 0), adj(n, 0);
        vector<int> order(n);

        iota(order.begin(), order.end(), 0);

        sort(order.begin(), order.end(), [&](int a, int b) {
            return score[a] < score[b];
        });

        for (auto& e : edges) {
            pre[e[1]] |= 1 << e[0];
            adj[e[0]] |= 1 << e[1];
        }

        int full = (1 << n) - 1;

        int mask = 0, upper = 0;
        bool valid = true;

        for (int p = 0; p < n; ++p) {
            int u = order[p];

            upper += score[u] * (p + 1);

            if ((mask & pre[u]) != pre[u])
                valid = false;

            mask |= 1 << u;
        }

        if (valid)
            return upper;

        for (int k = 0; k < n; ++k)
            for (int i = 0; i < n; ++i)
                if (adj[i] & (1 << k))
                    adj[i] |= adj[k];

        int forcedLoss = 0;
        vector<int> lower(n, 0);

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (score[j] >= score[i])
                    continue;

                if (adj[i] & (1 << j))
                    forcedLoss += score[i] - score[j];
                else
                    lower[i] |= 1 << j;
            }
        }

        unordered_map<int, int> memo;

        auto dfs = [&](auto&& self, int rem) -> int {
            if (!rem)
                return 0;

            auto it = memo.find(rem);
            if (it != memo.end())
                return it->second;

            int best = INT_MAX;

            for (int i : order) {
                int bit = 1 << i;

                if (!(rem & bit) || (pre[i] & rem))
                    continue;

                int conflict = lower[i] & rem;

                if (!conflict) {
                    int ans = self(self, rem ^ bit);
                    memo[rem] = ans;
                    return ans;
                }

                int loss = 0;

                while (conflict) {
                    int j = __builtin_ctz(conflict);
                    conflict &= conflict - 1;
                    loss += score[i] - score[j];
                }

                if (loss >= best)
                    continue;

                best = min(best,
                           loss + self(self, rem ^ bit));
            }

            memo[rem] = best;
            return best;
        };

        return upper - forcedLoss - dfs(dfs, full);
    }
};