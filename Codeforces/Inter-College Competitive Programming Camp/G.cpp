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
    int n;
    string s;
    cin >> n >> s;
    vl a;
    rep(i, 0, n - 1) if (s[i] == '1') a.pb(i);
    int m = a.size();
    vvl dp(m, vl(2, 1e9));
    rep(i, 0, m - 1) {
        if (!i) {
            dp[i][0] = a[i];
            dp[i][1] = a[i] + 1;
            if (!a[i]) dp[i][1] = 0;
        }
        else {
            ll d = a[i] - a[i - 1] - 1, c;
            if (!d) c = 0;
            else c = 1 + d / 2;
            // left left
            dp[i][0] = min(dp[i][0], max(dp[i - 1][0], c));
            // right left
            dp[i][0] = min(dp[i][0], max(dp[i - 1][1], (a[i] - a[i - 1]) / 2));
            // left right
            dp[i][1] = min(dp[i][1], max(dp[i - 1][0], 1 + (a[i] - a[i - 1]) / 2));
            // right right
            dp[i][1] = min(dp[i][1], max(dp[i - 1][1], c));
        }
        // cout << a[i] << " : " << dp[i][0] << " " << dp[i][1] << "\n";
    }
    ll ans = dp[m - 1][0];
    if (a[m - 1] != n - 1) {
        ans = min(max(dp[m - 1][0], n - a[m - 1]),
                  max(dp[m - 1][1], n - a[m - 1] - 1));
    }
    cout << ans;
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
    for (int TT = 1; TT <= tt; TT++) {
        solve();
        if (tt != TT) cout << "\n";
    }
}
