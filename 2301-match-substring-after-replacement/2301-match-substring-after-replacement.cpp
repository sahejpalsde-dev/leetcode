class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool ok[256][256] = {};
        for (auto& m : mappings)
            ok[(unsigned char)m[0]][(unsigned char)m[1]] = true;

        int n = s.size(), k = sub.size();
        for (int i = 0; i + k <= n; i++) {
            bool match = true;
            for (int j = 0; j < k; j++) {
                unsigned char a = sub[j], b = s[i + j];
                if (a != b && !ok[a][b]) {
                    match = false;
                    break;
                }
            }
            if (match) return true;
        }
        return false;
    }
};