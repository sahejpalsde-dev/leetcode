class Solution {
    typedef long long ll;

    ll lcm(ll a, ll b) {
        return a / __gcd(a, b) * b;
    }

public:
    int nthUglyNumber(int n, int a, int b, int c) {
        ll ab = lcm(a, b), ac = lcm(a, c), bc = lcm(b, c);
        ll abc = lcm(ab, c);

        ll lo = 1, hi = 2000000000LL;
        while (lo < hi) {
            ll x = lo + (hi - lo) / 2;
            ll cnt = x / a + x / b + x / c
                   - x / ab - x / ac - x / bc
                   + x / abc;
            if (cnt >= n) hi = x;
            else lo = x + 1;
        }
        return (int)lo;
    }
};