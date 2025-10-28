#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k, d;
    cin >> n >> m >> k >> d;

    vector<long long> c(d+1);
    for (int i = 0; i <= d; i++) {
        cin >> c[i];
    }

    // Precompute cost[x] for x = 0..k
    vector<long long> cost(k+1, 0);
    for (int x = 1; x <= k; x++) {
        long long fx = 0;
        long long xp = 1;
        for (int i = 0; i <= d; i++) {
            fx += c[i] * xp;
            xp *= x;
        }
        cost[x] = x * fx;
    }

    // Build graph
    vector<vector<int>> adj(n+1);
    // We'll store edges; also need to know which edges exist
    vector<vector<bool>> has_edge(n+1, vector<bool>(n+1, false));
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        has_edge[u][v] = true;
    }

    // usage[u][v] = how many times edge u->v has been used
    vector<vector<int>> usage(n+1, vector<int>(n+1, 0));

    long long total_cost = 0;

    // Run k iterations
    for (int delivery = 0; delivery < k; delivery++) {
        vector<long long> dist(n+1, LLONG_MAX);
        vector<int> parent(n+1, -1);
        dist[1] = 0;

        using P = pair<long long, int>;
        priority_queue<P, vector<P>, greater<P>> pq;
        pq.push({0, 1});

        while (!pq.empty()) {
            auto [d_val, u] = pq.top();
            pq.pop();
            if (d_val != dist[u]) continue;
            if (u == n) break;

            for (int v : adj[u]) {
                // marginal cost for using u->v one more time
                int cnt = usage[u][v];
                // cnt will be in [0, k-1] since we're sending k-th delivery
                long long marginal = cost[cnt + 1] - cost[cnt];
                if (dist[u] + marginal < dist[v]) {
                    dist[v] = dist[u] + marginal;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        // Reconstruct path and update usage
        int cur = n;
        while (cur != 1) {
            int prev = parent[cur];
            usage[prev][cur]++;
            cur = prev;
        }

        total_cost += dist[n];
    }

    cout << total_cost << '\n';

    return 0;
}