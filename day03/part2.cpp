#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    freopen("input02.txt", "r", stdin);
    freopen("output02.txt", "w", stdout);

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
            for (int k = 1; k < n; ++k)
            {
                for (int l = 0; l < n; ++l)
                {
                    int x1 = i + l, y1 = j + k;
                    int x2 = i + k + l, y2 = j + k - l;
                    int x3 = i + k, y3 = j - l;
                    if (inbound(x1, y1) && inbound(x2, y2) && inbound(x3, y3) && a[x1][y1] == '#' && a[x2][y2] == '#' && a[x3][y3] == '#')
                    {
                        ++res;
                    }
                }
            }
        }
    }
    cout << res << '\n';
}
