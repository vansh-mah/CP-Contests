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

void solve() {
    vvvi ops(20);
    rep(i, 1, 18) {
        irep(j, i - 1, 1) {
            for (auto &k : ops[j]) {
                ops[i].pb({k[0] + i - j - 1, i});
            }
            ops[i].pb({i - j + 1, i});
        }
        ops[i].pb({1, i});
    }
    int n;
    cin >> n;
    vi a(n);
    for (auto &i : a) { cin >> i; }
    vvl dp(n + 5, vl(n + 5, 0));
    vvvi par(n + 5, vvi(n + 5));
    rep(l, 1, n) {
        rep(i, 1, n - l + 1) {
            int j = i + l - 1;
            if (l == 1) {
                dp[i][j] = a[i - 1];
                ll v = 1;
                if (v > dp[i][j]) {
                    dp[i][j] = v;
                    par[i][j] = {i, j};
                }
            }
            else {
                dp[i][j] = 0;
                rep(s, i, j) { dp[i][j] += a[s - 1]; }
                rep(s, i, j) {
                    rep(e, s, j) {
                        ll v = dp[i][s - 1] + dp[e + 1][j] + (e - s + 1) * (e - s + 1);
                        if (v > dp[i][j]) {
                            dp[i][j] = v;
                            par[i][j] = {s, e};
                        }
                    }
                }
            }
        }
    }
    vvi ans;
    queue<pi> q;
    q.push({1, n});
    while (q.size()) {
        int i = q.front().first, j = q.front().second;
        q.pop();
        if (i > j || !par[i][j].size()) { continue; }
        int s = par[i][j][0], e = par[i][j][1];
        q.push({i, s - 1});
        q.push({e + 1, j});
        bool z = 0;
        rep(k, s - 1, e - 1) { if (a[k] == 0) { z = 1; } }
        ans.pb({s, e});
        if (z) { ans.pb({s, e}); }
        for (auto &k : ops[e - s + 1]) { ans.pb({k[0] + s - 1, k[1] + s - 1}); }
    }
    cout << dp[1][n] << " " << ans.size();
    for (auto &i : ans) { cout << "\n" << i[0] << " " << i[1]; }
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
