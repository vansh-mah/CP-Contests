#include <bits/stdc++.h>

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
ll M = 1e9 + 7;

void solve()
{
    int n, ai, u = 0, d = 0;
    cin >> n;
    rep(i, 0, n - 1)
    {
        cin >> ai;
        if (ai > 0)
            u++;
        else
            d++;
    }
    vi a(n, 0), b(n, 0);
    rep(i, 0, u - 1) a[i] = i + 1;
    rep(i, u, n - 1) a[i] = a[i - 1] - 1;
    for (int i = 0; i < n; i++)
    {
        if (i)
            b[i] = b[i - 1];
        b[i]++;
        u--;
        if (i < n - 1 && d)
        {
            d--;
            b[i + 1] = 0;
            i++;
        }
    }
    for (auto x : a)
        cout << x << " ";
    cout << "\n";
    for (auto x : b)
        cout << x << " ";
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
    for (int TT = 1; TT <= tt; TT++)
    {
        solve();
        cout << "\n";
    }
}
