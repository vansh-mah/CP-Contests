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
ll M = 998244353;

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
    int n, m;
    cin >> n >> m;
    vi mx(n, n);
    vvvi val(n);
    rep(i, 1, m) {
        int u, v, c;
        cin >> u >> v >> c;
        u--, v--, c--;
        mx[u] = min(mx[u], c), mx[v] = min(mx[v], c);
        val[c].pb({u, v});
    }
    vi a(n, -1), suf(n + 1, 0);
    for (auto &i : mx) suf[i]++;
    ll ans = 1, rem = 0;
    irep(i, n - 1, 0) {
        suf[i] += suf[i + 1];
        vvi& t = val[i];
        if (t.size() > 1) {
            if (t[0][0] != t[1][0] && t[0][1] != t[1][0]
                    && t[0][0] != t[1][1] && t[0][1] != t[1][1]) {
                cout << 0;
                return;
            }
            int u;
            if (t[0][0] == t[1][0] || t[0][0] == t[1][1]) u = t[0][0];
            else u = t[0][1];
            rep(j, 2, t.size() - 1) {
                if (t[j][0] != u && t[j][1] != u) {
                    cout << 0;
                    return;
                }
            }
            if (mx[u] < i) {
                cout << 0;
                return;
            }
            a[u] = i;
        }
        else if (t.size() == 1) {
            int u = t[0][0], v = t[0][1];
            if (a[u] != -1 && a[v] != -1) {
                cout << 0;
                return;
            }
            if (a[u] != -1) {
                if (a[u] > i || mx[v] < i) {
                    cout << 0;
                    return;
                }
                a[v] = i;
            }
            else if (a[v] != -1) {
                if (a[v] > i || mx[u] < i) {
                    cout << 0;
                    return;
                }
                a[u] = i;
            }
            else if (mx[u] < i && mx[v] < i) {
                cout << 0;
                return;
            }
            else if (mx[u] < i) {
                a[v] = i;
            }
            else if (mx[v] < i) {
                a[u] = i;
            }
            else {
                ans = (ans * 2) % M;
            }
        }
        else {
            ans = (ans * suf[i]) % M;
        }
        suf[i]--;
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
