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
    int n, m, v = 0;
    cin >> n >> m;
    vvi b(m, vi(2));
    rep(i, 0, m - 1) { cin >> b[i][0]; }
    rep(i, 0, m - 1) { cin >> b[i][1]; }
    vpi a;
    rep(i, 0, m - 1) {
        int x = b[i][0], y = b[i][1], d;
        if (x < y) { d = y - x; }
        else { d = n - x + y; }
        if (d >= (n + 1) / 2) { v++; }
        else { a.pb({x, y}); }
    }
    m = a.size();
    if (!m) {
        cout << v;
        return;
    }
    sort(a.begin(), a.end());
    priority_queue<int, vi, greater<int>> pq1, pq2;
    int ans = 0, sl = 0;
    rep(i, 0, m - 1) {
        if (a[i].first > a[i].second) { pq1.push(a[i].second); }
    }
    rep(i, 0, m - 1) {
        if (a[i].first < a[i].second && a[i].first < 1 + n / 2 && a[i].second >= 1 + n / 2) {
            pq2.push(a[i].second);
            sl = i + 1;
        }
    }
    for (auto &i : a) { cout << i.first << " " << i.second << "\n"; }
    cout << sl << "\n";
    for (int i = 1, k = 1 + n / 2, j = 0, l = sl; i <= n; i++, k++) {
        if (k > n) { k = 1; }
        ans = max(ans, (int)(pq1.size() + pq2.size()));
        while (pq1.size() && pq1.top() == i) { pq1.pop(); }
        while (pq2.size() && pq2.top() == k) { pq2.pop(); }
        while (j < m && a[j].first == i) { pq1.push(a[j++].second); }
        while (l % m < sl && a[l % m].first == k) { pq2.push(a[l++].second); }
    }
    cout << ans + v;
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
