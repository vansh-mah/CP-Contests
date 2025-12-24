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
    int n, k, i, j;
    cin >> n >> k;
    vector<int> a(n);
    rep(i, 0, n) cin >> a[i];
    if(k==1)
    {
        cout<<"YES";
        return;
    }
    map<int, vector<int>> arr;
    rep(i, 0, n) arr[a[i]].push_back(i);
    if(k==1)
        cout << "YES";
    else if(a[0]==a[n-1]&&arr[a[0]].size()>=k)
        cout << "YES";
    else if(a[0]==a[n-1])
        cout << "NO";
    else if(arr[a[0]].size()>=k&&arr[a[n-1]].size()>=k&&arr[a[0]][k-1]<arr[a[n-1]][arr[a[n-1]].size()-k])
        cout << "YES";
    else
        cout << "NO";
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