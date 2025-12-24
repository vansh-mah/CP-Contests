#include <bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update>

using namespace std;
#define ll long long
#define ld long double
#define ull unsigned long long
#define INF 1e18
#define pb push_back
#define pr pop_back
#define rep(a, b, c) for (int(a) = (b); (a) <= (c); ++(a))
#define irep(a, b, c) for (int(a) = (b); (a) >= (c); --(a))
#define all(a) (a).begin(),(a).end()
#define rall(a) (a).rbegin(),(a).rend()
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
const ll M = 1000000007;
const ld EPS = 1e-9;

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

struct FenwickTree {
    int n;
    vi bit;

    FenwickTree(int n) {
        this->n = n;
        bit.assign(n, 0);
    }

    FenwickTree(vi const &a) : FenwickTree(a.size()) {
        rep(i, 0, n - 1) {
            add(i, a[i]);
        }
    }

    int sum(int r) {
        int ret = 0;
        for (; r >= 0; r = (r & (r + 1)) - 1) {
            ret = (ret + bit[r]) % M;
        }
        return ret;
    }

    int sum(int l, int r) {
        return (sum(r) - sum(l - 1) + M) % M;
    }

    void add(int idx, int delta) {
        for (; idx < n; idx = idx | (idx + 1)) {
            bit[idx] = (bit[idx] + delta) % M;
        }
    }
};

void solve() {
    int n;
    cin >> n;
    vi a(n);
    for (auto &i : a) {
        cin >> i;
    }

    vector<FenwickTree> row(n + 1, FenwickTree(n + 1));
    vector<FenwickTree> col(n + 1, FenwickTree(n + 1));
    row[0].add(0, 1);
    col[0].add(0, 1);

    rep(i, 0, n - 1) {
        vpi upds(n + 1);
        rep(j, 0, n) {
            upds[j] = {row[j].sum(0, a[i]), col[j].sum(0, a[i])};
        }
        rep(j, 0, n) {
            if (j <= a[i]) {
                row[a[i]].add(j, upds[j].second);
                col[j].add(a[i], upds[j].second);
            } else {
                col[a[i]].add(j, upds[j].first);
                row[j].add(a[i], upds[j].first);
            }
        }
    }
    int ans = 0;
    rep(i, 0, n) {
        ans = (ans + row[i].sum(0, n)) % M;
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
    for (int TT = 1; TT <= tt; TT++) {
        solve();
        if (tt != TT) cout << "\n";
    }
}
