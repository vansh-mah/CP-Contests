#include <bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update>

using namespace std;
#define ll long long
#define ull unsigned long long
#define INF 1e18
#define pb push_back
#define pr pop_back
#define rep(a, b, c) for (int(a) = (b); (a) <= (c); ++(a))
#define irep(a, b, c) for (int(a) = (b); (a) >= (c); --(a))
#define pi pair<int, int>
#define pl pair<ll, ll>
#define vi vector<int>
#define vb vector<bool>
#define vl vector<ll>
#define vpi vector<pair<int, int>>
#define vpl vector<pair<ll, ll>>
#define vvi vector<vector<int>>
#define vvl vector<vector<ll>>
#define vvvi vector<vector<vector<int>>>
#define vvvl vector<vector<vector<ll>>>
#define popcount(x) (__builtin_popcountll(x))
ll M = 1000000007;

//---------------------------------------------//
ll gcd(ll X, ll Y) { return !Y ? X : gcd(Y, X % Y);}
ll lcm(ll X, ll Y) { return X * Y / gcd(X, Y); }
ll exppow(ll X, ll Y) { ll R = 1; X %= M; while (Y > 0) { if (Y % 2) { R = (R * X) % M; } X = (X * X) % M, Y /= 2; } return R; }
ll fracmod(ll X, ll Y) { ll Z = gcd(X, Y); X /= Z; Y /= Z; return (X * exppow(Y, M - 2)) % M; }

//---------------------------------------------//

class strHash {
    int n;
    ll M1 = 1000003577, M2 = 1000002431, p1 = 67, p2 = 29;
    string s;
    vl pref1, pref2, suf1, suf2, pp1, pp2;
public:
    strHash(string p): n(p.size()), s(p) {
        pref1.assign(n + 5, 0), suf1.assign(n + 5, 0);
        pref2.assign(n + 5, 0), suf2.assign(n + 5, 0);
        pp1.resize(n + 5), pp2.resize(n + 5);
        pp1[0] = pp2[0] = 1;
        rep(i, 1, n) {
            pp1[i] = (pp1[i - 1] * p1) % M1;
            pp2[i] = (pp2[i - 1] * p2) % M2;
        }
        rep(i, 1, n) {
            pref1[i] = (pref1[i - 1] + ((s[i - 1] - 'a' + 420) * pp1[i]) % M1) % M1;
            pref2[i] = (pref2[i - 1] + ((s[i - 1] - 'a' + 69) * pp2[i]) % M2) % M2;
        }
        irep(i, n, 1) {
            suf1[i] = (suf1[i + 1] + ((s[i - 1] - 'a' + 420) * pp1[n - i + 1]) % M1) % M1;
            suf2[i] = (suf2[i + 1] + ((s[i - 1] - 'a' + 69) * pp2[n - i + 1]) % M2) % M2;
        }
    }
    bool isPal(int l, int r) {
        int m1 = (l + r) / 2, m2 = m1 + ((r - l) % 2 ? 1 : 0);
        ll left1 = (pref1[m1] - pref1[l - 1] + M1) % M1;
        ll right1 = (suf1[m2] - suf1[r + 1] + M1) % M1;
        ll left2 = (pref2[m1] - pref2[l - 1] + M2) % M2;
        ll right2 = (suf2[m2] - suf2[r + 1] + M2) % M2;
        left1 = (left1 * pp1[max(0, n - m2 + 1 - m1)]) % M1;
        right1 = (right1 * pp1[max(0, m1 - n + m2 - 1)]) % M1;
        left2 = (left2 * pp2[max(0, n - m2 + 1 - m1)]) % M2;
        right2 = (right2 * pp2[max(0, m1 - n + m2 - 1)]) % M2;
        return left1 == right1 && left2 == right2;
    }
};

void solve() {
    string s;
    cin >> s;
    int n = s.size();
    strHash hs(s);
    if (!hs.isPal(1, n)) {
        cout << "YES\n1\n" << s;
        return;
    }
    rep(i, 1, n - 1) {
        if (!hs.isPal(1, i) && !hs.isPal(i + 1, n)) {
            cout << "YES\n2\n" << s.substr(0, i) << " " << s.substr(i, n - i);
            return;
        }
    }
    cout << "NO";
}

int main() {
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif

    int tt = 1;
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++) { solve(); cout << " \n"[TT != tt]; }
}
