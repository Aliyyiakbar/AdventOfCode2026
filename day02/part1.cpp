#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    freopen("input01.txt", "r", stdin);
    freopen("output01.txt", "w", stdout);

    string c = "roygbv", s, tmp;
    while(cin >> tmp)
    {
        s += tmp;
    }
    int pos = 0, res = 0;
    for (int i = 0; i < (int)s.size(); ++i)
    {
        int d = (c.find(s[i]) - pos + 6) % 6;
        if (d == 0)
        {
            d = 6;
        }
        res += d;
        pos = c.find(s[i]);
    }
    cout << res << '\n';
}
