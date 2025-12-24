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

void solve() {
    int n;
    string s;
    cin >> n >> s;
    vi a, c;
    rep(i, 0, n - 1) {
        if (s[i] == 'a') a.pb(i);
        if (s[i] == 'c') c.pb(i);
    }
    if (!a.size() || !c.size()) {
        cout << 0;
        return;
    }
    int fb = -1, lb = -1;
    rep(i, 0, n - 1) {
        if (s[i] == 'b' && i > a.front()) {
            fb = i;
            break;
        }
    }
    irep(i, n - 1, 0) {
        if (s[i] == 'b' && i < c.back()) {
            lb = i;
            break;
        }
    }
    if (fb == -1 || lb == -1 || fb > lb) {
        cout << 0;
        return;
    }
    vi b;
    rep(i, fb, lb) if (s[i] == 'b') b.pb(i);
    int m = b.size();
    vvi dp(m, vi(2));
    int l = 0, r = 0, ans = 1e9;;
    rep(i, 0, m - 1) {
        while (l < a.size() && a[l] < b[i]) l++;
        while (r < c.size() && c[r] < b[i]) r++;
        dp[i][0] = l, dp[i][1] = c.size() - r;
        if (i) ans = min(ans, dp[i - 1][0] + dp[i][1]);
    }
    ans = min(ans, min(dp[0][1], dp[m - 1][0]));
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
    for (int TT = 1; TT <= tt; TT++) { solve(); cout << " \n"[TT != tt]; }
}
