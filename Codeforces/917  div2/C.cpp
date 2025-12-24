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

vl foo(int n, int k, ll d, vl a, vl v, int pp) {
    ll ans = 0;
    vl dif(n + 2, 0);
    rep(i, 1, k) {
        dif[1]++;
        dif[v[i] + 1]--;
    }
    rep(i, 1, n) {
        dif[i] += dif[i - 1];
    }
    set<ll> ind;
    vl ops(n + 1);
    rep(i, 1, n) {
        if (a[i] == i + pp) {
            ops[i] = 0;
        }
        else if (a[i] > i + pp || !dif[i]) {
            ops[i] = -1;
        }
        else {
            ops[i] = (i + pp - a[i] - 1) / dif[i];
            a[i] += dif[i] * ops[i];
            ops[i] *= k;
            ind.insert(i);
        }
    }
    rep(i, 1, k) {
        if (!ind.size()) {
            break;
        }
        auto itr = ind.begin();
        while (itr != ind.end() && *itr <= v[i]) {
            a[*itr]++;
            if (a[*itr] == *itr + pp) {
                ops[*itr] += i;
                auto jtr = itr;
                jtr++;
                ind.erase(*itr);
                itr = jtr;
            }
            else {
                itr++;
            }
        }
    }
    return ops;
}

void solve() {
    int n, k;
    ll d;
    cin >> n >> k >> d;
    vl a(n + 1), v(k + 1), l, r;
    rep(i, 1, n) {
        cin >> a[i];
    }
    rep(i, 1, k) {
        cin >> v[i];
    }
    l = foo(n, k, d, a, v, 0);
    r = foo(n, k, d, a, v, 1);
    vpl arr;
    rep(i, 1, n) {
        if (l[i] != -1 && l[i] < d) {
            if (r[i] == -1) {
                r[i] = INF;
            }
            arr.pb({l[i], r[i] - 1});
        }
    }
    sort(arr.begin(), arr.end(), [&](const pl & x, const pl & y) {
        if (x.first == y.first) {
            return x.second < y.second;
        }
        return x.first < y.first;
    });
    multiset<ll> q;
    ll ans = (d - 1) / 2;
    for (auto &x : arr) {
        q.insert(x.second);
        while (q.size() && *q.begin() < x.first) {
            q.erase(q.find(*q.begin()));
        }
        ans = max(ans, (d - x.first - 1) / 2 + (ll)q.size());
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
