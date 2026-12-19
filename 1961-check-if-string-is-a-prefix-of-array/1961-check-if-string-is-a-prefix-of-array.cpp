class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int pos = 0, n = s.size();
        for (auto& w : words) {
            if (pos + (int)w.size() > n) return false;
            if (s.compare(pos, w.size(), w) != 0) return false;
            pos += w.size();
            if (pos == n) return true;
        }
        return false;
    }
};