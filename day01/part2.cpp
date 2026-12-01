#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    freopen("input02.txt", "r", stdin);
    freopen("output02.txt", "w", stdout);

    int x;
    map<int, int> cnt;
    while(cin >> x)
    {
        ++cnt[x];
    }
    set<pair<int, int>> st;
    for (auto x : cnt)
    {
        st.insert({x.second, x.first});
    }
    int res = 1, d = 0;
    for (auto x : st)
    {
        res *= x.second;
        ++d;
        if (d == 3)
        {
            break;
        }
    }
    cout << res << '\n';
}
