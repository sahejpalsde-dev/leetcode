class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 2, 0);
        for (int i = 0; i < n; i++) {
            int v = lights[i];
            if (v > 0) {
                diff[max(0, i - v)]++;
                diff[min(n - 1, i + v) + 1]--;
            }
        }
        vector<bool> lit(n);
        int cur = 0;
        for (int i = 0; i < n; i++) {
            cur += diff[i];
            lit[i] = cur > 0;
        }

        int ans = 0;
        for (int i = 0; i < n; ) {
            if (lit[i]) { i++; continue; }
            ans++;
            i += 3;   // new bulb at i+1 covers i, i+1, i+2
        }
        return ans;
    }
};