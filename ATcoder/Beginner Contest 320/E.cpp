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
    int n, m;
    cin >> n >> m;
    vl have(n, 0);
    set<int> queue;
    rep(i, 0, n - 1) queue.insert(i);
    vvl a(m, vl(3));
    rep(i, 0, m - 1) cin >> a[i][0] >> a[i][1] >> a[i][2];
    priority_queue<pl, vpl, greater<pl>> pq;
    rep(i, 0, m - 1)
    {
        while (pq.size() && pq.top().first <= a[i][0])
        {
            queue.insert(pq.top().second);
            pq.pop();
        }
        if (queue.size())
        {
            int person = *queue.begin();
            queue.erase(person);
            have[person] += a[i][1];
            pq.push({a[i][0] + a[i][2], person});
        }
    }
    for (auto x : have)
        cout << x << "\n";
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
    for (int TT = 1; TT <= tt; TT++)
    {
        solve();
        cout << "\n";
    }
}
