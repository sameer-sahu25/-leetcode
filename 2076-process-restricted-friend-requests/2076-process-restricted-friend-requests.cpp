class Solution {
public:
    vector<int> parent, rank_;

    int find(int x) {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) return;

        if (rank_[a] < rank_[b])
            swap(a, b);

        parent[b] = a;

        if (rank_[a] == rank_[b])
            rank_[a]++;
    }

    vector<bool> friendRequests(
        int n,
        vector<vector<int>>& restrictions,
        vector<vector<int>>& requests
    ) {
        parent.resize(n);
        rank_.assign(n, 0);

        for (int i = 0; i < n; i++)
            parent[i] = i;

        vector<bool> ans;

        for (auto &req : requests) {
            int u = req[0];
            int v = req[1];

            int ru = find(u);
            int rv = find(v);

            bool possible = true;

            if (ru != rv) {
                for (auto &r : restrictions) {
                    int rx = find(r[0]);
                    int ry = find(r[1]);

                    if ((rx == ru && ry == rv) ||
                        (rx == rv && ry == ru)) {
                        possible = false;
                        break;
                    }
                }
            }

            ans.push_back(possible);

            if (possible)
                unite(ru, rv);
        }

        return ans;
    }
};