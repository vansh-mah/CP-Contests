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

vector<int> zfun(string s) {
    int n = s.size();
    vi z(n);
    int l = 0, r = 0;
    rep(i, 1, n - 1) {
        if (i < r) z[i] = min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) l = i, r = i + z[i];
    }
    return z;
}

void solve() {
    int n;
    cin >> n;
    vector<pair<string, int>> a(n);
    for (auto &i : a) cin >> i.first;
    for (auto &i : a) cin >> i.second;
    sort(a.begin(), a.end(), [&](const pair<string, int> & x, const pair<string, int> & y) {
        return x.first.size() > y.first.size();
    });
    for (auto &i : a) cout << i.first << " " << i.second << "\n";
    vvi adj(n, vi(n, 0));
    rep(i, 0, n - 1) {
        rep(j, 0, i - 1) {
            string t = a[i].first;
            t += a[j].first;
            vi z = zfun(t);
            rep(k, a[i].first.size(), a[i].first.size() + a[j].first.size() - 1) {
                if (z[k] >= a[i].first.size()) {
                    adj[i][j] = 1;
                    break;
                }
            }
        }
    }
    ll ans = 0;
    vl dp(n, 0);
    rep(i, 0, n - 1) {
        dp[i] = a[i].second;
        rep(j, 0, i - 1) if (!adj[i][j]) dp[i] = max(dp[i], a[i].second + dp[j]);
        cout << dp[i] << " ";
        ans = max(ans, dp[i]);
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
    // cin >> tt;
    for (int TT = 1; TT <= tt; TT++) { solve(); cout << " \n"[TT != tt]; }
}
