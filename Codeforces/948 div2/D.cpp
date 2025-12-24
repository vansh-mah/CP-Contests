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
int random(int l, int r) {
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    return uniform_int_distribution<int>(l, r)(rng);
}

//---------------------------------------------//

ll p = 79, M1 = 1000002631, pp[300005];

void solve() {
    int n, m;
    cin >> n >> m;
    vector<string> a(n);
    for (auto &i : a) cin >> i;
    pl mh;
    ll vv = -1;
    map<pl, int> ct;
    rep(j, 0, m - 1) {
        vector<int> s(n, 0);
        ll h = 0, x = 0;
        rep(i, 0, n - 1) {
            s[i] = a[i][j] - '0';
            h += s[i] * pp[i + 1];
            h %= M1;
            x ^= s[i] * pp[i + 1];
        }
        rep(i, 0, n - 1) {
            ll ph = h, px = x;
            h += (1 - 2 * s[i]) * pp[i + 1];
            h = (h + M1) % M1;
            x ^= pp[i + 1];
            ct[ {h, x}]++;
            if (ct[ {h, x}] > vv) vv = ct[ {h, x}], mh = {h, x};
            h = ph, x = px;
        }
    }
    cout << vv << "\n";
    rep(j, 0, m - 1) {
        vector<int> s(n, 0);
        ll h = 0, x = 0;
        rep(i, 0, n - 1) {
            s[i] = a[i][j] - '0';
            h += s[i] * pp[i + 1];
            h %= M1;
            x ^= s[i] * pp[i + 1];
        }
        rep(i, 0, n - 1) {
            ll ph = h, px = x;
            h += (1 - 2 * s[i]) * pp[i + 1];
            h = (h + M1) % M1;
            x ^= pp[i + 1];
            if (h == mh.first && x == mh.second) {
                s[i] = 1 - s[i];
                for (auto &k : s) cout << k;
                return;
            }
            h = ph, x = px;
        }
    }
}

int main() {
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif

    pp[0] = 1;
    rep(i, 1, 300000) pp[i] = (pp[i - 1] * p) % M1;

    int tt = 1;
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++) { solve(); cout << "\n"; }
}
