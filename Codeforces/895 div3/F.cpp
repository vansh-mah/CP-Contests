#include <bits/stdc++.h>

using namespace std;

#define ll long long
#define INF 1e18
#define pb push_back()
#define rep(a, b, c) for (int(a) = (b); (a) <= (c); ++(a))
#define irep(a, b, c) for (int(a) = (b); (a) >= (c); --(a))
#define pi pair<int, int>
#define pl pair<ll, ll>
#define vi vector<int>
#define vl vector<ll>
#define vpi vector<pair<int, int>>
#define vpl vector<pair<ll, ll>>
#define vvi vector<vector<int>>
#define vvl vector<vector<ll>>
ll M = 1e9 + 7;

void checker(int n, vi &a, vi &c, vi b)
{
    vector<bool> vis(n, 0);
    ll ans = 0;
    for (auto u : b)
    {
        if (vis[a[u - 1]])
            ans += c[u - 1];
        else
            ans += 2ll * c[u - 1];
        vis[u - 1] = 1;
    }
    cout << " " << ans << "\n";
}

void solve()
{
    int n;
    cin >> n;
    vi a(n), c(n), degree(n, 0);
    rep(i, 0, n - 1)
    {
        cin >> a[i];
        a[i]--;
        degree[a[i]]++;
    }
    priority_queue<pi, vpi, greater<pi>> pq;
    rep(i, 0, n - 1)
    {
        cin >> c[i];
        pq.push({c[i], i});
    }
    queue<int> q;
    int m = 0;
    rep(i, 0, n - 1) if (!degree[i]) q.push(i);
    ll ans = 0;
    while (m < n)
    {
        m++;
        if (q.size())
        {
            int u = q.front();
            cout << u + 1 << " ";
            q.pop();
            if (degree[a[u]])
            {
                ans += 2ll * c[u];
                degree[a[u]]--;
                if (!degree[a[u]])
                    q.push(a[u]);
            }
            else
                ans += c[u];
        }
        else
        {
            while (!degree[pq.top().second])
                pq.pop();
            int u = pq.top().second;
            u = a[u];
            cout << u + 1 << " ";
            degree[u] = 0;
            if (degree[a[u]])
            {
                ans += 2ll * c[u];
                degree[a[u]]--;
                if (!degree[a[u]])
                    q.push(a[u]);
            }
            else
                ans += c[u];
        }
    }
    // cout << ans;
    // checker(n, a, c, {3, 2, 1});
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

    int t;
    cin >> t;
    for (int T = 1; T <= t; T++)
    {
        solve();
        cout << "\n";
    }
}
