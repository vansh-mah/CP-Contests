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

void solve()
{
    int n;
    cin >> n;
    vi a(n);
    rep(i, 0, n - 1) cin >> a[i];
    sort(a.begin(), a.end());
    vi b(n), c(n);
    int j = 0;
    for (int i = 0; i < n; i += 2, j++)
        b[i] = a[j];
    for (int i = 1; i < n; i += 2, j++)
        b[i] = a[j];
    j = 0;
    for (int i = 1; i < n; i += 2, j++)
        c[i] = a[j];
    for (int i = 0; i < n; i += 2, j++)
        c[i] = a[j];
    bool f = 1;
    rep(i, 1, n - 2)
    {
        if ((b[i] > b[i + 1] && b[i] > b[i - 1]) || (b[i] < b[i - 1] && b[i] < b[i + 1]))
            continue;
        else
        {
            f = 0;
            break;
        }
    }
    if (f)
    {
        for (auto x : b)
            cout << x << " ";
        return;
    }
    f = 1;
    rep(i, 1, n - 2)
    {
        if ((c[i] > c[i + 1] && c[i] > c[i - 1]) || (c[i] < c[i - 1] && c[i] < c[i + 1]))
            continue;
        else
        {
            f = 0;
            break;
        }
    }
    if (f)
    {
        for (auto x : c)
            cout << x << " ";
        return;
    }
    cout << -1;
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
    cin >> tt;
    for (int ttt = 1; ttt <= tt; ttt++)
    {
        solve();
        cout << "\n";
    }
}
