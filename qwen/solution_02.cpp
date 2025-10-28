#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// Evaluate f(x) = c0 + c1*x + c2*x^2 + ... + cd*x^d
ll eval_poly(const vector<int>& coeffs, ll x) {
    ll res = 0;
    ll power = 1;
    for (int c : coeffs) {
        res += (ll)c * power;
        power *= x;
    }
    return res;
}

// Compute C(x) = x * f(x)
ll total_cost(const vector<int>& coeffs, ll x) {
    if (x == 0) return 0;
    return x * eval_poly(coeffs, x);
}

// Marginal cost: C(x) - C(x-1)
ll marginal_cost(const vector<int>& coeffs, ll x) {
    // x is the new usage count (i.e., we are adding the x-th use)
    return total_cost(coeffs, x) - total_cost(coeffs, x - 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k, d;
    cin >> n >> m >> k >> d;

    vector<int> coeffs(d + 1);
    for (int i = 0; i <= d; i++) {
        cin >> coeffs[i];
    }

    vector<vector<int>> adj(n + 1);
    set<pair<int, int>> edges;
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        edges.insert({u, v});
    }

    // Track how many times each edge is used
    map<pair<int, int>, int> usage;

    ll total_energy = 0;

    // We'll send k units of flow
    for (int delivery = 0; delivery < k; delivery++) {
        vector<ll> dist(n + 1, LLONG_MAX);
        vector<int> parent(n + 1, -1);
        vector<bool> visited(n + 1, false);

        dist[1] = 0;
        using P = pair<ll, int>;
        priority_queue<P, vector<P>, greater<P>> pq;
        pq.push({0, 1});

        while (!pq.empty()) {
            auto [d_val, u] = pq.top();
            pq.pop();
            if (visited[u]) continue;
            visited[u] = true;

            for (int v : adj[u]) {
                if (visited[v]) continue;

                // Current usage of edge (u,v)
                int curr_use = usage[{u, v}];
                ll edge_cost = marginal_cost(coeffs, curr_use + 1);

                if (dist[u] + edge_cost < dist[v]) {
                    dist[v] = dist[u] + edge_cost;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        // Reconstruct path from n to 1
        if (dist[n] == LLONG_MAX) {
            // Should not happen per problem statement
            break;
        }

        total_energy += dist[n];

        // Update usage counts along the path
        int cur = n;
        while (cur != 1) {
            int prev = parent[cur];
            usage[{prev, cur}]++;
            cur = prev;
        }
    }

    cout << total_energy << endl;

    return 0;
}