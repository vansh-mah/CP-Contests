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

void printPermutations(vector<int> a)
{
    sort(a.begin(), a.end());
    do
    {
        int sum = 0, ma = 0;
        rep(i, 0, a.size())
        {
            cout << a[i] << " ";
            ma = max(ma, a[i] * (i + 1));
            sum += a[i] * (i + 1);
        }
        cout << ": " << sum - ma << "\n";
    } while (next_permutation(a.begin(), a.end()));
}

void solve(int T)
{
    int n;
    cin >> n;
    vector<ll> a(n), b;
    rep(i, 0, n) a[i] = i + 1;
    ll ans = 0;
    rep(i, 1, n + 1)
    {
        b = a;
        for (int j = n - i, k = n - 1; j < k; j++, k--)
            swap(b[j], b[k]);
        ll sum = 0, ma = 0;
        rep(j, 0, n)
        {
            ma = max(ma, b[j] * (j + 1));
            sum += b[j] * (j + 1);
        }
        ans = max(ans, sum - ma);
    }
    cout << ans;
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