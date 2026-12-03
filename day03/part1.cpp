#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    freopen("input01.txt", "r", stdin);
    freopen("output01.txt", "w", stdout);

    vector<string> a;
    string s;
    while(cin >> s)
    {
        a.push_back(s);
    }
    int n = a.size(), m = a[0].size(), res = 0;

    auto inbound = [&](const int &i, const int &j) -> bool
    {
        return i > -1 && i < n && j > -1 && j < m;
    };

    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            if (a[i][j] != '#')
            {
                continue;
            }
            for (int k = 1; inbound(i + k, j + k); ++k)
            {
                if (a[i][j + k] == '#' && a[i + k][j] == '#' && a[i + k][j + k] == '#')
                {
                    ++res;
                }
            }
        }
    }
    cout << res << '\n';
}
