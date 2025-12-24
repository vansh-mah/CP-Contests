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
    int n, s;
    cin >> n >> s;
    if (s < n) {
        cout << -1;
        return;
    }
    vi a(35, 0);
    int ss = 0;
    a[0] = s;
    rep(i, 0, 30) {
        if (a[i] % 2) {
            cout << -1;
            return;
        }
        if (a[i] > n) {
            int v = a[i] - n;
            while (v % 4) { v++; }
            if (v > a[i]) {
                cout << -1;
                return;
            }
            a[i] -= v;
            a[i + 1] += v / 2;
        }
        ss += a[i];
    }
    if (ss < n) {
        cout << -1;
        return;
    }
    vi ans(n);
    int i = 0, j = 0;
    while (j < n) {
        while (!a[i]) { i++; }
        a[i]--, ans[j++] += (1 << i);
    }
    rep(i, 0, 30) {
        rep(j, 0, n - 1) {
            if (a[i]) {
                a[i]--, ans[j] += (1 << i);
            }
        }
    }
    int x = 0;
    for (auto &i : ans) {
        x ^= i;
        s -= i;
    }
    assert(!x && !s);
    // cout << x << " " << s << "\n";
    for (auto &i : ans) { cout << i << " "; }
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
