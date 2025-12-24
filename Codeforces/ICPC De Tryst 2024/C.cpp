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
    int n, k;
    cin >> n >> k;
    vpl a(n);
    for (auto &i : a) { cin >> i.first; }
    for (auto &i : a) { cin >> i.second; }
    sort(a.begin(), a.end());
    auto foo = [&](ll v) -> bool {
        vpl arr;
        for (auto &i : a) {
            if (i.second >= v) {
                int l = max(0ll, v - i.second + i.first);
                int r = min(a[n - 1].first, i.second - v + i.first);
                arr.pb({l, r});
            }
        }
        sort(arr.begin(), arr.end());
        priority_queue<ll, vl, greater<ll>> pq;
        int val = 0;
        for (auto &i : arr) {
            pq.push(i.second);
            while (pq.size() && pq.top() < i.first) { pq.pop(); }
            val = max(val, (int)pq.size());
        }
        return val <= k;
    };

    ll l = 0, r = 1e12, mid, ans;
    while (l <= r) {
        mid = l + (r - l) / 2;
        if (foo(mid)) { ans = mid, r = mid - 1; }
        else { l = mid + 1; }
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
