#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    freopen("input02.txt", "r", stdin);
    freopen("output02.txt", "w", stdout);

    string c = "roygbv", s, tmp;
    while(cin >> tmp)
    {
        s += tmp;
    }
    map<char, int> mp;
    for (int i = 0; i < (int)s.size(); ++i)
    {
        ++mp[s[i]];
    }
    int pos = 0, res = 0;
    for (int i = 0; i < (int)s.size(); ++i)
    {
        for (int j = 5; j >= 0; --j)
        {
            if (mp[c[(pos + j + 1) % 6]] > 0)
            {
                --mp[c[(pos + j + 1) % 6]];
                res += j + 1;
                pos = (pos + j + 1) % 6;
                break;
            }
        }
    }
    cout << res << '\n';
}
