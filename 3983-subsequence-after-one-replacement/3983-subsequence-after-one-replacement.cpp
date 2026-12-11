class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        const int INF = 1e9;

        // pre[i]: chars of t consumed to match s[0..i-1] greedily from the left
        vector<int> pre(n + 1, INF);
        pre[0] = 0;
        int j = 0;
        for (int i = 0; i < n; i++) {
            while (j < m && t[j] != s[i]) j++;
            if (j == m) break;
            j++;
            pre[i + 1] = j;
        }
        if (pre[n] != INF) return true;   // already a subsequence

        // suf[i]: latest start in t so that s[i..n-1] fits in t[suf[i]..]
        vector<int> suf(n + 1, -INF);
        suf[n] = m;
        j = m - 1;
        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && t[j] != s[i]) j--;
            if (j < 0) break;
            suf[i] = j;
            j--;
        }

        for (int i = 0; i < n; i++)
            if (pre[i] != INF && suf[i + 1] != -INF && pre[i] < suf[i + 1])
                return true;
        return false;
    }
};