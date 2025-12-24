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

int msb(int x) {
    irep(i, 30, 0) {
        if ((1 << i) & x) {
            return i;
        }
    }
    return 0;
}

void solve() {
    int n;
    cin >> n;
    vi a(n + 1);
    vvi p(n + 2, vi(32, 0)), s(n + 2, vi(32, 0));
    rep(i, 1, n) {
        cin >> a[i];
        rep(j, 0, 30) {
            p[i][j] = p[i - 1][j];
            if ((1 << j) & a[i]) { p[i][j] = (p[i][j] + 1) % 2; }
        }
    }
    rep(i, 1, n) {
        rep(j, 0, 30) {
            p[i][j] = p[i - 1][j] + p[i][j];
        }
    }
    irep(i, n, 1) {
        rep(j, 0, 30) {
            s[i][j] = s[i + 1][j];
            if ((1 << j) & a[i]) { s[i][j] = (s[i][j] + 1) % 2; }
        }
    }
    irep(i, n, 1) {
        rep(j, 0, 30) {
            s[i][j] = s[i + 1][j] + s[i][j];
        }
    }
    ll ans = 0;
    rep(i, 1, n) {
        int j = msb(a[i]);
        if (p[i][j] > p[i - 1][j]) { ans += n - i - p[n][j] + p[i][j]; }
        else { ans += p[n][j] - p[i][j]; }
        if (s[i][j] > s[i + 1][j]) { ans += i - 1 - s[1][j] + s[i][j]; }
        else { ans += s[1][j] - s[i][j]; }
        ll le = p[n][j] - p[i][j];
        ll lo = n - i - p[n][j] + p[i][j];
        if (p[i][j] == p[i - 1][j]) { swap(le, lo); }
        ll re = s[1][j] - s[i][j];;
        ll ro = i - 1 - s[1][j] + s[i][j];;
        if (s[i][j] == s[i + 1][j]) { swap(ro, re); }
        ans += le * ro + lo * re;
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
    for (int TT = 1; TT <= tt; TT++) { solve(); cout << " \n"[TT != tt]; }
}
