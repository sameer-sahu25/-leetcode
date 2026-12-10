class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        const long long MOD = 1000000007;
        const long long BASE = 911382323;

        int n = s.size();
        int m = sub.size();

        vector<vector<bool>> can(128, vector<bool>(128, false));

        for (auto &v : mappings)
            can[v[0]][v[1]] = true;

        vector<long long> power(max(n, m) + 1, 1);

        for (int i = 1; i < power.size(); i++)
            power[i] = (power[i - 1] * BASE) % MOD;

        auto buildHash = [&](const string &str) {
            vector<long long> h(str.size() + 1, 0);

            for (int i = 0; i < str.size(); i++) {
                h[i + 1] = (h[i] * BASE + str[i]) % MOD;
            }
            return h;
        };

        auto hs = buildHash(s);
        auto hp = buildHash(sub);

        auto getHash = [&](const vector<long long> &h, int l, int r) {
            long long val =
                (h[r + 1] - h[l] * power[r - l + 1]) % MOD;

            if (val < 0) val += MOD;
            return val;
        };

        auto equalSegment = [&](int ps, int ss, int len) {
            return getHash(hp, ps, ps + len - 1) ==
                   getHash(hs, ss, ss + len - 1);
        };

        for (int start = 0; start + m <= n; start++) {

            int pos = 0;

            while (pos < m) {

                if (sub[pos] == s[start + pos] ||
                    can[sub[pos]][s[start + pos]]) {
                    pos++;
                    continue;
                }

                break;
            }

            if (pos == m)
                return true;
        }

        return false;
    }
};