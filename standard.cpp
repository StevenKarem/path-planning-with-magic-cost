#include<bits/stdc++.h>
using namespace std;
#define ll long long

/**
 * Edge structure for flow network
 * Represents a directed edge with capacity, flow, and cost
 */
struct Edge {
    int destination;        // Target node
    ll cost;                // Cost per unit flow
    int capacity;           // Maximum flow capacity
    int flow;               // Current flow through edge
    int reverseEdgeIndex;   // Index of reverse edge in target node's adjacency list
};

/**
 * Minimum Cost Maximum Flow (MCMF) solver using SPFA algorithm
 * Finds the minimum cost flow that maximizes the total flow from source to sink
 */
struct MCMF {
    int nodeCount;
    vector<vector<Edge>> graph;
    const int INT_INF = 0x3f3f3f3f;
    const ll LL_INF = 0x3f3f3f3f3f3f3f3f;
    
    MCMF(int nodeCount) {
        this->nodeCount = nodeCount + 1;
        graph.resize(this->nodeCount);
    }

    /**
     * Add directed edge (u -> v) with capacity and cost
     * Also creates reverse edge for residual network
     */
    void addEdge(int from, int to, int capacity, ll cost) {
        Edge forward = {to, cost, capacity, 0, (int)graph[to].size()};
        Edge backward = {from, -cost, 0, 0, (int)graph[from].size()};
        graph[from].push_back(forward);
        graph[to].push_back(backward);
    }

    /**
     * Computes minimum cost maximum flow from source to sink
     * Returns (total_cost, total_flow)
     */
    pair<ll, ll> minCostMaxFlow(int source, int sink) {
        int totalFlow = 0;
        ll totalCost = 0;
        
        // Arrays for SPFA (Shortest Path Faster Algorithm)
        vector<int> nodeState(nodeCount);      // 0=unvisited, 1=in_queue, 2=not_processed
        vector<int> parent(nodeCount);          // Parent node in shortest path
        vector<int> parentEdgeIndex(nodeCount); // Edge index to parent
        vector<ll> distance(nodeCount);         // Shortest distance from source
        
        deque<int> queue;
        
        // Repeat until no augmenting path exists
        while (true) {
            // Initialize distances and states
            for (int i = 0; i < nodeCount; i++) {
                nodeState[i] = 2;
                distance[i] = LL_INF;
                parent[i] = -1;
            }
            
            // Start SPFA from source
            nodeState[source] = 1;
            queue.clear();
            queue.push_back(source);
            distance[source] = 0;
            
            // SPFA: Find shortest path in residual graph
            while (!queue.empty()) {
                int currentNode = queue.front();
                queue.pop_front();
                nodeState[currentNode] = 0;
                
                // Check all outgoing edges
                for (int i = 0; i < (int)graph[currentNode].size(); i++) {
                    Edge& edge = graph[currentNode][i];
                    
                    // Skip if edge is saturated or doesn't improve distance
                    if (edge.flow >= edge.capacity || 
                        distance[edge.destination] <= distance[currentNode] + edge.cost) {
                        continue;
                    }
                    
                    // Relax edge
                    int targetNode = edge.destination;
                    distance[targetNode] = distance[currentNode] + edge.cost;
                    parent[targetNode] = currentNode;
                    parentEdgeIndex[targetNode] = i;
                    
                    // Add to queue if not already in queue
                    if (nodeState[targetNode] == 1) continue;
                    
                    // Use deque for small label first (SLF) optimization
                    if (!nodeState[targetNode] || (!queue.empty() && 
                        distance[queue.front()] > distance[targetNode])) {
                        queue.push_front(targetNode);
                    } else {
                        queue.push_back(targetNode);
                    }
                    nodeState[targetNode] = 1;
                }
            }
            
            // No augmenting path found
            if (distance[sink] == LL_INF) break;
            
            // Find minimum capacity along augmenting path
            int currentNode = sink;
            int minCapacity = INT_INF;
            while (currentNode != source) {
                Edge& edge = graph[parent[currentNode]][parentEdgeIndex[currentNode]];
                minCapacity = min(minCapacity, edge.capacity - edge.flow);
                currentNode = parent[currentNode];
            }
            
            // Push flow along augmenting path
            currentNode = sink;
            while (currentNode != source) {
                Edge& edge = graph[parent[currentNode]][parentEdgeIndex[currentNode]];
                Edge& reverseEdge = graph[currentNode][edge.reverseEdgeIndex];
                
                edge.flow += minCapacity;
                reverseEdge.flow -= minCapacity;
                totalCost += edge.cost * minCapacity;
                
                currentNode = parent[currentNode];
            }
            
            totalFlow += minCapacity;
        }
        
        return {totalCost, totalFlow};
    }
};

int polynomialDegree;
int polynomialCoefficients[10];

/**
 * Evaluate polynomial at point x
 * Polynomial: c[0] + c[1]*x + c[2]*x^2 + ... + c[d]*x^d
 */
ll evaluatePolynomial(int x) {
    ll result = 0;
    ll powerOfX = 1;  // x^0, x^1, x^2, ...
    
    for (int i = 0; i < polynomialDegree; ++i) {
        result += polynomialCoefficients[i] * powerOfX;
        powerOfX *= x;
    }
    
    return result;
}

void solve() {
    int nodeCount, edgeCount, flowUnits;
    
    // Read problem parameters
    cin >> nodeCount >> edgeCount >> flowUnits >> polynomialDegree;
    polynomialDegree++; // Convert degree to coefficient count
    
    // Read polynomial coefficients
    for (int i = 0; i < polynomialDegree; i++) {
        cin >> polynomialCoefficients[i];
    }
    
    // Initialize MCMF graph
    MCMF mcmf(nodeCount + 5);
    
    // Read graph edges and add edges with cost calculation
    // For each edge, we create k copies with incremental costs
    for (int i = 0; i < edgeCount; i++) {
        int from, to;
        cin >> from >> to;
        
        // Create k edges: 1st, 2nd, 3rd, ..., k-th use of this edge
        // Cost of j-th use: j*P(j) - (j-1)*P(j-1)
        for (int j = 1; j <= flowUnits; j++) {
            ll edgeCost = j * evaluatePolynomial(j) - (j - 1) * evaluatePolynomial(j - 1);
            mcmf.addEdge(from, to, 1, edgeCost);
        }
    }
    
    // Connect source to node 1 with capacity k
    mcmf.addEdge(0, 1, flowUnits, 0);
    
    // Connect node n to sink with capacity k
    mcmf.addEdge(nodeCount, nodeCount + 1, flowUnits, 0);
    
    // Compute and output minimum cost
    cout << mcmf.minCostMaxFlow(0, nodeCount + 1).first << '\n';
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    solve();
    return 0;
}
