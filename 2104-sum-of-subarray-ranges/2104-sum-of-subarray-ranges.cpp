class Solution {
    long long sumMax(vector<int>& a) {
        int n = a.size();
        vector<int> L(n), R(n);
        stack<int> st;
        for (int i = 0; i < n; i++) {           // previous strictly greater
            while (!st.empty() && a[st.top()] <= a[i]) st.pop();
            L[i] = st.empty() ? -1 : st.top();
            st.push(i);
        }
        while (!st.empty()) st.pop();
        for (int i = n - 1; i >= 0; i--) {      // next greater or equal
            while (!st.empty() && a[st.top()] < a[i]) st.pop();
            R[i] = st.empty() ? n : st.top();
            st.push(i);
        }
        long long s = 0;
        for (int i = 0; i < n; i++)
            s += (long long)a[i] * (i - L[i]) * (R[i] - i);
        return s;
    }

public:
    long long subArrayRanges(vector<int>& nums) {
        long long mx = sumMax(nums);
        vector<int> neg(nums.size());
        for (int i = 0; i < (int)nums.size(); i++) neg[i] = -nums[i];
        long long mn = -sumMax(neg);   // sum of mins = -(sum of maxes of negated)
        return mx - mn;
    }
};