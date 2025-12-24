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
    int n;
    cin >> n;
    vpi a(n);
    rep(i, 0, n - 1) cin >> a[i].first >> a[i].second;
    map<int, int> ct;
    set<int> arr;
    sort(a.begin(), a.end(), [&](pi & a, pi & b)
    {   if (a.first == b.first)
            return a.second < b.second;
        return a.first < b.first;
    });
    rep(i, 0, n - 1) ct[a[i].second]++;
    int ans = INF;
    rep(i, 0, n - 1)
    {
        ct[a[i].second]--;
        if (!ct[a[i].second])
            ct.erase(a[i].second);
        int mv = -1;
        if (ct.size())
        {
            mv = ct.rbegin()->first;
            ans = min(ans, abs(a[i].first - mv));
        }
        if (arr.size())
        {
            auto itr = arr.lower_bound(a[i].first);
            if (itr != arr.end())
            {
                if (mv == -1 || *itr >= mv)
                    ans = min(ans, abs(a[i].first - *itr));
            }
            if (itr != arr.begin())
            {
                itr--;
                if (mv == -1 || *itr > mv)
                    ans = min(ans, abs(a[i].first - *itr));
            }
        }
        arr.insert(a[i].second);
    }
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
    cin >> tt;
    for (int TT = 1; TT <= tt; TT++)
    {
        solve();
        cout << "\n";
    }
}
