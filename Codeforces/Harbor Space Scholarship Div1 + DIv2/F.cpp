#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <map>
#include <utility>
#include <algorithm>
#include <math.h>
#include <cmath>
#include <iomanip>
#include <numeric>
#include <queue>
#include <climits>
#include <cfloat>
#include <sstream>
#include <stack>
#include <unordered_set>
#include <unordered_map>
#include <bitset>
#include <random>
#include <chrono>

using namespace std;

#define rep(a, b, c) for (int(a) = (b); (a) <= (c); ++(a))
#define irep(a, b, c) for (int(a) = (b); (a) >= (c); --(a))
#define vpl vector<pair<long long, long long>>
#define pl pair<long long, long long>
#define vl vector<long long>
#define vpi vector<pair<int, int>>
#define pi pair<int, int>
#define vi vector<int>
#define vvi vector<vector<int>>
#define ll long long
#define INF 1e18
ll M = 1e9 + 7;

int a[1000001];
map<int, int> cord;

void solve()
{
    int n, q;
    cin >> n >> q;
    set<int> p;
    rep(i, 1, n)
    {
        cin >> a[i];
        p.insert(a[i]);
    }

    // coordinate compression
    vi tp;
    int ind = 0;
    for (auto itr : p)
    {
        ind++;
        cord[itr] = ind;
        tp.push_back(itr);
    }
    rep(i, 1, n) a[i] = cord[a[i]];

    // finding next element < a[i] for each a[i]
    vi nextles(n + 1, 0);
    stack<int> s;
    rep(i, 1, n)
    {
        while (s.size() && a[s.top()] > a[i])
        {
            nextles[s.top()] = i;
            s.pop();
        }
        s.push(i);
    }
    while (s.size())
    {
        nextles[s.top()] = n + 1;
        s.pop();
    }

    // storing index of each a[i] in a map
    map<int, vi> posi;
    rep(i, 1, n) posi[a[i]].push_back(i);

    // finding number of ranges for each a[i] such that range includes a[i] and all numbers >= a[i]
    vl ct(ind + 1, 0);
    rep(i, 1, ind)
    {
        // cout << i << ":\n";
        vi t = posi[i];
        int j = 0;
        while (1)
        {
            ct[i]++;
            int x = nextles[t[j]];
            // cout << "[" << t[j] << "," << x - 1 << "] ";
            if (x == n + 1)
                break;
            int l = j + 1, r = t.size() - 1, mid, val = -1;
            while (l <= r)
            {
                mid = l + (r - l) / 2;
                if (t[mid] >= x)
                {
                    val = mid;
                    r = mid - 1;
                }
                else
                    l = mid + 1;
            }
            if (val == -1)
                break;
            j = val;
        }
        // cout << "\n";
    }

    // making prefix sum array for ct
    rep(i, 1, ind)
        ct[i] += ct[i - 1];

    // processing queries
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        int lo = 0, hi = ind - 1, mid, L = n + 1, R = 0;
        while (lo <= hi)
        {
            mid = lo + (hi - lo) / 2;
            if (tp[mid] >= l)
            {
                L = tp[mid];
                hi = mid - 1;
            }
            else
                lo = mid + 1;
        }
        lo = 0;
        hi = ind - 1;
        while (lo <= hi)
        {
            mid = lo + (hi - lo) / 2;
            if (tp[mid] <= r)
            {
                R = tp[mid];
                lo = mid + 1;
            }
            else
                hi = mid - 1;
        }
        if (L > R)
            cout << 0 << "\n";
        else
            cout << 1ll + ct[cord[R]] - ct[cord[L]] << "\n";
    }
}

int main()
{
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    t = 1;
    for (int T = 1; T <= t; T++)
    {
        solve();
        cout << "\n";
    }
}