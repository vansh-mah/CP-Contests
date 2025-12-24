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

using namespace std;

#define ll long long
#define rep(a, b, c) for (int(a) = (b); (a) < (c); ++(a))
#define irep(a, b, c) for (int(a) = (b); (a) >= (c); --(a))
#define INF 1e18

ll M = 1000000007;

void solve(int T)
{
    int q;
    cin >> q;
    char ch;
    int x;
    set<int> arr;
    vector<vector<int>> ans(1000001);
    vector<pair<int, int>> op;
    int i = 0;
    while (q--)
    {
        cin >> ch;
        if (ch == '?')
            cout << ans[i][ans[i].size() - 1] << "\n";
        else if (ch == '+')
        {
            cin >> x;
            op.push_back({1, x});
            arr.insert(x);
            i++;
            ans[i].push_back(arr.size());
        }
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
        solve(T);
        cout << "\n";
    }
}