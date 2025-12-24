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

ll M = 1000000007;

void solve(int T)
{
    int n;
    cin >> n;
    vector<int> a(n);
    rep(i, 0, n) cin >> a[i];
    sort(a.begin(), a.end());
    if (a[0] == a[n - 1])
    {
        cout << -1;
        return;
    }
    vector<int> b, c;
    c.push_back(a[n - 1]);
    irep(i, n - 2, 0)
    {
        if (a[i] != a[i + 1])
        {
            while (i >= 0)
            {
                b.push_back(a[i]);
                i--;
            }
            break;
        }
        c.push_back(a[i]);
    }
    cout << b.size() << " " << c.size() << "\n";
    rep(i, 0, b.size()) cout << b[i] << " ";
    cout << "\n";
    rep(i, 0, c.size()) cout << c[i] << " ";
}

int main()
{
    cin.sync_with_stdio(false);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    for (int T = 1; T <= t; T++)
    {
        solve(T);
        cout << "\n";
    }
}