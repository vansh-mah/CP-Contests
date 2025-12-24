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
    int n;
    ll c, s, m;
    cin >> n >> c >> s >> m;
    vl a(n);
    vpl b(n);
    rep(i, 0, n - 1) {
        cin >> a[i];
        b[i] = {a[i], i};
    }
    sort(b.begin(), b.end(), [&](pl & x, pl & y) {
        if (x.first == y.first) { return x.second < y.second;}
        return x.first > y.first;
    });
    set<pl> nxt, ind;
    int r = 0;
    ll sum = 0;
    while (r < n && sum + b[r].first <= m) { sum += b[r++].first; }
    rep(i, 0, min(n - 1, r)) {
        if (b[i].second > r) {
            nxt.insert({b[i].first, i});
            ind.insert({i, b[i].first});
        }
    }
    for (auto &i : b) {
        cout << i.first << " " << i.second << "\n";
    }
    cout << r << " " << ind.size() << "\n";
    cout << "--------\n";
    ll ans = c * r + s * ind.size();
    rep(i, r, n - 2) {
        if (!nxt.size()) { break; }
        pi t = *nxt.begin();
        nxt.erase({t.first, t.second});
        ind.erase({t.second, t.first});
        sum -= b[t.second].first;
        swap(b[t.second], b[b[t.second].second]);
        sum += b[t.second].first;
        while (r < n && sum + b[r].first <= m) {
            if (b[r].second != r) { nxt.insert({b[r].first, r}); }
            sum += b[r++].first;
        }
        while (ind.size() && ind.begin()->first <= r) {
            pi t = *ind.begin();
            ind.erase({t.first, t.second});
            nxt.erase({t.second, t.first});
        }
        for (auto &i : b) {
            cout << i.first << " " << i.second << "\n";
        }
        cout << r << " " << ind.size() << "\n";
        cout << "--------\n";
        ans = min(ans, c * r + s * (int)ind.size());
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
