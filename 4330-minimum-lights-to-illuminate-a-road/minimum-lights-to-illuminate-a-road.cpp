class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();

        for (int i = 0; i < n; ++i) {
            int v = lights[i] & 131071;
            if (!v) continue;

            int l = max(0, i - v);
            int r = min(n - 1, i + v);

        }

        vector<int> end(n, -1);

        for (int i = 0; i < n; ++i) {
            if (lights[i] == 0) continue;

            int l = max(0, i - lights[i]);
            int r = min(n - 1, i + lights[i]);

            end[l] = max(end[l], r);
        }

        int reach = -1, ans = 0;

        for (int i = 0; i < n; ++i) {
            reach = max(reach, end[i]);

            if (i > reach) {
                ++ans;
                reach = i + 2;
            }
        }

        return ans;
    }
};