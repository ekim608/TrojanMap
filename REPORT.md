
High-level Overview:

The map itself is represented as an adjacency list (which is implemented as an unordered_map) that maps location ID's to their Nodes, which in turn contain lists of their neighbors and attributes. Each node also contains information regarding the location's coordinates (longitude/latitude), ID, and name.

The overall program is built around this graph abstraction. Functions like Autocomplete, GetPosition, and GetID operate directly on the node data stored in the map and pathfinding algorithms like Dijkstra traverse the adjacency lists to compute shortest paths using geographic distances as edge weights. More complex features—such as the TSP variants—layer additional logic on top of these primitives. 

<p align="center"><img src="img/all.png" alt="All" width="500"/></p>


This implementation also makes the program easy to extend. Because all data is centralized in the adjacency‑list graph, any new algorithm—cycle detection, clustering, or additional search features—can be implemented by simply traversing or querying the same underlying structure. 

<p align="center"><img src="https://ars.els-cdn.com/content/image/3-s2.0-B9780128037386000070-f07-02-9780128037386.jpg" alt="All" width="500"/></p>


Detailed description of each function and its time complexity:

| Function Name     | Time Complexity| Description |
| GetLat            | O(1)           | Return latitude of a node|
| GetLon            | O(1)           | Return longitude of a node|
| GetName           | O(1)           | Return name of a node for a given ID|
| GetID           | O(1)           | Return ID given a location name|
| GetNeighborIDs | O(num neighbors), (worst case O(n)) |Return ID's of neighboring locations|
| GetPosition  | O(n)   | Return position coordinates given location name |
| Autocomplete | O(n*m); n=num nodes in map, m=average len of location name |Returns location names given partial name|
| GetAllLocationsFromCategory  | O(n)   |returns all locations given a certain "attribute" |
| GetLocationRegex  | O(n*k); n=number of locations, k=length of the name| returns all locations that match a regular expression |
| CalculateEditDistance  | O(m*n); m,n=len of 2 strings | Calculates number of edit to match 2 location name strings |
| FindClosestName  | O(n*k^2); n=number of locations, k=average name length |Returns location name with the smallest edit distance|
| CalculateShortestPath_Dijkstra  | O((v+e)*log⁡(v)); v=number of nodes, e=number of edges | Uses Dijkstra’s algorithm with a priority queue to compute the shortest path between two nodes|
| CalculateShortestPath_Bellman_Ford  | O(v*e)  | Uses Bellman–Ford and relaxes all edges repeatedly until no edges are updated to find shortest path|
| TravelingTrojan_Brute_force  | O(n!)   | Evaluates all permutations of locations to find shortest path to all nodes|
| TravelingTrojan_Backtracking  | O(n!) worst case, best case O(n^2)  | Finds shortest path but also ignores paths whose cost already exceeds the current best |
| TravelingTrojan_2opt  | O(n^2) average, O(n^3) worst case|Starts with an initial route and repeatedly performs 2‑opt swaps to reduce total distance |
| TrojanPath  | O(n!+n^2(v+e)log⁡(v)); n=number of locations, v=total nodes in the map, e=total edges | Finds the shortest path to visit all locations |
| inSquare  | O(n) | Checks which nodes lie inside a rectangular bounding box|
| GetSubgraph  | O(n*d); n=number of nodes in subgraph, d=average degree of node| Extracts a subgraph given a set of nodes|
| CycleDetection  | O(v*e)  | Detects if cycle exists in a given subgraph|
| FindNearby  | O(n)   | Function that iterates through a given nodes, checks if category matches one given by user, and computes distance|
| Queries  | O(v+e) | Finds whether there is a path between the two locations given a gas tank|
| DeliveringTrojan  | O(n+m); where n=num locations, m=number of edges  | Returns nodes given a certain dependency|


Time spent for each function:

| Function Name     | Time Spent|
| GetLat            | 5 min     |
| GetLon            | 5 min     |
| GetName           | 5 min     |
| GetID             | 5 min     |
| GetNeighborID     | 5 min     |
| Autocomplete      | 1.5 hrs   |
| GetAllLocationsFromCategory  | 1 hr   |
| GetLocationRegex  | 2 hrs   |
| GetPosition  | 15 min   |
| CalculateEditDistance  | 3 hrs   |
| FindClosestName  | 1 hrs   |
| CalculateShortestPath_Dijkstra  | 6 hrs   |
| CalculateShortestPath_Bellman_Ford  | 8 hrs   |
| TravelingTrojan_Brute_force  | 7 hrs   |
| TravelingTrojan_Backtracking  | 4 hrs   |
| TravelingTrojan_2opt  | 5 hrs   |
| TrojanPath  | 5 hrs   |
| inSquare  | 2 hrs   |
| GetSubgraph  | 2 hrs   |
| CycleDetection  | 4 hrs   | 
| FindNearby  | 6 hrs   | 
| Queries  | 6 hrs   |
| DeliveringTrojan  | 6 hrs   |


Discussion, Conclusion, and Lessons Learned:
This project was extremely challenging for me, especially given that I took it on alone. One of the most challenging tasks was using and integrating the underlying graph representation and use the functions that were already given or ones that I made myself. This forced me to create easy to use data structures and consistent interfaces early on. One of the biggest lessons I learned was how important it is to choose the right algorithm for each function. It is important to weigh the pros and cons of each algorithm like Dijkstra and Bellman Ford and figure which one will work in the least amount of time (if the algorithm even is feasible) and least amount of memory. 

Implementing Dijkstra from scratch challenged me and made me appreciate the role of priority queues. Also, Bellman‑Ford highlighted the trade‑off between runtime and performance (it can handle negative weights, but is much slower than Dikstra in practice).

For me, implementing TSP was the most challenging but made me learn the most. As inefficient as brute force is, it made me realize how much time backtracking can reduce the time it takes to solve TSP. Debugging was another big learning experience. Many issues came from edge cases like forgetting to check for empty IDs or accidentally duplicating nodes when merging shortest‑path segments. These bugs forced me to write more thorough tests and think carefully about edge cases. By the end, I had a much stronger sense of how to run tests for graph algorithms especially when dealing with a huge dataset.

Overall, this project strengthened my understanding of graphs, algorithm design, unit testing, and runtime analysis. It also gave me the chance to think about trade‑offs between using certain algorithms in terms of optimality and efficiency. Overall, I am happy to have done this project given the amount of knowledge I gained.


Tables for Functions:

Autocomplete Table:
| Partial Name      | Time Taken | 
| ----------------- | ---------- |
| 'Chi'             |  2 ms      | 
| "Il Gia"          |  3 ms      | 
| "ra"              |  1 ms      | 
| "Ta"              |  1 ms      | 


Get Position:

| Location Name     | Time Taken | Coordinates                 |
| ----------------- | ---------- |-----------------------------|
| 'Target'          |  2 ms      | Lat: 34.0257, Long: -118.284|
| "Il Giardino"     |  1 ms      | Lat: 34.0252, Long: -118.284|
| "Ralphs"          |  1 ms      | Lat: 34.0318, Long: -118.291|
| "CAVA"            |  2 ms      | Lat: 34.025, Long: -118.284 |



CalculateShortestPath:

| Point A to Point B      | Dijkstra | Bellman Ford| Bellman Ford optimized|
| -------------------- | ----------- |-------------|-----------------------|
| Lululemon - Chase    |  11 ms      | 291027 ms |   3194 ms  |
| City Tacos - Adam's Fuel |  3 ms      | 19322 ms |   1 ms  |
| Ralphs - KFC         |  27 ms      | 92218 ms |   3482 ms  |
| CVS Pharmacy - Foshay Learning Center  |  65 ms      | 77149 ms |   3115 ms  |
| The Hoxton - Target  |  44 ms      | 121493 ms |   3677 ms  |
| Chevron 2 - Stimson House  |  22 ms      | 78112 ms |   3119 ms  |
| Adams & Hoover - Target  |  9 ms      | 81223 ms |   3884 ms  |
| Pizza King - Popeyes 1  |  8 ms      | 100242 ms |   4273 ms  |
| Burger King 1 - Mercado la paloma |  29 ms      | 277181 ms |   4902 ms  |
| The Mirage - The Hoxton |  79 ms      | 19284 ms |   3774 ms  |
| George Tirebiter - Target |  17 ms      | 16407 ms |   4716 ms  |
| Starbucks 2 - USC Parking |  14 ms      | 18722 ms |   3537 ms  |
| USC Village Gym - Ralphs |  25 ms      | 21809 ms |   4031 ms  |
| USC Credit Union - CAVA |  7 ms      | 11237 ms |   2928 ms  |
| Rossoblue - Il Giardino |  33 ms      | 10936 ms |   5524 ms  |


Cycle Detection:
| Left Bound     | Right Bound | Upper Bound| Lower Bound | Time Taken | Cycle?|
| -------------- | ----------- |------------|-------------|------------|-------|
| -118.300       | -118.200    | 34.030     | 34.010      | 1 ms       | Yes   |
| -118.211       | -118.220    | 34.030     | 34.020      | 0 ms       | No    |
| -118.322       | -118.260    | 34.010     | 34.030      | 0 ms       | No    |
| -118.310       | -118.295    | 34.000     | 34.030      | 0 ms       | No    |
| -118.299       | -118.264    | 34.032     | 34.011      | 1 ms       | Yes   |


Topological Sort (Delivering Trojan):

| LOCATIONS        | DEPENDENCIES       | TIME TAKEN|
|----------------- |--------------------|-----------|
|(see locations 1) |(see Dependencies 1)| 5 ms      |
|(see locations 2) |(see Dependencies 2)| 1 ms      |
|(see locations 3) |(see Dependencies 3)| 2 ms      |

Locations 1:
Ralphs
KFC
Chick-fil-A
Lululemon
City Tacos
CVS Pharmacy
Pizza King
The Mirage
George Tirebiter
USC Village Gym

Dependencies 1:
Ralphs,Lululemon
Ralphs,City Tacos
City Tacos,Pizza King


Locations 2:
CVS Pharmacy
Pizza King
The Mirage
George Tirebiter
USC Village Gym

Dependencies 2:
CVS Pharmacy,Pizza King
The Mirage,USC Village Gym
George Tirebiter,Pizza King


Locations 3:
Ralphs
KFC
Chick-fil-A
Lululemon
City Tacos
CVS Pharmacy
Pizza King

Dependencies 3:
Chick-fil-A,Lululemon
Ralphs,City Tacos
City Tacos,Pizza King


Traveling Salesman:
(For this table, timeout value was set as 8 minutes)

| Number of Points     | Brute Force | Backtracking |  2-opt |
| -------------------- | ----------- |--------------|--------|
|        4             |   0 ms      |   0 ms       |   0 ms |
|        6             |   1 ms      |   0 ms       |   0 ms |
|        8             |   732  ms   |  354 ms      | 14 ms  |
|        11            |  561212  ms |  35241 ms    | 62 ms  |
|        12            |   Timeout   |  212983 ms   | 74 ms  |
|        13            |   Timeout   |  Timeout     | 81 ms  |
|        15            |   Timeout   |  Timeout     | 194 ms |