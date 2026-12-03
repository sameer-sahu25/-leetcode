class Solution {
public:
    vector<int> topoSort(vector<vector<int>>& graph,
                         vector<int> indegree) {
        queue<int> q;

        for (int i = 0; i < graph.size(); i++) {
            if (indegree[i] == 0)
                q.push(i);
        }

        vector<int> order;

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            order.push_back(node);

            for (int nxt : graph[node]) {
                if (--indegree[nxt] == 0)
                    q.push(nxt);
            }
        }

        if (order.size() != graph.size())
            return {};

        return order;
    }

    vector<int> sortItems(int n, int m,
                          vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Assign unique groups to -1 items
        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = m++;
        }

        vector<vector<int>> itemGraph(n);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupGraph(m);
        vector<int> groupIndegree(m, 0);

        // Build graphs
        for (int curr = 0; curr < n; curr++) {
            for (int prev : beforeItems[curr]) {

                itemGraph[prev].push_back(curr);
                itemIndegree[curr]++;

                int g1 = group[prev];
                int g2 = group[curr];

                if (g1 != g2) {
                    groupGraph[g1].push_back(g2);
                    groupIndegree[g2]++;
                }
            }
        }

        // Topological sort groups
        vector<int> groupOrder =
            topoSort(groupGraph, groupIndegree);

        if (groupOrder.empty())
            return {};

        // Topological sort items
        vector<int> itemOrder =
            topoSort(itemGraph, itemIndegree);

        if (itemOrder.empty())
            return {};

        // Group items according to item order
        unordered_map<int, vector<int>> groupedItems;

        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        // Build answer using group order
        vector<int> ans;

        for (int grp : groupOrder) {
            for (int item : groupedItems[grp]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};

