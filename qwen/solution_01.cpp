#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k, d;
    cin >> n >> m >> k >> d;

    vector<long long> c(d + 1);
    for (int i = 0; i <= d; i++) {
        cin >> c[i];
    }

    // Precompute C[x] = x * f(x) for x = 0..k
    vector<long long> C(k + 1, 0);
    for (int x = 1; x <= k; x++) {
        long long fx = 0;
        long long pow_x = 1;
        for (int i = 0; i <= d; i++) {
            fx += c[i] * pow_x;
            pow_x *= x;
        }
        C[x] = x * fx;
    }

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
    }

    // usage[u][v] = how many times edge u->v has been used
    vector<vector<int>> used(n + 1, vector<int>(n + 1, 0));

    long long total_cost = 0;

    for (int delivery = 0; delivery < k; delivery++) {
        vector<long long> dist(n + 1, INF);
        vector<int> parent(n + 1, -1);
        dist[1] = 0;

        using P = pair<long long, int>;
        priority_queue<P, vector<P>, greater<P>> pq;
        pq.push({0, 1});

        while (!pq.empty()) {
            auto [d_u, u] = pq.top();
            pq.pop();
            if (d_u != dist[u]) continue;
            if (u == n) break;

            for (int v : adj[u]) {
                int curr_use = used[u][v];
                // marginal cost for using this edge one more time
                long long marginal = C[curr_use + 1] - C[curr_use];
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
            used[prev][cur]++;
            cur = prev;
        }

        total_cost += dist[n];
    }

    cout << total_cost << endl;

    return 0;
}