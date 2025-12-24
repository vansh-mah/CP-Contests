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

void solve() {
    int n, m;
    cin >> n >> m;
    vi a(n), dp(n, 0);
    vpi b(n);
    vector<set<int>> adj(n);
    rep(i, 0, n - 1) {
        cin >> a[i];
        b[i] = {a[i], i};
    }
    sort(b.begin(), b.end());
    rep(i, 1, m) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        adj[u].insert(v);
        adj[v].insert(u);
    }
    priority_queue<vi> pq;
    dp[0] = 1;
    pq.push({ -a[0], 1, 0});
    int ind = 0;
    while (pq.size()) {
        int c = pq.top()[1], u = pq.top()[2];
        pq.pop();
        if (dp[u] != c) {
            continue;
        }
        while (ind < n && b[ind].first < a[u]) {
            for (auto &v : adj[b[ind].second]) {
                adj[v].erase(b[ind].second);
            }
            adj[b[ind].second].clear();
            ind++;
        }
        for (auto &v : adj[u]) {
            if (a[v] > a[u] && dp[v] < dp[u] + 1) {
                dp[v] = dp[u] + 1;
                pq.push({ -a[v], dp[v], v});
            }
            else if (a[v] == a[u] && dp[v] < dp[u]) {
                dp[v] = dp[u];
                pq.push({ -a[v], dp[v], v});
            }
        }
    }
    cout << dp.back();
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
    for (int TT = 1; TT <= tt; TT++) {
        solve();
        cout << "\n";
    }
}
