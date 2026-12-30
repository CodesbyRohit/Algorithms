class Solution {
public:
    int minLights(vector<int>& lights) {
        const int n = lights.size();

        for (int i = 0; i < n; ++i) {
            int v = lights[i];
            if (v <= 0) continue;

            int l = max(0, i - v);
            int r = min(n - 1, i + v);

            lights[i] = 0;
            lights[l] = min(lights[l], -r - 1);
        }

        int reach = -1, ans = 0;

        for (int i = 0; i < n; ++i) {
            reach = max(reach, -lights[i] - 1);

            if (i > reach) {
                ++ans;
                reach = i + 2;
            }
        }

        return ans;
    }
};