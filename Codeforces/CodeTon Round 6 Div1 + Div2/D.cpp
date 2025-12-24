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

class Compare {
public:
    bool operator()(const pl &a, const pl &b)
    {
        if (a.first == b.first)
            return a.second < b.second;
        return a.first > b.first;
    }
};

void solve()
{
    int n;
    ll k;
    cin >> n;
    vl ans(n + 2, 0);
    priority_queue<pl, vpl, Compare> pq;
    rep(i, 1, n)
    {
        cin >> k;
        pq.push({k, i});
    }
    cin >> k;
    ll c = -1, bought = 0, pref = 0;
    while (pq.size() && k)
    {
        pi x = pq.top();
        pq.pop();
        ll cost = x.first, ind = x.second;
        if (!bought)
        {
            ll y = k / cost;
            k -= y * cost;
            ans[1] += y;
            ans[ind + 1] -= y;
            c = cost;
            bought = y;
            pref = ind;
        }
        else
        {
            if (ind <= pref)
                continue;
            ll l = 0, r = bought, mid, val = -1;
            while (l <= r)
            {
                mid = l + (r - l) / 2;
                ll y = k + mid * c;
                ll z = y / cost;
                if (z >= mid)
                {
                    val = mid;
                    l = mid + 1;
                }
                else
                    r = mid - 1;
            }
            if (val == -1)
                continue;
            k += val * c;
            ll y = k / cost;
            k -= y * cost;
            ans[pref + 1] += val;
            ans[1] -= val;
            ans[1] += y;
            ans[ind + 1] -= y;
            c = cost;
            bought = y;
            pref = ind;
        }
    }
    rep(i, 1, n)
    {
        ans[i] += ans[i - 1];
        cout << ans[i] << " ";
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
