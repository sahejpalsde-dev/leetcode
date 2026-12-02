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
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        par.resize(n);
        iota(par.begin(), par.end(), 0);

        for (auto& p : pairs) {
            int a = find(p[0]), b = find(p[1]);
            if (a != b) par[a] = b;
        }

        vector<vector<int>> idx(n);   // indices of each group, by root
        for (int i = 0; i < n; i++) idx[find(i)].push_back(i);

        for (int r = 0; r < n; r++) {
            if (idx[r].size() < 2) continue;
            string chars;
            for (int i : idx[r]) chars += s[i];
            sort(chars.begin(), chars.end());
            for (int k = 0; k < (int)idx[r].size(); k++)
                s[idx[r][k]] = chars[k];
        }
        return s;
    }
};