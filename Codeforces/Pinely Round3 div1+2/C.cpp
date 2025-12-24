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

void rec(set<int> l, set<int> r, vpi d, vi c, ll &val, vpi &ans) {
    if (!r.size()) {
        sort(d.begin(), d.end(), [&](const pi & x, const pi & y) {
            return x.second - x.first < y.second - y.first;
        });
        ll ret = 0;
        rep(i, 0, d.size() - 1) {
            ret += 1ll * (d[i].second - d[i].first) * c[i];
        }
        if (ret < val) {
            val = ret;
            ans = d;
        }
        return;
    }
    int x = *r.begin();
    r.erase(x);
    for (auto itr = l.begin(); itr != l.end();) {
        int t = *itr;
        if (t >= x) {
            break;
        }
        itr++;
        l.erase(t);
        d.pb({t, x});
        rec(l, r, d, c, val, ans);
        d.pr();
        l.insert(t);
    }
    return;
}

ll bt(vi& l, vi& r, vi& c) {
    vpi d, ans;
    ll val = INF;
    set<int> a, b;
    for (auto &x : l) {
        a.insert(x);
    }
    for (auto &x : r) {
        b.insert(x);
    }
    rec(a, b, d, c, val, ans);
    return val;
}

void solve() {
    int n;
    cin >> n;
    vi l(n), r(n), c(n);
    for (auto &x : l) {
        cin >> x;
    }
    for (auto &x : r) {
        cin >> x;
    }
    for (auto &x : c) {
        cin >> x;
    }
    sort(l.begin(), l.end());
    sort(r.begin(), r.end());
    sort(c.begin(), c.end(), greater<int>());
    vi d;
    int j = 0;
    set<int> arr;
    rep(i, 0, n - 1) {
        while (j < n && l[j] < r[i]) {
            arr.insert(l[j++]);
        }
        d.pb(r[i] - *arr.rbegin());
        arr.erase(*arr.rbegin());
    }
    sort(d.begin(), d.end());
    ll ans = 0;
    rep(i, 0, n - 1) {
        ans += 1ll * d[i] * c[i];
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
