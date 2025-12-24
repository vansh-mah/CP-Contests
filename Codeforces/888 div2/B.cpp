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
    int n, i, j, k;
    cin >> n;
    vector<int> a(n);
    rep(i, 0, n) cin >> a[i];
    vector<int> odd, even, pos(n);
    rep(i, 0, n)
    {
        if(a[i]%2)
        {
            pos[i] = 0;
            odd.push_back(a[i]);
        }
        else
        {
            pos[i] = 1;
            even.push_back(a[i]);
        }
    }
    sort(odd.begin(), odd.end());
    sort(even.begin(), even.end());
    j = 0, k = 0;
    rep(i, 0, n)
    {
        if(pos[i])
            a[i] = even[j++];
        else
            a[i] = odd[k++];
    }
    rep(i, 0, n - 1)
        if(a[i]>a[i+1]){cout<<"NO";
        return;
    }
    cout << "YES";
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