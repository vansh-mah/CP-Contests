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

using namespace std;

#define ll long long
#define rep(a, b, c) for (int(a) = (b); (a) < (c); ++(a))
#define irep(a, b, c) for (int(a) = (b); (a) >= (c); --(a))

ll M = 1000000007;
vector<vector<int>> adjlist;
vector<int> subtree;
ll ans;

vector<int> doo(vector<int> &a)
{
    int n = a.size();
    vector<int> b;
    rep(i, 0, n)
    {
        b.push_back(a[i]);
        int j = i;
        while (j < n - 1 && a[j] == a[j + 1])
            j++;
        int l = j - i + 1;
        if (l == 1)
            continue;
        if (l == 2)
        {
            b.push_back(a[i]);
            i++;
            continue;
        }
        l--;
        if (l % 2)
        {
            b.push_back(a[i]);
            l--;
        }
        irep(k, j, j - (l / 2) + 1)
            a[k] = a[i] * 2;
        i = j - (l / 2);
    }
    return b;
}

int dpmax(vector<int> &arr)
{
    int n = arr.size();
    sort(arr.begin(), arr.end());
    int sum = 0, tsum;
    rep(i, 0, n) sum += arr[i];
    tsum = sum;
    sum /= 2;
    if (arr[n - 1] >= tsum)
        return arr[n - 1];
    arr = doo(arr);
    n = arr.size();
    bitset<1000001> dp;
    dp.set(0);
    rep(i, 0, n) dp |= dp << arr[i];
    irep(i, sum, 1) if (dp[i]) return i;
    return 0;
}

void dfs(int u, int p)
{
    subtree[u] = 1;
    vector<int> a;
    for (auto v : adjlist[u])
    {
        if (v == p)
            continue;
        dfs(v, u);
        subtree[u] += subtree[v];
        a.push_back(subtree[v]);
    }
    if (a.size() < 2)
        return;
    ll x = dpmax(a);
    ans += x * (subtree[u] - 1 - x);
    return;
}

void solve(int T)
{
    int n;
    cin >> n;
    adjlist.resize(n);
    subtree.resize(n);
    ans = 0;
    rep(i, 0, n - 1)
    {
        int x;
        cin >> x;
        x--;
        adjlist[i + 1].push_back(x);
        adjlist[x].push_back(i + 1);
    }
    dfs(0, -1);
    cout << ans;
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
        solve(T);
        cout << "\n";
    }
}