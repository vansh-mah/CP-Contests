#include <bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update>

using namespace std;
#define ll long long
#define ld long double
#define ull unsigned long long
#define INF 1e18
#define pb push_back
#define pr pop_back
#define rep(a, b, c) for (int(a) = (b); (a) <= (c); ++(a))
#define irep(a, b, c) for (int(a) = (b); (a) >= (c); --(a))
#define all(a) (a).begin(),(a).end()
#define rall(a) (a).rbegin(),(a).rend()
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
const ll M = 1000000007;
const ld EPS = 1e-9;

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

void solve() {
    int n, m;
    string s, t;
    cin >> n >> s >> t >> m;
    s = "#" + s;
    t = "#" + t;
    string p = s, q = t;
    rep(i, 1, n - 2) {
        if (p[i] == '0' && p[i + 2] == '0') q[i + 1] = '1';
    }
    rep(i, 1, n - 2) {
        if (q[i] == '1' && q[i + 2] == '1') p[i + 1] = '1';
    }
    // cout << p.substr(1, n) << "\n" << q.substr(1, n) << "\n";
    vi pref(n + 1, 0);
    rep(i, 1, n) pref[i] = pref[i - 1] + (p[i] == '1');
    while (m--) {
        int l, r, ans;
        cin >> l >> r;
        ans = pref[r] - pref[l - 1];
        if (p[l] == '1' && s[l] != '1') ans--;
        if (l < r && p[r] == '1' && s[r] != '1') ans--;
        if (l + 1 < r) {
            int i = l + 1;
            bool rem = 0;
            if (p[i] == '1' && s[i] != '1') {
                if (q[i - 1] == '1' && t[i - 1] != '1') rem = 1;
                if (q[i + 1] == '1' && t[i + 1] != '1' && i + 2 > r) rem = 1;
            }
            if (rem) ans--;
            rem = 0;
            if (l + 1 < r - 1) {
                int i = r - 1;
                if (p[i] == '1' && s[i] != '1') {
                    if (q[i + 1] == '1' && t[i + 1] != '1') rem = 1;
                    if (q[i - 1] == '1' && t[i - 1] != '1' && i - 2 < l) rem = 1;
                }
            }
            if (rem) ans--;
        }
        cout << ans << "\n";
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

    int tt = 1;
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++) { solve(); }
}
