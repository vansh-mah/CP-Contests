#include <bits/stdc++.h>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update>

using namespace std;
#define ll long long
#define ull unsigned long long
#define INF 1e9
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
ll M = 1e9 + 7;

//---------------------------------------------//
ll gcd(ll XX, ll YY) { return YY == 0 ? XX : gcd(YY, XX % YY);}
ll exppow(ll XX, ll YY, ll MM = M) {
    XX %= MM;
    ll ret = 1;
    while (YY > 0) {
        if (YY % 2)
            ret = (ret * XX) % MM;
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
    int n;
    string s;
    cin >> n >> s;
    vi a(n), d(n, 0);
    rep(i, 0, n - 1) {
        cin >> a[i];
        a[i]--;
        d[a[i]]++;
    }
    queue<int> q;
    rep(i, 0, n - 1) {
        if (!d[i]) {
            q.push(i);
        }
    }

    vi ans;
    while (q.size()) {
        int u = q.front();
        q.pop();
        if (s[u] == '1') {
            s[u] = '0';
            s[a[u]] = 1 - (s[a[u]] - '0') + '0';
            ans.pb(u);
        }
        d[a[u]]--;
        if (!d[a[u]]) {
            q.push(a[u]);
        }
    }

    vb vis(n, 0);
    rep(i, 0, n - 1) {
        if (s[i] == '1') {
            vi cycle;
            string t = "";
            int j = i, c = 0;
            while (!vis[j]) {
                vis[j] = 1;
                c += (s[j] == '1');
                cycle.pb(j);
                t += s[j];
                j = a[j];
            }
            if (c % 2) {
                cout << -1;
                return;
            }
            vi r1, r2;
            string q = t;
            int m = cycle.size();
            j = 0;
            while (j < m) {
                if (!j || q[j] == '1') {
                    q[j] = '0';
                    q[(j + 1) % m] = 1 - (q[(j + 1) % m] - '0') + '0';
                    r1.pb(j);
                }
                j++;
            }
            j = 0;
            while (j < m) {
                if (j && t[j] == '1') {
                    t[j] = '0';
                    t[(j + 1) % m] = 1 - (t[(j + 1) % m] - '0') + '0';
                    r2.pb(j);
                }
                j++;
            }
            if (r1.size() > r2.size()) {
                swap(r1, r2);
            }
            for (auto &x : r1) {
                ans.pb(cycle[x]);
            }
        }
    }
    cout << ans.size() << "\n";
    for (auto &x : ans) {
        cout << x + 1 << " ";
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
    for (int TT = 1; TT <= tt; TT++) {
        solve();
        cout << "\n";
    }
}
