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

void upd(vvi &points, int v, int l, int r , int i)
{
    points[v][0] = min(l, min(r, i));
    points[v][1] = max(l, max(r, i));
    points[v][2] = min(l, min(r, i));
    points[v][3] = max(l, max(r, i));
}

void solve()
{
    int n, k;
    cin >> n >> k;
    vi a(n + 1), ct(k + 1, 0);
    rep(i, 1, n) cin >> a[i];
    vpi pos(k + 1, {n + 1, -1});
    rep(i, 1, n)
    {
        ct[a[i]]++;
        pos[a[i]].first = min(pos[a[i]].first, i);
        pos[a[i]].second = max(pos[a[i]].second, i);
    }
    irep(i, k - 1, 1)
    {
        pos[i].first = min(pos[i].first, pos[i + 1].first);
        pos[i].second = max(pos[i].second, pos[i + 1].second);
    }    vvi points(k + 1, vi({n + 1, 0, n + 1, 0}));
    rep(i, 1, n)
    {
        int l = pos[a[i]].first, r = pos[a[i]].second;
        upd(points, a[i], l, r, i);
    }
    rep(i, 1, k)
    {
        if (!ct[i])
            cout << 0 << " ";
        else
            cout << 2 + points[i][1] - points[i][0] + points[i][3] - points[i][2] << " ";
    }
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
