class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);

        // Mark coverage of existing bulbs
        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);

                diff[l]++;
                diff[r + 1]--;
            }
        }

        int ans = 0;
        int active = 0;

        // Greedily cover unlit positions
        for (int i = 0; i < n; i++) {
            active += diff[i];

            if (active == 0) {
                ans++;

                // Place bulb at i+1 if possible
                int pos = min(i + 1, n - 1);
                int r = min(n - 1, pos + 1);

                active++;
                diff[r + 1]--;
            }
        }

        return ans;
    }
};