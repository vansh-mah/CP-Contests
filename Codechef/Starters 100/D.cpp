#include <bits/stdc++.h>

using namespace std;

#define ll long long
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
#define vvpi vector<vector<pair<int,int>>>

ll M = 1e9 + 7;

int GCD(int x, int y) { return y == 0 ? x : GCD(y, x % y); }

int a[1000][1000];

bool check(vi &t)
{
    sort(t.begin(), t.end());
    rep(j, 0, t.size() - 1) if (t[j] != j) return 0;
    return 1;
}

void solve()
{
    int n;
    cin >> n;
    string ans = "";
    rep(i, 0, n - 1)
    {
        a[0][i] = i;
        if (i)
            ans += "R";
    }
    int ct = 0, val = 0;
    irep(i, n - 1, 0)
    {
        if (ct % 2 == 0)
        {
            rep(j, 1, n - 1)
            {
                if (i == n - 1 || j > 1)
                    ans += "D";
                else
                    ans += "L";
                a[j][i] = val;
                val++;
                val %= n;
            }
        }
        else
        {
            irep(j, n - 1, 1)
            {
                if (j < n - 1)
                    ans += "U";
                else ans += "L";
                a[j][i] = val;
                val++;
                val %= n;
            }
        }
        ct++;
    }
    vi t(n), p(n);
    rep(i, 0, n - 1)
    {
        rep(j, 0, n - 1)
        {
            t[j] = a[i][j];
            p[j] = a[j][i];
        }
        if (!check(t) || !check(p))
        {
            cout << -1;
            return;
        }
    }
    rep(i, 0, n - 1)
    {
        rep(j, 0, n - 1) cout << a[i][j] << " ";
        cout << "\n";
    }
    ans += "U";
    cout << ans;
}

int main()
{
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif

    int tt;
    tt = 1;
    for (int ttt = 1; ttt <= tt; ttt++)
    {
        solve();
        cout << "\n";
    }
}
