class Solution {
    string a, b;
    int n1, n2;
    unordered_map<long long, bool> memo;

    bool dfs(int i, int j, int diff) {
        if (i == n1 && j == n2) return diff == 0;
        long long key = ((long long)i * 41 + j) * 2001 + (diff + 1000);
        auto it = memo.find(key);
        if (it != memo.end()) return it->second;

        bool res = false;
        if (diff == 0) {
            // s1 starts a number
            if (i < n1 && isdigit(a[i])) {
                int v = 0;
                for (int k = i; k < n1 && k < i + 3 && isdigit(a[k]) && !res; k++) {
                    v = v * 10 + (a[k] - '0');
                    res = dfs(k + 1, j, v);
                }
            }
            // s2 starts a number
            if (!res && j < n2 && isdigit(b[j])) {
                int v = 0;
                for (int k = j; k < n2 && k < j + 3 && isdigit(b[k]) && !res; k++) {
                    v = v * 10 + (b[k] - '0');
                    res = dfs(i, k + 1, -v);
                }
            }
            // both letters must match
            if (!res && i < n1 && j < n2 && !isdigit(a[i]) && !isdigit(b[j]) && a[i] == b[j])
                res = dfs(i + 1, j + 1, 0);
        } else if (diff > 0) {
            // s1 is ahead, so only s2 moves
            if (j < n2) {
                if (isdigit(b[j])) {
                    int v = 0;
                    for (int k = j; k < n2 && k < j + 3 && isdigit(b[k]) && !res; k++) {
                        v = v * 10 + (b[k] - '0');
                        res = dfs(i, k + 1, diff - v);
                    }
                } else {
                    res = dfs(i, j + 1, diff - 1);
                }
            }
        } else {
            // s2 is ahead, so only s1 moves
            if (i < n1) {
                if (isdigit(a[i])) {
                    int v = 0;
                    for (int k = i; k < n1 && k < i + 3 && isdigit(a[k]) && !res; k++) {
                        v = v * 10 + (a[k] - '0');
                        res = dfs(k + 1, j, diff + v);
                    }
                } else {
                    res = dfs(i + 1, j, diff + 1);
                }
            }
        }
        return memo[key] = res;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        a = s1; b = s2;
        n1 = a.size(); n2 = b.size();
        memo.clear();
        return dfs(0, 0, 0);
    }
};