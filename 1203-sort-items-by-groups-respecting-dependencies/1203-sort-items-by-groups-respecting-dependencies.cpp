class Solution {
    vector<int> topo(int cnt, vector<vector<int>>& adj, vector<int>& indeg) {
        vector<int> order;
        queue<int> q;
        for (int i = 0; i < cnt; i++)
            if (indeg[i] == 0) q.push(i);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            order.push_back(u);
            for (int v : adj[u])
                if (--indeg[v] == 0) q.push(v);
        }
        if ((int)order.size() != cnt) return {};
        return order;
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        for (int i = 0; i < n; i++)
            if (group[i] == -1) group[i] = m++;

        vector<vector<int>> itemAdj(n), groupAdj(m);
        vector<int> itemIn(n, 0), groupIn(m, 0);

        for (int i = 0; i < n; i++) {
            for (int b : beforeItems[i]) {
                itemAdj[b].push_back(i);
                itemIn[i]++;
                if (group[b] != group[i]) {
                    groupAdj[group[b]].push_back(group[i]);
                    groupIn[group[i]]++;
                }
            }
        }

        vector<int> itemOrder = topo(n, itemAdj, itemIn);
        if (itemOrder.empty()) return {};
        vector<int> groupOrder = topo(m, groupAdj, groupIn);
        if (groupOrder.empty()) return {};

        vector<vector<int>> bucket(m);
        for (int x : itemOrder) bucket[group[x]].push_back(x);

        vector<int> res;
        res.reserve(n);
        for (int g : groupOrder)
            for (int x : bucket[g]) res.push_back(x);
        return res;
    }
};