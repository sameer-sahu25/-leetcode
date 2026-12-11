class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int m = s.size(), n = t.size();

        vector<int> pref(m + 1, INT_MAX);
        pref[0] = -1;

        int p = 0;

        for (int i = 0; i < m; i++) {
            while (p < n && t[p] != s[i]) p++;

            if (p == n) break;

            pref[i + 1] = p;
            p++;
        }

        vector<int> suff(m + 1, -1);
        suff[m] = n;

        p = n - 1;

        for (int i = m - 1; i >= 0; i--) {
            while (p >= 0 && t[p] != s[i]) p--;

            if (p < 0) break;

            suff[i] = p;
            p--;
        }

        for (int i = 0; i < m; i++) {
            if (pref[i] == INT_MAX) continue;
            if (suff[i + 1] == -1) continue;

            if (pref[i] + 1 < suff[i + 1]) {
                return true;
            }
        }

        return false;
    }
};