class Solution {
    vector<int> par;

    int find(int x) {
        while (par[x] != x) {
            par[x] = par[par[x]];
            x = par[x];
        }
        return x;
    }

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        par.resize(n);
        iota(par.begin(), par.end(), 0);

        vector<bool> res;
        res.reserve(requests.size());

        for (auto& r : requests) {
            int pu = find(r[0]), pv = find(r[1]);
            if (pu == pv) {
                res.push_back(true);
                continue;
            }
            bool ok = true;
            for (auto& d : restrictions) {
                int px = find(d[0]), py = find(d[1]);
                if ((px == pu && py == pv) || (px == pv && py == pu)) {
                    ok = false;
                    break;
                }
            }
            if (ok) par[pu] = pv;
            res.push_back(ok);
        }
        return res;
    }
};