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

int nxt[4][2] = {{ -1, 0}, {1, 0}, {0, -1}, {0, 1}};

void solve() {
    int n, h, w;
    cin >> h >> w;
    vector<string> a(h);
    for (auto &i : a) { cin >> i; }
    pi se, ee;
    rep(i, 0, h - 1) {
        rep(j, 0, w - 1) {
            if (a[i][j] == 'S') { se = {i, j}; }
            if (a[i][j] == 'T') { ee = {i, j}; }
        }
    }
    cin >> n;
    vvi pt(n, vi(3));
    bool start = 0, end = 0;
    for (auto &i : pt) {
        cin >> i[0] >> i[1] >> i[2];
        i[0]--, i[1]--;
        if (a[i[0]][i[1]] == 'S') { start = 1; }
        if (a[i[0]][i[1]] == 'T') { end = 1; }
    }
    if (!start) {
        cout << "No";
        return;
    }
    if (!end) {
        n++;
        pt.pb({ee.first, ee.second, 0});
    }
    vvi d(n, vi(n, 1e9));

    auto isval = [&](pi t) {
        return t.first >= 0 && t.second >= 0 &&
               t.first < h && t.second < w && a[t.first][t.second] != '#';
    };
    auto bfs = [&](int i, pi v) {
        vvi dist(h, vi(w, 1e9));
        dist[v.first][v.second] = 0;
        queue<pi> q;
        q.push(v);
        while (q.size()) {
            pi t = q.front();
            q.pop();
            for (int j = 0; j < 4; j++) {
                pi nt = {t.first + nxt[j][0], t.second + nxt[j][1]};
                if (isval(nt) && dist[nt.first][nt.second] > dist[t.first][t.second] + 1) {
                    dist[nt.first][nt.second] = dist[t.first][t.second] + 1;
                    q.push(nt);
                }
            }
        }
        rep(j, 0, n - 1) { d[i][j] = d[j][i] = dist[pt[j][0]][pt[j][1]]; }
    };
    rep(i, 0, n - 1) { bfs(i, {pt[i][0], pt[i][1]}); }
    vi vis(n, 0);
    queue<int> q;
    rep(i, 0, n - 1) {
        if (pt[i][0] == se.first && pt[i][1] == se.second) {
            vis[i] = 1;
            q.push(i);
        }
    }
    while (q.size()) {
        int i = q.front();
        q.pop();
        if (pt[i][0] == ee.first && pt[i][1] == ee.second) {
            cout << "Yes";
            return;
        }
        rep(j, 0, n - 1) {
            if (!vis[j] && pt[i][2] >= d[i][j]) {
                vis[j] = 1;
                q.push(j);
            }
        }
    }
    cout << "No";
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
