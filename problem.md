# Path Planning with Magic Cost

Time limit:  1 seconds  
Memory limit: 256 megabytes

You're helping a delivery robot plan its routes in a futuristic city made up of **checkpoints (nodes)** and **one-way roads (edges)**. The robot starts at **checkpoint 1** and must deliver `k` packages to **checkpoint n**.

Each package must be delivered using a **simple path** (no repeated checkpoints) from 1 to n. You can reuse roads between different deliveries, but each delivery must take a valid path.

Here's the twist: the robot has a **magic energy system**, and every time it uses a road, the energy cost grows in a nonlinear way. The cost of using a road `x` times is:

$$
 \text{cost} = x \cdot f(x) 
$$

Where `f(x)` is a magic polynomial:

$$
f(x) = c_0 + c_1 \cdot x + c_2 \cdot x^2 + \ldots + c_d \cdot x^d
$$

Your job is to **choose the best set of `k` simple paths** from checkpoint 1 to checkpoint n such that the **total energy cost** over all roads is **minimized**.

## Input

- Four integers:  
  - `n` — number of checkpoints ($1 \leq n \leq 100$)  
  - `m` — number of roads ($0 \leq m \leq 200$)  
  - `k` — number of deliveries ($1 \leq k \leq 50$)  
  - `d` — degree of the polynomial ($1 \leq d \leq 6$)

- One line with `d+1` integers $c_0, c_1, \ldots, c_d$ — the polynomial coefficients ($0 \leq c_i \leq 50$).

- `m` lines each containing two integers `u v` meaning there is a one-way road from checkpoint `u` to `v`.  
  ($1 \leq u, v \leq n$, $u \ne v$)  
  No self-loops or duplicate roads.

It is guaranteed that **at least one path** exists from checkpoint 1 to n.

## Output

Print a single number — the **minimum total energy cost** for the robot to deliver all `k` packages.

## Example

### Input
```
6 7 4 3
0 1 0 2
1 2
1 3
1 4
1 5
2 6
3 6
4 6
```
### output
```
84
``

### Explanation
Here, the optimal solution is to choose the following 4 paths:  
`1 → 2 → 6`, `1 → 3 → 6`, `1 → 4 → 6`, and `1 → 4 → 6`.

Edges `(1,2), (1,3), (2,6), (3,6)` are used once each, contributing:

$$
1 \cdot f(1) + 1 \cdot f(1) + 1 \cdot f(1) + 1 \cdot f(1) = 4 \cdot f(1) = 12
$$

Edges `(1,4)` and `(4,6)` are used twice each, contributing:

$$
2 \cdot f(2) + 2 \cdot f(2) = 4 \cdot f(2) = 72
$$

So the total cost is:

$$
12 + 72 = 84
$$

It cannot achieve a lower cost than **84**