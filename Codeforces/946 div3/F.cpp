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
    int a, b, n, m;
    cin >> a >> b >> n >> m;
    int l = 1, r = b, u = 1, d = a;
    vpi chip(n);
    set<pi> row, col;
    rep(i, 0, n - 1) {
        cin >> chip[i].first >> chip[i].second;
        row.insert({chip[i].first, i});
        col.insert({chip[i].second, i});
    }
    int alice = 0, bob = 0;
    rep(t, 1, m) {
        char ch;
        int k, got = 0;
        cin >> ch >> k;
        if (ch == 'U') u += k;
        if (ch == 'D') d -= k;
        if (ch == 'L') l += k;
        if (ch == 'R') r -= k;
        while (row.size() && row.begin()->first < u) {
            got++;
            col.erase({chip[row.begin()->second].second, row.begin()->second});
            row.erase(*row.begin());
        }
        while (row.size() && row.rbegin()->first > d) {
            got++;
            col.erase({chip[row.rbegin()->second].second, row.rbegin()->second});
            row.erase(*row.rbegin());
        }
        while (col.size() && col.begin()->first < l) {
            got++;
            row.erase({chip[col.begin()->second].first, col.begin()->second});
            col.erase(*col.begin());
        }
        while (col.size() && col.rbegin()->first > r) {
            got++;
            row.erase({chip[col.rbegin()->second].first, col.rbegin()->second});
            col.erase(*col.rbegin());
        }
        if (t % 2) alice += got;
        else bob += got;
    }
    cout << alice << " " << bob;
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
