#include "trojanmap.h" 

//-----------------------------------------------------
// TODO: Students should implement the following:
//-----------------------------------------------------
/**
 * GetLat: Get the latitude of a Node given its id. If id does not exist, return
 * -1.
 *
 * @param  {std::string} id : location id
 * @return {double}         : latitude
 */
double TrojanMap::GetLat(const std::string &id) {
  if (data.find(id) != data.end()){ //if the find function returns an iterator to end(), means id doesn't exist in the data/unordered map
    return data[id].lat;
  }
  return -1;
}

/**
 * GetLon: Get the longitude of a Node given its id. If id does not exist,
 * return -1.
 *
 * @param  {std::string} id : location id
 * @return {double}         : longitude
 */
double TrojanMap::GetLon(const std::string &id) {
  if (data.find(id) != data.end()){ //if the find function returns an iterator to end(), means id doesn't exist in the data/unordered map
    return data[id].lon;
  }
  return -1;
}

/**
 * GetName: Get the name of a Node given its id. If id does not exist, return
 * "NULL".
 *
 * @param  {std::string} id : location id
 * @return {std::string}    : name
 */
std::string TrojanMap::GetName(const std::string &id) {
  if (data.find(id) != data.end()) { //if the find function returns an iterator to end(), means id doesn't exist in the data/unordered map
    return data[id].name;
  }
  return "NULL";
}

/**
 * GetNeighborIDs: Get the neighbor ids of a Node. If id does not exist, return
 * an empty vector.
 *
 * @param  {std::string} id            : location id
 * @return {std::vector<std::string>}  : neighbor ids
 */
std::vector<std::string> TrojanMap::GetNeighborIDs(const std::string &id) {
  if (data.find(id) != data.end()){ //if the find function returns an iterator to end(), means id doesn't exist in the data/unordered map
    return data[id].neighbors;
  }
  return {};
}

/**
 * GetID: Given a location name, return the id.
 * If the node does not exist, return an empty string.
 * The location name must be unique, which means there is only one node with the name.
 *
 * @param  {std::string} name          : location name
 * @return {std::string}               : id
 */
std::string TrojanMap::GetID(const std::string &name) {
  for (const auto &entry : data) { //iterate through all pairs in the unordered map ("data"). "entry" is a constant reference to a single pair
    if (entry.second.name == name){ //the "second" part of the const "pair" is an instance of the Node class which has a "name" attribute associated with it
      return entry.first; //if the node in the pair has a name that matches the name being passed into  the function, return its corresponding id
    }
  }
  return "";
}

/**
 * GetPosition: Given a location name, return the position. If id does not
 * exist, return (-1, -1).
 *
 * @param  {std::string} name          : location name
 * @return {std::pair<double,double>}  : (lat, lon)
 */
std::pair<double, double> TrojanMap::GetPosition(std::string name) {
  for (const auto &entry : data) { //iterate through all pairs in the unordered map ("data"). "entry" is a constant reference to a single pair
    if (entry.second.name == name){ //the "second" part of the const "pair" is an instance of the Node class which has a "name" attribute associated with it
      
      //if the node in the pair has a name that matches the name being passed into the function,
      //return the node's latitude and longitude (as a pair)
      return std::pair<double, double> (entry.second.lat, entry.second.lon);
    }
  }
  return {-1, -1};
}

/**
 * CalculateEditDistance: Calculate edit distance between two location names
 * @param  {std::string} a          : first string
 * @param  {std::string} b          : second string
 * @return {int}                    : edit distance between two strings
 */
int TrojanMap::CalculateEditDistance(std::string a, std::string b) {
  std::string lowercase_a; //string to hold lowercase version of 'a' (for case insensitive comparison)
  std::string lowercase_b; //same thing as above except for string 'b'
  
  for (char c : a) { //take all lowercase versions of the characters in 'a' and add to "lowercase_a" string
    lowercase_a.push_back(std::tolower(c));
  }
  for (char c : b) { //take all lowercase versions of the characters in 'b' and add to "lowercase_b" string
    lowercase_b.push_back(std::tolower(c));
  }

  //get length of both strings (will be used in dynamic progamming tabulation table)
  int rows = lowercase_a.size();
  int cols = lowercase_b.size();

  //2-D table of size (len1+1)x(len2+1) where dp_tabulation[i][j] = minimum edit distance between first i chars of a and first j chars of b
  //*** The " + 1 " is needed for the rows and columns in the dp table to account for case where either a or b is an empty string
  std::vector<std::vector<int>> dp_tabulation(rows + 1, std::vector<int>(cols + 1, 0));

  //base case-if b is empty, all i characters from a need to be deleted. So each cell in the first column of the table will just be i (number of characters so far in a)
  for (int i = 0; i <= rows; i++) {
    dp_tabulation[i][0] = i;
  }
  //base case-if a is empty, all j characters from b need to be added to a make it equal to b. so j operations are needed for each cell
  for (int j = 0; j <= cols; j++) {
    dp_tabulation[0][j] = j;
  }

  //iteratively build the dp table, row by row
  for (int i = 1; i <= rows; i++){
    for (int j = 1; j <= cols; j++){
      if (lowercase_a[i-1] == lowercase_b[j-1]){ //if the current characters in both a and b match, no new operations needed
        dp_tabulation[i][j] = dp_tabulation[i-1][j-1]; //edit distance is exactly the same as it was for the prefixes without the new character
      }

      else { //otherwise, means characters in a and b do not match

        //dp[i-1][j] + 1 : deleting a character from string "a". If the last character of "a" needs to be deleted, only the first i-1 characters "a" vs the first j characters of "b" need to be compared
        //dp[i][j-1] + 1: inserting a character to "a"
        //dp[i-1][j-1] + 1: replacing a character in "a"
        //*(the + 1 is to account for the current operation)*
        //need to take the minimum of these three options
        dp_tabulation[i][j] = 1 + std::min({dp_tabulation[i - 1][j], dp_tabulation[i][j - 1], dp_tabulation[i - 1][j - 1]});
      }
    }
  }
  return dp_tabulation[rows][cols]; //last row and last column cell will have edit distance between the full strings a and b
}

/**
 * FindClosestName: Given a location name, return the name with the smallest edit
 * distance.
 *
 * @param  {std::string} name          : location name
 * @return {std::string} tmp           : the closest name
 */
std::string TrojanMap::FindClosestName(std::string name) {
  std::string tmp = ""; //start with a dummy word (this will hold the name with the smallest edit distance)

  int smallest_edit_distance = INT_MAX; //start with largest possible integer value

  for (const auto &pair : data) { //iterate through each pair in the "data" map
    const auto &node = pair.second; //the value (or pair.second) in the "data" unordered_map is a node object
    
    int edit_dist = CalculateEditDistance(name, node.name); //use CalculateEditDistance to compute the edit distance between input name and a node's name
    
    if (edit_dist < smallest_edit_distance) { //if a node's edit distance is less than the smallest one seen so far, replace it with this new one
      smallest_edit_distance = edit_dist; //replace old edit distance with new one
      tmp = node.name; //tmp is now the location name that has the smallest edit distance seen so far
    }
  }

  return tmp;
}

/**
 * Autocomplete: Given a parital name return all the possible locations with
 * partial name as the prefix. The function should be case-insensitive.
 *
 * @param  {std::string} name          : partial name
 * @return {std::vector<std::string>}  : a vector of full names
 */
std::vector<std::string> TrojanMap::Autocomplete(std::string name) {
  
  std::vector<std::string> results;
  
  if (name.empty()) {return results;} //if the "name" string is an empty string just immediately return the empty vector

  
  std::string lowercase_input;
  for (char c : name) {
    lowercase_input += std::tolower(c); //convert input to all lowercase characters; gradually build the string
  }


  //this loop will iterate through all entries in the "data" unordered map
  for (auto &entry : data) {
    std::string lowercase_node_name; //string to hold the lowercase version of a node's name

    for (char c : entry.second.name) { //"entry.second.name" gets the "name" attribute of the node
      lowercase_node_name += std::tolower(c); //build the temporary string that has the lowercase version of the node's name
    }

    //check if the node's name starts with the lowercase version of input
    if (lowercase_node_name.find(lowercase_input) == 0) {  //should match starting at beginning (index 0)
      results.push_back(entry.second.name); //store original version of name that isn't converted to all lowercase
    }
  }
  return results;
}


/**
 * GetAllCategories: Return all the possible unique location categories, i.e.
 * there should be no duplicates in the output.
 *
 * @return {std::vector<std::string>}  : all unique location categories
 */
std::vector<std::string> TrojanMap::GetAllCategories() {
  std::unordered_set<std::string> seen; //set to keep track of whether the location was already seen

  for (const auto &location :  data){ //iterate through all entries given in the data csv file
    for (const auto &location_attribute : location.second.attributes){ //check all attributes for each individual location
      seen.insert(location_attribute); //add it to the seen list; duplicates won't be addded twice since it is an unordered_set
      }
    }
  return std::vector<std::string>(seen.begin(), seen.end()); //use the vector constructor that takes 2 iterators (from the "seen" set) and copies over all the elements
}

/**
 * GetAllLocationsFromCategory: Return all the locations of the input category (i.e.
 * 'attributes' in data.csv). If there is no location of that category, return
 * (-1, -1). The function should be case-insensitive.
 *
 * @param  {std::string} category         : category name (attribute)
 * @return {std::vector<std::string>}     : ids
 */
std::vector<std::string> TrojanMap::GetAllLocationsFromCategory(
    std::string category) {

  std::vector<std::string> res; //vector of ids that match category (to be filled)

  std::string lowercase_category; //need to convert input to lowercase to allow function to be case insensitive
  
  for (char c : category) {
    lowercase_category += std::tolower(c); //incrementally build the lowercase version of the category
  }
  
  
  for (const auto &pair : data) {//iterate through all pairs in the "data" map

    const auto &node = pair.second; //the values (pair.second) of each pair in the unordered_map are the nodes themselves

    for (const auto &attrib : node.attributes) {//individually check each of the attributes (if there are multiple) of the node
      std::string lowercase_attribute;

      for (auto c : attrib) {
        lowercase_attribute += std::tolower(c); //need to convert each potential character in one of the node's attributes to lower case to compare with lowercase_category
      }

      if (lowercase_attribute == lowercase_category) {
        res.push_back(node.id);  //store the node ID
        break; //attribute was found so no need to check other attributes for this node
      }
    }
  }

  //if no matches found, return (-1,-1)
  if (res.empty()) {
    res = {"-1", "-1"};
  }

  return res;
}

/**
 * GetLocationRegex: Given the regular expression of a location's name, your
 * program should first check whether the regular expression is valid, and if so
 * it returns all locations that match that regular expression.
 *
 * @param  {std::regex} location name      : the regular expression of location
 * names
 * @return {std::vector<std::string>}     : ids
 */
std::vector<std::string> TrojanMap::GetLocationRegex(std::regex location) {

  std::vector<std::string> result;
  
  for (const auto &pair : data) { //iterate through all nodes in the dataset
    const auto &node = pair.second;
    
    if (std::regex_match(node.name, location)) { //check if the node's name matches the regex
      result.push_back(node.id);
    }
  }
  return result; //empty if there were no matches
}

/**
 * CalculateDistance: Get the distance between 2 nodes.
 * We have provided the code for you. Please do not need to change this function.
 * You can use this function to calculate the distance between 2 nodes.
 * The distance is in mile.
 * The distance is calculated using the Haversine formula.
 * https://en.wikipedia.org/wiki/Haversine_formula
 * 
 * @param  {std::string} a  : a_id
 * @param  {std::string} b  : b_id
 * @return {double}  : distance in mile
 */
double TrojanMap::CalculateDistance(const std::string &a_id,
                                    const std::string &b_id) {
  // Do not change this function
  Node a = data[a_id];
  Node b = data[b_id];
  double dlon = (b.lon - a.lon) * M_PI / 180.0;
  double dlat = (b.lat - a.lat) * M_PI / 180.0;
  double p = pow(sin(dlat / 2), 2.0) + cos(a.lat * M_PI / 180.0) *
                                           cos(b.lat * M_PI / 180.0) *
                                           pow(sin(dlon / 2), 2.0);
  double c = 2 * asin(std::min(1.0, sqrt(p)));
  return c * 3961;
}

/**
 * CalculatePathLength: Calculates the total path length for the locations
 * inside the vector.
 * We have provided the code for you. Please do not need to change this function.
 * 
 * @param  {std::vector<std::string>} path : path
 * @return {double}                        : path length
 */
double TrojanMap::CalculatePathLength(const std::vector<std::string> &path) {
  // Do not change this function
  double sum = 0;
  for (int i = 0; i < int(path.size()) - 1; i++) {
    sum += CalculateDistance(path[i], path[i + 1]);
  }
  return sum;
}

/**
 * CalculateShortestPath_Dijkstra: Given 2 locations, return the shortest path
 * which is a list of id. Hint: Use priority queue.
 *
 * @param  {std::string} location1_name     : start
 * @param  {std::string} location2_name     : goal
 * @return {std::vector<std::string>}       : path
 */
std::vector<std::string> TrojanMap::CalculateShortestPath_Dijkstra(
    std::string location1_name, std::string location2_name) {
      std::vector<std::string> path; //vector to store the shortest path
      
      //using the GetID function to get the corresponding ID's of the locations
      std::string start = GetID(location1_name);
      std::string end = GetID(location2_name);
      
      if (start.empty() || end.empty()) {return {};} //edge case: if the function returned an empty string for either location, no path can be returned because it wouldn't exist
      
      std::unordered_map<std::string, double> dist; //stores shortest distance from starting node to every other node
      std::unordered_map<std::string, std::string> prev; //stores the previous node (predecessors) in the shortest path
      
      for (auto &pair : data) { //distance from starting location to all other locations starts as infinity
        dist[pair.first] = DBL_MAX;
      }
      dist[start] = 0; //distance from starting node to itself is 0
      
      //priority queue (min-heap). stores (distance, node), smallest distance first
      std::priority_queue<std::pair<double, std::string>, std::vector<std::pair<double, std::string>>, std::greater<std::pair<double, std::string>>> p_queue;
      
      p_queue.push({0, start}); //push the starting node/location onto the priority queue
      
      //variable to track whether destination was reached
      bool dest_reached = false;

      //main loop; keep exploring until queue is empty
      while (!p_queue.empty()) {
        std::string closest_node = p_queue.top().second; //pop the node with the smallest distance at top of queue
        p_queue.pop();
        
        if (closest_node == end) {//can stop the loop if the destination is reached
          dest_reached = true;
          break;
        }
        
        //explore all neighbors of the popped node
        for (auto &neighbor : data[closest_node].neighbors) {

          //take the the shortest distance so far from the start to closest node and add the distance from closest node to its neighbor
          double new_dist = dist[closest_node] + CalculateDistance(closest_node, neighbor);
          
          if (new_dist < dist[neighbor]) { //if the new computed distance is shorter, update distance and predecessor
            dist[neighbor] = new_dist;
            prev[neighbor] = closest_node;
            p_queue.push({dist[neighbor], neighbor});
          }
        }
      }

      //If destination never reached, no path exists.
      if (!dest_reached) {return {};}

      //reconstruct path from end to start using the prev map
      for (std::string location = end; ; location = prev[location]) {
        path.push_back(location);

        if (location == start) {break;} //reached the starting node, so can stop iteration

        //if predecessor missing, path is broken
        if (!prev.count(location)) {return {};}
      }
      
      std::reverse(path.begin(), path.end()); //reverse to get path from start to end
      return path;
}


/**
 * CalculateShortestPath_Bellman_Ford: Given 2 locations, return the shortest
 * path which is a list of id. Hint: Do the early termination when there is no
 * change on distance.
 *
 * @param  {std::string} location1_name     : start
 * @param  {std::string} location2_name     : goal
 * @return {std::vector<std::string>}       : path
 */
std::vector<std::string> TrojanMap::CalculateShortestPath_Bellman_Ford(
    std::string location1_name, std::string location2_name) {
      
      std::vector<std::string> path; //vector to store the shortest path
      
      //using the GetID function to get the corresponding ID's of the locations
      std::string start = GetID(location1_name);
      std::string end = GetID(location2_name);

      if (start.empty() || end.empty()) {return {};} //edge case: if the function returned an empty string for either location, no path can be returned because it wouldn't exist
      
      std::unordered_map<std::string, double> dist; //stores shortest distance from starting node to every other node
      std::unordered_map<std::string, std::string> prev; //stores the previous node (predecessors) in the shortest path
      
      for (auto &pair : data) { //distance from starting location to all other locations starts as infinity
        dist[pair.first] = DBL_MAX;
      }
      dist[start] = 0; //distance from starting node to itself is 0
      

      for (size_t i = 0; i < data.size() - 1; i++) { //algorithm can run at most n-1 times where n is the total number of nodes
        bool updated = false; //boolean variable to keep track if any distance changed. if so, can exit the loop early
        
        for (auto &pair : data) { //check every pair in the data map
          std::string curr_node = pair.first;
          
          if (dist[curr_node] == DBL_MAX) {continue;} //skip if node is unreachable
          
          //for every neighbor of the current node, calculate distance from node to neighbor
          for (auto &neighbor : pair.second.neighbors) {
            double new_dist = dist[curr_node] + CalculateDistance(curr_node, neighbor);
            
            if (new_dist < dist[neighbor]) { //if new distance is shorter, update distance and predecessor
              dist[neighbor] = new_dist;
              prev[neighbor] = curr_node;
              updated = true;
            }
          }
        }
        if (!updated) {break;} //if no update happened in this round, can stop now
      }

      //reconstruct path from end to start using the prev map
      for (std::string location = end; !location.empty(); location = prev[location]) {
        path.push_back(location);
        if (location == start) {break;} //reached the starting node, so can stop iteration
      }
      
      std::reverse(path.begin(), path.end()); //reverse to get path from start to end

      if (path.empty() || path.front() != start) { //if path does not start at the start node, return empty. means path is invalid/doesn't exist
        return {};
      } 

      return path;
}

/**
 * Traveling salesman problem: Given a list of locations, return the shortest
 * path which visit all the places and back to the start point.
 *
 * @param  {std::vector<std::string>} input : a list of locations needs to visit
 * @return {std::pair<double, std::vector<std::vector<std::string>>} : a pair of total distance and the all the progress to get final path, 
 *                                                                      for example: {10.3, {{0, 1, 2, 3, 4, 0}, {0, 1, 2, 3, 4, 0}, {0, 4, 3, 2, 1, 0}}},
 *                                                                      where 10.3 is the total distance, 
 *                                                                      and the first vector is the path from 0 and travse all the nodes and back to 0,
 *                                                                      and the second vector is the path shorter than the first one,
 *                                                                      and the last vector is the shortest path.
 */
// Please use brute force to implement this function, ie. find all the permutations.
std::pair<double, std::vector<std::vector<std::string>>> TrojanMap::TravelingTrojan_Brute_force(
                                    std::vector<std::string> location_ids) {

  std::pair<double, std::vector<std::vector<std::string>>> records; //pair to store the best distance with paths that progressively get shorter (where last vector is the shortest)
  std::vector<std::vector<std::string>> curr_path; //stores all the paths along the way to get to the final shortest path

  if (location_ids.empty()) { //edge case where the input is empty (user didn't input anything)
    return {0, {}}; //if so, can just return distance of 0 and an empty vector with no paths
  }
  
  std::string start = location_ids[0]; //fix first node to reduce duplicate cycles
  std::vector<std::string> other_locations(location_ids.begin() + 1, location_ids.end()); //store the remaining locations from the input (will find all permutations of the remaining locations/nodes)
  
  double best_dist = DBL_MAX; //variable to hold best distance found so far
  std::vector<std::string> shortest_path; //will hold shortest path
  
  do { //this loop will try every permutation of the remaining nodes (hence why this is the brute force method)
    
    std::vector<std::string> potential_path = {start}; //build a potential shortest path that starts at the first node in the input
    potential_path.insert(potential_path.end(), other_locations.begin(), other_locations.end()); //add all the remaining nodes (specifically one permutation of the locations)
    potential_path.push_back(start); //path ends once it gets back to the starting point. so add it to the potential path

    double dist = CalculatePathLength(potential_path); //use the helper function to calculate the length of the path

    curr_path.push_back(potential_path); //record the path (for animation)

    if (dist < best_dist) { //if the new calculated distance is shorter than any found so far, update both variables
      best_dist = dist;
      shortest_path = potential_path;
    }
  } while (std::next_permutation(other_locations.begin(), other_locations.end())); //keep generating the next permutation of other_locations until there are no more permutations left

  curr_path.push_back(shortest_path); //add the last path

  //store the shortest distance and shortest path in the pair that will be returned
  records.first = best_dist;
  records.second = curr_path;

  return records; 
}


//helper function for the backtracking Traveling Trojan function (uses simple recursion and DFS)
void TrojanMap::BacktrackingHelper(const std::string &start, //starting node (which is fixed)
    std::vector<std::string> &curr, // current path being built
    std::unordered_set<std::string> &visited, //Set of nodes/locations already visited
    const std::vector<std::string> &all_nodes, //all nodes except the starting node
    double &shortest_dist, //shortest distance found so far
    std::vector<std::string> &shortest_path, //shortest path found so far
    std::vector<std::vector<std::string>> &progress) {//vector of all paths created while finding the shortest path

  if (curr.size() == all_nodes.size() + 1) { //if curr contains start and all other nodes, all the nodes have been visited
    curr.push_back(start); //so close the loop by returning to start

    double dist = CalculatePathLength(curr); //calculate the total distance of this particular complete path

    progress.push_back(curr); //store/save the path (for animation later)

    if (dist < shortest_dist) {//if the current distance "dist" is shorter than any other distance found so far, replace the old value for shortest distance
      shortest_dist = dist;
      shortest_path = curr;
    }
    curr.pop_back(); // removing the closing start node (backtrack)
    return; //return and check other paths that may exist
  }

  //**********if the first condition was not true, means there are still other nodes to consider for this path****************
  
  for (auto &node : all_nodes) { //add each unvisited node to the path
    if (!visited.count(node)) { //only consider nodes not yet used
      curr.push_back(node); //choose this node next
      visited.insert(node); //mark it as visited

      if (curr.size() > 1) { //can compute partial distance if at least 2 nodes were visited
        double dist_so_far = CalculatePathLength(curr);

        //only continue if partial path is still better than best
        if (dist_so_far < shortest_dist) {
          BacktrackingHelper(start, curr, visited, all_nodes, shortest_dist, shortest_path, progress);
        }
      } 
      else { //if curr has only 1 node (just the start), no pruning needed
        BacktrackingHelper(start, curr, visited, all_nodes, shortest_dist, shortest_path, progress);
      }

      visited.erase(node); // undo/unmark the node and pop back up the DFS/recursion tree
      curr.pop_back();  //do the same for the current path being maintained
    }
  }
}



// Please use backtracking to implement this function
std::pair<double, std::vector<std::vector<std::string>>> TrojanMap::TravelingTrojan_Backtracking(
                                    std::vector<std::string> location_ids) {
  std::pair<double, std::vector<std::vector<std::string>>> records; //pair to store the best distance with paths that progressively get shorter (where last vector is the shortest)
  
  std::vector<std::vector<std::string>> curr_path; //vector to be used to eventually store every intermediate path (for animation)

  if (location_ids.empty()) {//edge case where the input is empty (user didn't input anything)
    return {0, {}}; //if so, can just return distance of 0 and an empty vector with no paths
  }

  std::string start = location_ids[0]; //fix the first location as the starting point of the cycle
  std::vector<std::string> locations_(location_ids.begin() + 1, location_ids.end()); //store rest of the other locations (will need to use all permutations)

  std::vector<std::string> curr = {start}; //current path starts with the starting node
  std::unordered_set<std::string> visited; //set to keep track of which nodes have been visited

  double shortest_dis = DBL_MAX; //best/shortest distance is initially infinity
  std::vector<std::string> shortest_pat; //store the shortest path found

  BacktrackingHelper(start, curr, visited, locations_, shortest_dis, shortest_pat, curr_path); //use recursive helper to explore all possibilities

  curr_path.push_back(shortest_pat); //add the final best path as the last snapshot

  //store results in the output pair
  records.first = shortest_dis; //shortest distance
  records.second = curr_path; // all paths along the way to find shortest path

  return records;
}

// Hint: https://en.wikipedia.org/wiki/2-opt
std::pair<double, std::vector<std::vector<std::string>>> TrojanMap::TravelingTrojan_2opt(
      std::vector<std::string> location_ids){
  
  std::pair<double, std::vector<std::vector<std::string>>> records; //pair to store the best distance with paths that progressively get shorter (where last vector is the shortest)

  std::vector<std::vector<std::string>> curr_path; //vector to be used to eventually store every intermediate path (for animation)
  
  if (location_ids.empty()) {//edge case where the input is empty (user didn't input anything)
    return {0, {}};
  }

  std::vector<std::string> path = location_ids;  //start with the input order and close the loop by returning to the start
  path.push_back(location_ids[0]); //close the loop

  bool improved = true; //flag to keep looping while a better path is found

  //repeat until no 2‑opt swap improves the path
  while (improved) {
    improved = false; //initially set to false; assume no better path is found this round

    double best_dist = CalculatePathLength(path); // current path length
    int n = path.size(); // number of nodes in loop

    //nested loop to try all possible 2‑opt swaps
    for (int i = 1; i < n - 2; i++) { // i starts at 1 to keep starting location, "start", fixed
      for (int j = i + 1; j < n - 1; j++) { // j must be ahead of i

        std::vector<std::string> new_path = path; //make a copy of the current path
        std::reverse(new_path.begin() + i, new_path.begin() + j + 1); //reverse the segment from i to j (inclusive)

        double new_dist = CalculatePathLength(new_path); //compute the new path length

        //if the new path is shorter, accept it
        if (new_dist < best_dist) {
          path = new_path; //update path
          best_dist = new_dist; //update best distance
          curr_path.push_back(path); //record improvement
          improved = true; //keep looping
        }
      }
    }
  }


  //from this point, need to normalize final path: rotate and format the cycle so it matches the expected starting point and structure in test case
  
  std::string start = location_ids[0]; // first node (according to the test case) is the required starting node

  if (path.front() != path.back()) { //ensure the loop is properly closed (starting and ending node must be same)
    path.push_back(path.front());
  }

  int n = path.size() - 1; // last element is duplicate start
  int start_index = -1; // index where start appears. initialize as -1

  for (int i = 0; i < n; i++) { //find where the start node appears in the loop
    if (path[i] == start) {
      start_index = i;
      break;
    }
  }

  //build a normalized path that starts at the correct node
  std::vector<std::string> corrected_path;

  if (start_index == -1) {
    //fallback: shouldn't happen, but use path as-is
    corrected_path = path;
  } 
  else {
    //rotate the cycle so it begins at start
    for (int i = 0; i < n; i++) {
      corrected_path.push_back(path[(start_index + i) % n]);
    }
    corrected_path.push_back(start); //close loop
  }

  curr_path.push_back(corrected_path); //add the final normalized path to progress

  //store results
  records.first = CalculatePathLength(corrected_path);  //best distance
  records.second = curr_path;                        //all paths along the way to get to the best/shortest

  return records;

}

/**
 * Given CSV filename, it read and parse locations data from CSV file,
 * and return locations vector for topological sort problem.
 * We have provided the code for you. Please do not need to change this function.
 * Example: 
 *   Input: "topologicalsort_locations.csv"
 *   File content:
 *    Name
 *    Ralphs
 *    KFC
 *    Chick-fil-A
 *   Output: ['Ralphs', 'KFC', 'Chick-fil-A']
 * @param  {std::string} locations_filename     : locations_filename
 * @return {std::vector<std::string>}           : locations
 */
std::vector<std::string> TrojanMap::ReadLocationsFromCSVFile(
    std::string locations_filename) {
  std::vector<std::string> location_names_from_csv;
  std::fstream fin;
  fin.open(locations_filename, std::ios::in);
  std::string line, word;
  getline(fin, line);
  while (getline(fin, word)) {
    location_names_from_csv.push_back(word);
  }
  fin.close();
  return location_names_from_csv;
}

/**
 * Given CSV filenames, it read and parse dependencise data from CSV file,
 * and return dependencies vector for topological sort problem.
 * We have provided the code for you. Please do not need to change this function.
 * Example: 
 *   Input: "topologicalsort_dependencies.csv"
 *   File content:
 *     Source,Destination
 *     Ralphs,Chick-fil-A
 *     Ralphs,KFC
 *     Chick-fil-A,KFC
 *   Output: [['Ralphs', 'Chick-fil-A'], ['Ralphs', 'KFC'], ['Chick-fil-A', 'KFC']]
 * @param  {std::string} dependencies_filename     : dependencies_filename
 * @return {std::vector<std::vector<std::string>>} : dependencies
 */
std::vector<std::vector<std::string>> TrojanMap::ReadDependenciesFromCSVFile(
    std::string dependencies_filename) {
  std::vector<std::vector<std::string>> dependencies_from_csv;
  std::fstream fin;
  fin.open(dependencies_filename, std::ios::in);
  std::string line, word;
  getline(fin, line);
  while (getline(fin, line)) {
    std::stringstream s(line);
    std::vector<std::string> dependency;
    while (getline(s, word, ',')) {
      dependency.push_back(word);
    }
    dependencies_from_csv.push_back(dependency);
  }
  fin.close();
  return dependencies_from_csv;
}

/**
 * DeliveringTrojan: Given a vector of location names, it should return a
 * sorting of nodes that satisfies the given dependencies. If there is no way to
 * do it, return a empty vector.
 *
 * @param  {std::vector<std::string>} locations                     : locations
 * @param  {std::vector<std::vector<std::string>>} dependencies     : prerequisites
 * @return {std::vector<std::string>} results                       : results
 */
std::vector<std::string> TrojanMap::DeliveringTrojan(
    std::vector<std::string> &locations,
    std::vector<std::vector<std::string>> &dependencies) {
      
      std::vector<std::string> result;
      
      //first build adjacency list and indegree map for each of the locations
      std::unordered_map<std::string, std::vector<std::string>> adj_list; //adjacency list: nodes to list of neighbors
      std::unordered_map<std::string, int> indegree; //indegree count for each node (number of edges going into the node)
      
      for (auto location : locations) { //initialize indegree for all locations to 0
        indegree[location] = 0;
      }
      
      //fill adjacency list and indegree counts
      for (auto &depend : dependencies) {
        if (depend.size() != 2) {continue;} //skip if dependency is not size 2 (source, destination), means the line in the CSV file might be incorrectly formatted
        std::string source = depend[0]; //index 0 is source node
        std::string dest = depend[1]; //index 1 is destination node
        adj_list[source].push_back(dest); //mapping source to its list of neighbors
        indegree[dest]++; //since destination has 1 more indegree
      }
        
        //next queue all nodes with indegree 0 (no incoming edges)
        std::queue<std::string> queue_BFS;
        for (auto location : locations) {
          if (indegree[location] == 0) {
            queue_BFS.push(location); //add to queue to visit the node with no incoming edges immediately
          }
        }
        
        //standard BFS implementation with queue. Process the queue until empty
        while (!queue_BFS.empty()) {
          std::string node = queue_BFS.front(); //get the node in the front of the queue
          queue_BFS.pop();
          result.push_back(node); //add node to result ordering
          
          //reduce indegree of neighbors
          for (auto neighbor : adj_list[node]) {
            indegree[neighbor]--; //decrement since one of the prerequisites is satisfied
            
            if (indegree[neighbor] == 0) { //if no more prerequisites, can visit the neighbor, so push onto the queue
              queue_BFS.push(neighbor);
            }
          }
        }
        //checking for cycle
        if (result.size() != locations.size()) {return {};} //if not all nodes were processed, there is a cycle, so no valid ordering
        
        return result; //otherwise return result vector
}

/**
 * inSquare: Give a id retunr whether it is in square or not.
 *
 * @param  {std::string} id            : location id
 * @param  {std::vector<double>} square: four vertexes of the square area
 * @return {bool}                      : in square or not
 */
bool TrojanMap::inSquare(std::string id, const std::vector<double> &square) {
  //vertices of the square are stored in the order (according to README): left, right, upper, and lower
  double longitude = data[id].lon;
  double latitude = data[id].lat; 

  //check if the location's longitude and latitude are within the square's bounds given the ordering in the "square" vector (left, right, upper, and lower)
  return (longitude >= square[0] && longitude <= square[1]) && (latitude <= square[2] && latitude >= square[3]);
}


/**
 * GetSubgraph: Give four vertexes of the square area, return a list of location
 * ids in the squares
 *
 * @param  {std::vector<double>} square         : four vertexes of the square
 * area
 * @return {std::vector<std::string>} subgraph  : list of location ids in the
 * square
 */
std::vector<std::string> TrojanMap::GetSubgraph(std::vector<double> &square) {
  // include all the nodes in subgraph
  std::vector<std::string> subgraph;

  for (const auto &pair : data) { //iterate over all pairs in the data
    if (inSquare(pair.second.id, square)) { //use inSquare to check if the node is within a given square
      subgraph.push_back(pair.second.id); //ad to vector if within bounds of square
    }
  }

  return subgraph;
}



/**
 * This is a DFS Helper function for the cycle detection function below
 * @param {std::string} node: current node being explored
 * @param {std::string} parent: the parent node we came from to get to current node(used to avoid false cycle detection)
 * @param {std::unordered_set<std::string>} &visited: set of nodes already visited
 * @param {std::vector<double>} &square: the 4 bounds of the square area
 * @return {bool}: true if a cycle is found starting from this node
 */
bool TrojanMap::DFSHelper(std::string node, std::string parent, std::unordered_set<std::string> &visited, const std::vector<double> &square) {
  visited.insert(node); //mark the current node as visited

  for (auto &neighbor : data[node].neighbors) { //check all neighbors of current node
    
    if (!inSquare(neighbor, square)) {continue;} //need to make sure neighbors are inside the square subgraph. if not, skip iteration

    if (visited.count(neighbor) == 0) { //if the neighbor is within the square area but not visited yet, make a recursive call
      if (DFSHelper(neighbor, node, visited, square)) { //if the recursive call returns true, means a cycle was found
        return true;
      } 
    }
    else if (neighbor != parent) {  //means neighbor was already visited and it is not the parent, so implies there is a cycle
      return true;
    }
  }
  return false; //if none of the above cases were true, means no cycle is found so return false
}




/**
 * Cycle Detection: Given four points of the square-shape subgraph, return true
 * if there is a cycle path inside the square, false otherwise.
 *
 * @param {std::vector<std::string>} subgraph: list of location ids in the
 * square
 * @param {std::vector<double>} square: four vertexes of the square area
 * @return {bool}: whether there is a cycle or not
 */
bool TrojanMap::CycleDetection(std::vector<std::string> &subgraph, std::vector<double> &square) {
  std::unordered_set<std::string> visited; //set to keep track of visited nodes so far

  //run DFS from each node in the subgraph
  for (auto &id : subgraph) {
    if (visited.count(id) == 0) { //if the location id in the square hasn't been visited yet
      
      if (DFSHelper(id, "", visited, square)) { //call the helper function to explore neighbors (I am using "" as the starting parent node, since the first node doesn't have a parent)
        return true; //cycle found
      }
    }
  }
  return false; //no cycles detected in any component
}

/**
 * FindNearby: Given a class name C, a location name L and a number r,
 * find all locations in class C on the map near L with the range of r and
 * return a vector of string ids
 *
 * @param {std::string} className: the name of the class
 * @param {std::string} locationName: the name of the location
 * @param {double} r: search radius
 * @param {int} k: search numbers
 * @return {std::vector<std::string>}: location name that meets the requirements
 */
std::vector<std::string> TrojanMap::FindNearby(std::string attributesName, std::string name, double r, int k) {
  std::vector<std::string> res;

  std::string start_id = GetID(name); //get the ID of starting location

  std::string lowercase_attribute;
  for (auto c : attributesName) { //make sure attribute name is lowercase for case-insensitive comparison
    lowercase_attribute += std::tolower(c); 
  }

  std::vector<std::pair<double, std::string>> locations; //vector of pairs which will hold the locations within the range r. pair format is: (distance, id)

  for (const auto &pair : data) { //iterate through all nodes in the data
    const std::string &location_id = pair.first; //id
    const auto &node = pair.second; //node attribute

    if (location_id == start_id) {continue;} //making sure not to include the starting location itself to the result

    for (const auto &attribute : node.attributes) { //check if node has the same class/attribute being asked for in the function
      std::string node_attrib;

      for (auto c : attribute) { //convert each of the possible attributes in the node's "attribute" variable to lowercase for comparison
        node_attrib += std::tolower(c); 
      }

      if (node_attrib == lowercase_attribute) { //only if there is a match between one of the node's attributes and the requested attribute, then can compute distance
        double dist = CalculateDistance(start_id, location_id); //calculate distance from the starting node to the node that has a matching attribute

        if (dist <= r) { //only include the location to the result if it is within the search radius r
          locations.push_back({dist, location_id});
        }
      }
    }
  }

  std::sort(locations.begin(), locations.end()); //sort all locations from nearest to farthest

  int iterations = std::min(k, (int)locations.size()); //only take at most k results

  for (int i = 0; i < iterations; i++) { //take up to the k closest locations in "location" vector
    res.push_back(locations[i].second);
  }

  return res;
}


//Dijkstra helper function that works directly with node ID's and not names (for TrojanPath function below)
std::vector<std::string> TrojanMap::DijkstraID(const std::string &start_id, const std::string &end_id) {
  std::vector<std::string> path;

  if (start_id.empty() || end_id.empty()) {return {};} //edge case with invalid/blank ID's. return empty vector

  std::unordered_map<std::string, double> dist; //map to hold shortest known distances from start_id to all other locations
  std::unordered_map<std::string, std::string> prev; //map of predecessors on the shortest path

  //initialize all distances to infinity
  for (auto &pair : data) {
    dist[pair.first] = DBL_MAX;
  }
  dist[start_id] = 0;

  //using min‑heap priority queue
   std::priority_queue<std::pair<double, std::string>, std::vector<std::pair<double, std::string>>, std::greater<std::pair<double, std::string>>> priority_queue;
  priority_queue.push({0, start_id});
  bool reached = false; //boolean to keep track of whether final destination was reached

  //keep looping as long as there are locations to check left in the queue
  while (!priority_queue.empty()) {
    auto [curr_dist, curr_node] = priority_queue.top();
    priority_queue.pop();

    //if destination is reached, stop early
    if (curr_node == end_id) {
      reached = true;
      break;
    }

    //explore neighbors
    for (auto &neighbor : data[curr_node].neighbors) {
      double new_dist = dist[curr_node] + CalculateDistance(curr_node, neighbor);

      if (new_dist < dist[neighbor]) {
        dist[neighbor] = new_dist;
        prev[neighbor] = curr_node;
        priority_queue.push({new_dist, neighbor});
      }
    }
  }

  if (!reached) return {}; //if end_id was never reached, means no path exists

  for (std::string final_dest = end_id; ; final_dest = prev[final_dest]) { //reconstruct path from end_id to start_id
    path.push_back(final_dest);
    if (final_dest == start_id) {break;} //reached starting node, so can end loop and return

    if (!prev.count(final_dest)) {return {};} //edge case: if predecessor missing, path is broken. return empty vector
  }

  //reverse to get vector in the right order (start to end)
  std::reverse(path.begin(), path.end());
  return path;
}



/**
 * Shortest Path to Visit All Nodes: Given a list of locations, return the shortest
 * path which visit all the places and no need to go back to the start point.
 *
 * @param  {std::vector<std::string>} input : a list of locations needs to visit
 * @return {std::vector<std::string> }      : the shortest path
 */
std::vector<std::string> TrojanMap::TrojanPath(
      std::vector<std::string> &location_names) {
    std::vector<std::string> res;
    
    if (location_names.empty()) {return res;} //edge case: no locations, so just return empty vector
    
    
    std::vector<std::string> location_ids; //first convert location names in "location_names" to ID's and store in vector
    for (auto &name : location_names) {
      std::string id = GetID(name); //convert to ID
      if (id != "") { //edge case: just make sure the ID name is valid (i.e. not empty)
        location_ids.push_back(id);
      }
    }
    
    if (location_ids.empty()) {return res;} //edge case: no valid ID's are returned, so return empty vector

    //if only one valid location: just return the shortest path from it to itself (single node)
    if (location_ids.size() == 1) {
      res.push_back(location_ids[0]);
      return res;
    }

    int num_locations = location_ids.size(); //variable to hold total number of locations
    
    //next precompute all-pairs' shortest paths in table
    //table to hold shortest distances from ids[i] to ids[j] (2-D vector)
    std::vector<std::vector<double>> dist(num_locations, std::vector<double>(num_locations, 0));

    //paths[i][j] = actual shortest path (vector of node ID's)
    std::vector<std::vector<std::vector<std::string>>> paths(num_locations, std::vector<std::vector<std::string>>(num_locations));
    
    //compute shortest paths between every pair of locations.
    for (int i = 0; i < num_locations; i++) {
      for (int j = 0; j < num_locations; j++) {
        if (i == j) {continue;} //skip same‑node pairs

        paths[i][j] = DijkstraID(location_ids[i], location_ids[j]); //compute shortest path using Dijkstra
        dist[i][j] = CalculatePathLength(paths[i][j]); //compute distance of that path.
      }
    }

    std::vector<int> permutations(num_locations); //now store all permutations of all the IDs
    for (int i = 0; i < num_locations; i++) { //permute indices [0..n-1]
      permutations[i] = i;
    }
    double best_dist = DBL_MAX; //best/shortest distance starts at infinity

  
    do { //try every possible visiting order.

      std::vector<std::string> potential_path; //will storre temporary path for a given permutation
      double total_dist = 0.0; //total distance traveled for a given permutation
      bool valid = true; //mark if all segments exist

      //build the full path by joining shortest paths between consecutive locations/points
      for (int k = 0; k < num_locations - 1; k++) {
        int curr = permutations[k]; //index of current point
        int next   = permutations[k + 1]; //index of next point

        if (paths[curr][next].empty()) { //if there is no path between these points, mark as invalid
          valid = false;
          break; 
        }
      
        std::vector<std::string> &segment = paths[curr][next]; //retrieve precomputed shortest path segment
      
        //avoid duplicating the start of the segment.
        if (!potential_path.empty() && !segment.empty() && potential_path.back() == segment.front()) {
          potential_path.insert(potential_path.end(), segment.begin() + 1, segment.end());
        } 
        else {
          potential_path.insert(potential_path.end(), segment.begin(), segment.end());
        }
        
        total_dist += dist[curr][next]; //add the distance for this segment to table of shortest distances
      }

      if (!valid) {continue;} //if any segment was invalid, skip permutation
    
      //if current distance is the best/shortest so far, replace the old value
      if (total_dist < best_dist) {      
        best_dist = total_dist;
        res = potential_path;
      }
    
    } while (std::next_permutation(permutations.begin(), permutations.end()));  //continue until all permutations have been tested
    return res;
}


/**
 * Given a vector of queries, find whether there is a path between the two locations with the constraint of the gas tank.
 *
 * @param  {std::vector<std::pair<double, std::vector<std::string>>>} Q : a list of queries
 * @return {std::vector<bool> }      : existence of the path
 */
std::vector<bool> TrojanMap::Queries(const std::vector<std::pair<double, std::vector<std::string>>>& q) {
  
  std::vector<bool> ans; //vector to store the true/false result for each query
  ans.reserve(q.size()); //reserve space to avoid reallocations

  //process each query separately
  for (auto &query : q) {

    double tank = query.first; //maximum distance allowed per hop
    std::string start_location = GetID(query.second[0]); //convert starting location name to its corresponding ID
    std::string end_location   = GetID(query.second[1]); //convert ending location name to its corresponding ID

    if (start_location.empty() || end_location.empty()) {//edge case: if either location name does not exist in the map, answer is false
      ans.push_back(false);
      continue;  //move to next query
    }

    std::queue<std::string> bfs;  //create queue for BFS traversal
    bfs.push(start_location); //begin BFS from the starting location/node

    std::unordered_set<std::string> visited; //track visited nodes to avoid infinite loops
    visited.insert(start_location); //mark starting position as visited

    bool reachable = false; //will become true if destination is reached

    //start the BFS traversal: explore only edges whose distance <= tank
    while (!bfs.empty()) {

      std::string curr = bfs.front();  //get the next node to explore from queue
      bfs.pop();

      if (curr == end_location) { //reached the destination, so traversal is done
        reachable = true;
        break;
      }

      //explore all neighbors of the current node.
      for (auto &neighbor : data[curr].neighbors) {

        double dist = CalculateDistance(curr, neighbor); //compute the distance from current location to neighbor

        //only follow  edge if the distance is <= tank (car can make the hop) and neighbor hasn't been visited yet
        if (dist <= tank && !visited.count(neighbor)) {
          visited.insert(neighbor); //mark neighbor as visited
          bfs.push(neighbor); //add neighbor to BFS queue
        }
      }
    }
    ans.push_back(reachable); //store the result for this query in answer
  }
    return ans;
}

/**
 * CreateGraphFromCSVFile: Read the map data from the csv file
 * We have provided the code for you. Please do not need to change this function.
 */
void TrojanMap::CreateGraphFromCSVFile() {
  // Do not change this function
  std::fstream fin;
  fin.open("src/lib/data.csv", std::ios::in);
  std::string line, word;

  getline(fin, line);
  while (getline(fin, line)) {
    std::stringstream s(line);

    Node n;
    int count = 0;
    while (getline(s, word, ',')) {
      word.erase(std::remove(word.begin(), word.end(), '\''), word.end());
      word.erase(std::remove(word.begin(), word.end(), '"'), word.end());
      word.erase(std::remove(word.begin(), word.end(), '{'), word.end());
      word.erase(std::remove(word.begin(), word.end(), '}'), word.end());
      if (count == 0)
        n.id = word;
      else if (count == 1)
        n.lat = stod(word);
      else if (count == 2)
        n.lon = stod(word);
      else if (count == 3)
        n.name = word;
      else {
        word.erase(std::remove(word.begin(), word.end(), ' '), word.end());
        if (isalpha(word[0])) n.attributes.insert(word);
        if (isdigit(word[0])) n.neighbors.push_back(word);
      }
      count++;
    }
    data[n.id] = n;
  }
  fin.close();
}