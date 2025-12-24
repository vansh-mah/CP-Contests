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
    int n, q;
    cin >> n >> q;
    vi a(n + 1, 0), p(n + 1, 0);
    map<int, vi> pos;
    int y = 0;
    rep(i, 1, n) {
        cin >> a[i];
        p[i] = p[i - 1] ^ a[i];
        pos[p[i]].pb(i);
    }
    auto bs = [&](int x, int lo, int hi) {
        if (pos.find(x) == pos.end()) return -1;
        vi& t = pos[x];
        int l = 0, r = t.size() - 1, mid, ret = -1;
        while (l <= r) {
            mid = (l + r) / 2;
            if (lo <= t[mid] && t[mid] <= hi) ret = t[mid], r = mid - 1;
            else if (t[mid] < lo) l = mid + 1;
            else r = mid - 1;
        }
        return ret;
    };
    while (q--) {
        int l, r;
        cin >> l >> r;
        int v = p[r] ^ p[l - 1];
        if (!v) cout << "YES\n";
        else {
            int x = bs(p[r], l, r - 1);
            if (x == -1) {
                cout << "NO\n";
                continue;
            }
            x = bs(p[l - 1], x + 1, r - 1);
            if (x == -1) {
                cout << "NO\n";
                continue;
            }
            cout << "YES\n";
        }
    }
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
