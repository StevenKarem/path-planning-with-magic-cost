# Solution to "Path Planning with Magic Cost"

## Problem Summary

We are given a directed graph with nodes and edges. Each edge can be traversed multiple times (up to $k$ times), and the cost for the $j$-th traversal is based on a polynomial function $P(j)$. The objective is to send $k$ units of flow from node 1 to node $n$ with **minimum total cost**.

---

## Key Observations

- When we use an edge multiple times, each usage adds an extra cost based on a polynomial function $P(x)$.
  
- If we want to use an edge $j$ times, we are essentially adding one more usage on top of already using it $j-1$ times.
  
- So, to model this incremental cost of the $j$-th usage, we calculate the ```difference in total cost``` between using the edge $j$ times and $j-1$ times:

  $$
  \text{Incremental Cost}_j = j \cdot P(j) - (j-1) \cdot P(j-1)
  $$

- This formula tells us how much more cost is added if we decide to use this edge for the $j$-th time, after having already used it $j-1$ times.
  
- By assigning this value as the cost of the $j$-th unit flow on the edge, we simulate the increasing penalty of repeated usage.

---

## Approach

We use the **Min-Cost Max-Flow** algorithm to simulate sending $k$ units of flow from source to sink, while minimizing the total cost based on polynomial weights.

### Graph Construction

- We model the network using a flow graph with edge capacities and costs.
- For every edge $(u, v)$, we add $k$ copies of the edge with capacity 1 and increasing cost based on $\text{cost}_j$.
- A super source (node 0) is connected to node 1 with capacity $k$ and cost 0.
- A super sink (node $n+1$) is connected from node $n$ with capacity $k$ and cost 0.
- **To limit the total amount of flow to exactly $k$, we add a single edge of capacity $k$ from the super source to node 1 and from node n to the super sink.**

---

## Polynomial Cost

The cost polynomial is defined as:

$$
P(x) = \sum_{i=0}^{d} \text{pol}[i] \cdot x^i
$$

Where:
- $\text{pol}[i]$ are the coefficients given in input.
- $d$ is the degree of the polynomial.

The cost for the $j$-th unit of flow over an edge is:

$$
\text{incremental cost} = j \cdot P(j) - (j-1) \cdot P(j-1)
$$

---

## Algorithm

We implemented a **Shortest Path Faster Algorithm (SPFA)** version of Min-Cost Max-Flow:

1. Repeatedly find the shortest augmenting path using SPFA.
2. Augment flow along that path while updating costs and capacities.
3. Stop when no more augmenting paths exist.

The result is the minimum total cost to send $k$ units of flow.

---

## Complexity

Let:
- $E$ be the number of edges in the original graph,
- $k$ be the number of flow units.

Time complexity is approximately:

$$
O(k \cdot E \cdot \log V)
$$

because each edge is added up to $k$ times and the SPFA/Dijkstra is applied repeatedly.

---

## Final Answer

The algorithm prints the **minimum total cost** to send $k$ units of flow from node 1 to node $n$, based on the polynomial cost function.
