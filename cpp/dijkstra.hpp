#include <bits/stdc++.h>
using namespace std;
using ll = long long;

namespace nissylog
{

    class Dijkstra
    {

        // 全部パブリックに置いてるのはあまり良くないかも
    public:
        ll size;
        struct edge
        {
            ll to, cost;
        };
        typedef pair<ll, ll> P;
        priority_queue<P, vector<P>, greater<P>> que;
        vector<vector<edge>> edges;
        vector<ll> total_cost;
        vector<ll> pre_vertex;
        vector<ll> path;

        Dijkstra(ll n)
        {
            size = n;
            edges.resize(n);
            total_cost.resize(n);
            pre_vertex.resize(n);
        }

        void add_edge(ll from, ll to, ll cost = 0)
        {
            edges[from].push_back({to, cost});
        }

        void set_start(ll s)
        {
            total_cost.assign(size, LLONG_MAX);
            pre_vertex.assign(size, -1);
            total_cost[s] = 0;
            que.push(P(0, s));
        }

        void calc_cost()
        {
            while (!que.empty())
            {
                auto [cost, vertex] = que.top();
                que.pop();
                if (total_cost[vertex] < cost)
                    continue;
                for (edge e : edges[vertex])
                {
                    if (total_cost[e.to] <= total_cost[vertex] + e.cost)
                        continue;
                    total_cost[e.to] = total_cost[vertex] + e.cost;
                    pre_vertex[e.to] = vertex;
                    que.push(P(total_cost[e.to], e.to));
                }
            }
        }

        void create_cost_minimizing_path(ll goal)
        {
            ll now = goal;
            while (now != -1)
            {
                path.push_back(now);
                now = pre_vertex[now];
            }
            reverse(path.begin(), path.end());
        }

        void get_ans(ll start, ll goal)
        {
            set_start(start);
            calc_cost();
            create_cost_minimizing_path(goal);
        }
    };

} // namespace nissylog