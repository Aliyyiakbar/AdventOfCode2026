#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    freopen("input01.txt", "r", stdin);
    freopen("output01.txt", "w", stdout);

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
    auto it = st.rbegin();
    while(it != st.rend())
    {
        res *= (it -> second);
        ++d;
        ++it;
        if (d == 3)
        {
            break;
        }
    }
    cout << res << '\n';
}
