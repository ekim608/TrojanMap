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
      
      //main loop; keep exploring until queue is empty
      while (!p_queue.empty()) {
        std::string closest_node = p_queue.top().second; //pop the node with the smallest distance at top of queue
        p_queue.pop();
        
        if (closest_node == end) {break;}  //can stop the loop if the destination is reached
        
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
  std::pair<double, std::vector<std::vector<std::string>>> records;
  return records;
}

// Please use backtracking to implement this function
std::pair<double, std::vector<std::vector<std::string>>> TrojanMap::TravelingTrojan_Backtracking(
                                    std::vector<std::string> location_ids) {
  std::pair<double, std::vector<std::vector<std::string>>> records;
  return records;
}

// Hint: https://en.wikipedia.org/wiki/2-opt
std::pair<double, std::vector<std::vector<std::string>>> TrojanMap::TravelingTrojan_2opt(
      std::vector<std::string> location_ids){
  std::pair<double, std::vector<std::vector<std::string>>> records;
  return records;
}

// This is optional
std::pair<double, std::vector<std::vector<std::string>>> TrojanMap::TravelingTrojan_3opt(
      std::vector<std::string> location_ids){
  std::pair<double, std::vector<std::vector<std::string>>> records;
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
  return res;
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
    return res;
}

/**
 * Given a vector of queries, find whether there is a path between the two locations with the constraint of the gas tank.
 *
 * @param  {std::vector<std::pair<double, std::vector<std::string>>>} Q : a list of queries
 * @return {std::vector<bool> }      : existence of the path
 */
std::vector<bool> TrojanMap::Queries(const std::vector<std::pair<double, std::vector<std::string>>>& q) {
    std::vector<bool> ans(q.size());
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
