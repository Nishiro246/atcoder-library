#include <bits/stdc++.h>
using namespace std;
using ll = long long;

namespace nissylog
{

    struct UnionFind
    {

        vector<ll> par;
        vector<set<ll>> mem;

        UnionFind(ll n)
        {
            par.resize(2 * (n + 1), -1);
            mem.resize(2 * (n + 1));
            for (ll i = 0; i < 2 * (n + 1); i++)
            {
                mem[i].insert(i);
            }
        }

        ll root(ll x)
        {
            if (par[x] == -1)
                return x;
            return par[x] = root(par[x]);
        }

        void unite(ll u, ll v)
        {
            ll uu = root(u), vv = root(v);
            if (uu == vv)
            {
                return;
            }
            if (mem[uu].size() < mem[vv].size())
            {
                par[uu] = vv;
                for (ll add : mem[uu])
                {
                    mem[vv].insert(add);
                }
            }
            else
            {
                par[vv] = uu;
                for (ll add : mem[vv])
                {
                    mem[uu].insert(add);
                }
            }
            return;
        }

        bool same(ll u, ll v)
        {
            return root(u) == root(v);
        }

        ll out_size(ll n)
        {
            return mem[root(n)].size();
        }
    };

}