#include <bits/stdc++.h>

using namespace std;

#define ll long long
#define INF 1e9
#define pb push_back()
#define pr pop_back()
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
ll M = 1e9 + 7;

void solve()
{
    string s;
    cin >> s;
    if (s == "tourist")
        cout << "3858";
    if (s == "ksun48")
        cout << "3679";
    if (s == "Benq")
        cout << "3658";
    if (s == "Um_nik")
        cout << "3648";
    if (s == "apiad")
        cout << "3638";
    if (s == "Stonefeang")
        cout << "3630";
    if (s == "ecnerwala")
        cout << "3613";
    if (s == "mnbvmar")
        cout << "3555";
    if (s == "newbiedmy")
        cout << "3516";
    if (s == "semiexp")
        cout << "3481";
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

    int t;
    t = 1;
    for (int T = 1; T <= t; T++)
    {
        solve();
        cout << "\n";
    }
}
