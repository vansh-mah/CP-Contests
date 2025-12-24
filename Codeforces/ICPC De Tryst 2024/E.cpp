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

int mx = 2000;

void solve() {
    int n, q;
    cin >> n >> q;
    vi ans(q), p;
    vvi a(n, vi(2)), query(q, vi(4));
    for (auto &i : a) { cin >> i[0]; }
    for (auto &i : a) { cin >> i[1]; }
    rep(i, 0, q - 1) {
        rep(j, 0, 2) { cin >> query[i][j]; }
        query[i][3] = i;
    }
    sort(a.begin(), a.end(), [&](const vi & x, const vi & y) {
        return x[0] < y[0];
    });
    sort(query.begin(), query.end(), [&](const vi & x, const vi & y) {
        return x[2] < y[2];
    });
    auto foo = [&](int v) {
        p.assign(mx + 5, 0);
        for (auto &i : a) {
            if (i[1] >= v) {
                int l = max(0, i[0] - i[1] + v);
                int r = min(mx, i[0] + i[1] - v);
                p[l]++, p[r + 1]--;
            }
        }
        rep(i, 1, mx) { p[i] += p[i - 1]; }
        rep(i, 1, mx) { p[i] += p[i - 1]; }
    };
    int cur = -1;
    for (auto &i : query) {
        if (i[2] != cur) { cur = i[2], foo(cur); }
        ans[i[3]] = p[i[1]] - p[i[0] - 1];
    }
    for (auto &i : ans) { cout << i << "\n"; }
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
