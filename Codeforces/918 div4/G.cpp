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
ll M = 998244353;

//---------------------------------------------//
int gcd(int XX, int YY) { return YY == 0 ? XX : gcd(YY, XX % YY);}
int lcm(int XX, int YY) { return min(1ll * XX * YY / gcd(XX, YY), (ll)INT_MAX); }
ll exppow(ll XX, ll YY, ll MM = M) {
    XX %= MM;
    ll ret = 1;
    while (YY > 0) {
        if (YY % 2) {
            ret = (ret * XX) % MM;
        }
        XX = (XX * XX) % MM;
        YY /= 2;
    }
    return ret;
}
ll fracmod(ll XX, ll YY, ll MM = M) {
    ll ZZ = gcd(XX, YY);
    XX = XX / ZZ;
    YY = YY / ZZ;
    return (XX * exppow(YY, MM - 2, MM)) % MM;
}

void modmul(int &XX, int YY, int MM = M) { XX = (XX * YY) % MM; }
void modadd(int &XX, int YY, int MM = M) { XX = (((XX + YY) % MM) + MM) % MM;}
void modmul(ll &XX, ll YY, ll MM = M) { XX = (XX * YY) % MM; }
void modadd(ll &XX, ll YY, ll MM = M) { XX = (((XX + YY) % MM) + MM) % MM;}

//---------------------------------------------//

vvvi adj;
vi a;
vvl dp;

void solve() {
    int n, m;
    cin >> n >> m;
    adj.clear();
    adj.resize(n);
    a.resize(n);
    dp.assign(n, vl(n, INF));
    rep(i, 1, m) {
        int u, v, w;
        cin >> u >> v >> w;
        u--, v--;
        adj[u].pb({v, w});
        adj[v].pb({u, w});
    }
    rep(i, 0, n - 1) {
        cin >> a[i];
    }
    dp[0][0] = 0;
    priority_queue<vl> pq;
    pq.push({0, 0, 0});
    while (pq.size()) {
        int u = pq.top()[2], cyc = pq.top()[1];
        ll cc = -pq.top()[0];
        pq.pop();
        if (dp[u][cyc] != cc) {
            continue;
        }
        if (a[u] < a[cyc]) {
            cyc = u;
        }
        for (auto &v : adj[u]) {
            if (dp[v[0]][cyc] > cc + v[1] * a[cyc]) {
                dp[v[0]][cyc] = cc + v[1] * a[cyc];
                pq.push({ -dp[v[0]][cyc], cyc, v[0]});
            }
        }
    }
    ll ans = INF;
    rep(i, 0, n - 1) {
        ans = min(ans, dp[n - 1][i]);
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
        cout << "\n";
    }
}
