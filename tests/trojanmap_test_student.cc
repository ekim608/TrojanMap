#include "gtest/gtest.h"
#include "src/lib/trojanmap.h"

//-------------START OF PHASE 1 TESTS-----------------

//-----TEST FOR GETPOSITION FUNCTION-----
TEST(Phase1, GetPosition) {
  TrojanMap m;

  //Foshay Learning Center
  auto position = m.GetPosition("Foshay Learning Center");
  std::pair<double, double> gt1(34.0189016, -118.3070196);
  EXPECT_EQ(position, gt1);

  //Holy Name School
  position = m.GetPosition("Holy Name School");
  std::pair<double, double> gt2(34.0258456, -118.3139644);
  EXPECT_EQ(position, gt2);

  //National Schools
  position = m.GetPosition("National Schools");
  std::pair<double, double> gt3(34.0105691, -118.2820189);
  EXPECT_EQ(position, gt3);

  //Trinity Elementary School
  position = m.GetPosition("Trinity Elementary School");
  std::pair<double, double> gt4(34.0122358, -118.2689631);
  EXPECT_EQ(position, gt4);

  //Location that is not real
  position = m.GetPosition("FAKE SCHOOL");
  std::pair<double, double> gt5(-1, -1);
  EXPECT_EQ(position, gt5);
}


//-----TEST FOR AUTOCOMPLETE FUNCTION-----
TEST(Phase1, Autocomplete) {
  TrojanMap m;
  auto names = m.Autocomplete("The Row House");
  EXPECT_EQ(names.size(), 1);
  EXPECT_EQ(names[0], "The Row House");

}
TEST(Phase1, Autocomplete_CaseSensitivity) {
  TrojanMap m;

  //known locations with "chi" as the starting prefix
  std::unordered_set<std::string> known_locations = {
    "Chick-fil-A",
    "Chipotle",
    "Chinese Street Food"
  };

  //test with upper and lower case
  std::vector<std::string> prefixes = {"Chi", "chi", "cHi", "CHI"};

  for (auto &prefix : prefixes) {
    auto names = m.Autocomplete(prefix); //call the Autocomplete function

    int successful_matches = 0; //variable to keep track of number of times "chi" prefix matches with prefix of each location's name

    for (auto &name : names) {
      if (known_locations.count(name) > 0) {successful_matches++;} //each name in the "names" vector that results from calling Autocomplete should be found in "known_locations"
    }
    EXPECT_EQ(successful_matches, known_locations.size()); //both should equal 3
  }
}

//test empty string. should return an empty vector
TEST(Phase1, Autocomplete_Empty) {
TrojanMap m;
auto empty_names = m.Autocomplete("");
EXPECT_TRUE(empty_names.empty());
}



//-------------START OF PHASE 2 TESTS-----------------

//-----Tests FOR EditDistance-----
TEST(Phase2, EditDistance_ExactMatch) {
  TrojanMap tm;
  EXPECT_EQ(tm.CalculateEditDistance("Ralphs", "Ralphs"), 0);
}

TEST(Phase2, EditDistance_InsertDelete) {
  TrojanMap tm;
  EXPECT_EQ(tm.CalculateEditDistance("KFC", "KFCS"), 1);
  EXPECT_EQ(tm.CalculateEditDistance("Chick-fil-A", "Chick-fil-"), 1);
}

TEST(Phase2, EditDistance_CaseDifference) {
  TrojanMap tm;
  EXPECT_EQ(tm.CalculateEditDistance("usc", "USC"), 0);
}


//-----Tests for GetAllCategories-----
TEST(Phase2, GetAllCategories_ContainsKnown) {
  TrojanMap tm;
  auto categories = tm.GetAllCategories();
  EXPECT_TRUE(std::find(categories.begin(), categories.end(), "restaurant") != categories.end());
}

TEST(Phase2, GetAllCategories_CaseInsensitive) {
  TrojanMap tm;
  auto categories = tm.GetAllCategories();
  int count = std::count(categories.begin(), categories.end(), "food_court");
  EXPECT_EQ(count, 1);
}

TEST(Phase2, GetAllCategories_NoDuplicates) {
  TrojanMap tm;
  auto categories = tm.GetAllCategories();
  auto unique = categories;
  std::sort(unique.begin(), unique.end());
  unique.erase(std::unique(unique.begin(), unique.end()), unique.end());
  EXPECT_EQ(unique.size(), categories.size());
}

//-----Tests for GetAllLocationsFromCategory-----
TEST(Phase2, GetAllLocationsFromCategory_Valid) {
  TrojanMap tm;
  auto locs = tm.GetAllLocationsFromCategory("bar");
  EXPECT_FALSE(locs.empty()); //shoudln't be empty since bar is a real category
}

TEST(Phase2, GetAllLocationsFromCategory_CaseInsensitive) {
  TrojanMap tm;
  auto locs1 = tm.GetAllLocationsFromCategory("Clinic");
  auto locs2 = tm.GetAllLocationsFromCategory("cLinIC");
  std::sort(locs1.begin(), locs1.end());
  std::sort(locs2.begin(), locs2.end());
  EXPECT_EQ(locs1, locs2);
}

TEST(Phase2, GetAllLocationsFromCategory_Invalid) {
  TrojanMap tm;
  auto locs = tm.GetAllLocationsFromCategory("FAKE Category");
  EXPECT_EQ(locs.size(), 2);
  EXPECT_EQ(locs[0], "-1");
  EXPECT_EQ(locs[1], "-1");
}

//GetLocationRegex Tests
TEST(Phase2, GetLocationRegex_NoMatchPattern) {
  TrojanMap tm;
  auto res = tm.GetLocationRegex(std::regex("FAKFAKEKSKA123"));
  EXPECT_TRUE(res.empty());
}

TEST(Phase2, GetLocationRegex_CaseInsensitive) { //case-insensitive matching of a partial substring
  TrojanMap tm;
  auto res1 = tm.GetLocationRegex(std::regex("market", std::regex_constants::icase));
  auto res2 = tm.GetLocationRegex(std::regex("MaRkEt", std::regex_constants::icase));
  std::sort(res1.begin(), res1.end());
  std::sort(res2.begin(), res2.end());
  EXPECT_EQ(res1, res2);
}

TEST(Phase2, GetLocationRegex_SpecialCharacters) { //regular expression with special characters
  TrojanMap tm;
  auto res = tm.GetLocationRegex(std::regex("Chick.*A")); //regex that should match Chick-fil-A
  std::string chickfila_id = tm.GetID("Chick-fil-A"); //id for :chick-fil-a"
  EXPECT_NE(std::find(res.begin(), res.end(), chickfila_id), res.end());  //ensure the ID is present in the results
}


//ShortestPath Tests
TEST(Phase2, ShortestPath_BellmanFord_Valid) {
  TrojanMap tm;
  auto path = tm.CalculateShortestPath_Bellman_Ford("Ralphs", "KFC");
  EXPECT_FALSE(path.empty());
  EXPECT_EQ(path.front(), tm.GetID("Ralphs"));
  EXPECT_EQ(path.back(), tm.GetID("KFC"));
}

TEST(Phase2, ShortestPath_Dijkstra_Valid) {
  TrojanMap tm;
  auto path = tm.CalculateShortestPath_Dijkstra("Ralphs", "Chick-fil-A");
  EXPECT_FALSE(path.empty());
  EXPECT_EQ(path.front(), tm.GetID("Ralphs"));
  EXPECT_EQ(path.back(), tm.GetID("Chick-fil-A"));
}

TEST(Phase2, ShortestPath_CompareDistances) {
  TrojanMap tm;
  auto p1 = tm.CalculateShortestPath_Bellman_Ford("Ralphs", "KFC");
  auto p2 = tm.CalculateShortestPath_Dijkstra("Ralphs", "KFC");
  double d1 = tm.CalculatePathLength(p1);
  double d2 = tm.CalculatePathLength(p2);
  EXPECT_NEAR(d1, d2, 1e-6);
}

//CycleDetection tests
TEST(Phase2, CycleDetection_EmptySubgraph) { //test with empty list of location ID's
  TrojanMap tm;
  std::vector<std::string> subgraph;  //empty graph
  std::vector<double> square = {-118.290, -118.280, 34.020,  34.030};
  EXPECT_FALSE(tm.CycleDetection(subgraph, square));
}

TEST(Phase2, CycleDetection_SingleNode) { //cycle detection with single node/location
  TrojanMap tm;
  std::vector<double> square = {-118.285, -118.284, 34.020,  34.021};

  auto subgraph = tm.GetSubgraph(square);

  EXPECT_FALSE(tm.CycleDetection(subgraph, square)); //returns false becasue single node cannot form a cycle
}

TEST(Phase2, CycleDetection_HasCycle) { //check for cycle in dense area
  TrojanMap tm;
  std::vector<double> square = {-118.299, -118.264, 34.032, 34.011}; //create a square around Ralphs where there is a dense road network

  auto subgraph = tm.GetSubgraph(square);

  EXPECT_TRUE(tm.CycleDetection(subgraph, square)); //cycles should exist (very dense area)
}



//Topological Sort tests
TEST(Phase2, TopologicalSort_ValidDAG) {
  TrojanMap tm;
  std::vector<std::string> locs = {"Ralphs", "Chick-fil-A", "KFC"};
  std::vector<std::vector<std::string>> deps = {
    {"Ralphs","KFC"}, {"Ralphs","Chick-fil-A"}, {"Chick-fil-A","KFC"}
  };
  auto order = tm.DeliveringTrojan(locs, deps);
  EXPECT_EQ(order, std::vector<std::string>({"Ralphs","Chick-fil-A","KFC"}));
}

TEST(Phase2, TopologicalSort_Cycle) {
  TrojanMap tm;
  std::vector<std::string> locs = {"A","B","C"};
  std::vector<std::vector<std::string>> deps = {{"A","B"},{"B","C"},{"C","A"}};
  auto order = tm.DeliveringTrojan(locs, deps);
  EXPECT_TRUE(order.empty());
}

TEST(Phase2, TopologicalSort_MultipleValidOrders) {
  TrojanMap tm;
  std::vector<std::string> locs = {"A","B","C"};
  std::vector<std::vector<std::string>> deps = {{"A","C"},{"B","C"}};
  auto order = tm.DeliveringTrojan(locs, deps);
  EXPECT_EQ(order.back(), "C"); //last must be C, A and B can swap
}



//-------------START OF PHASE 3 TESTS-----------------

TEST(Phase3, TravelingTrojan_BruteForce_GeneralCase) {
  TrojanMap tm;

  std::vector<std::string> locs = {"4630579203", "4630579202", "4630604681"};

  auto result = tm.TravelingTrojan_Brute_force(locs);
  auto paths = result.second;

  EXPECT_FALSE(paths.empty()); //there should be at least 1 path

  auto shortest = paths.back();

  //there should be a shortest path and should start and end at the same location
  EXPECT_FALSE(shortest.empty());
  EXPECT_EQ(shortest.front(), tm.GetID("Porterhouse Fried Chicken"));
  EXPECT_EQ(shortest.back(),  tm.GetID("Porterhouse Fried Chicken"));
}

//brute Force should include every input ID exactly once in the shortest path
TEST(Phase3, TravelingTrojan_BruteForce_ContainsAllLocations) {
  TrojanMap tm;

  std::vector<std::string> locs = {"4630579203", "4630579202", "4630604681"};

  auto result = tm.TravelingTrojan_Brute_force(locs);
  auto shortest = result.second.back();

  //each location ID in locs must appear somewhere in the shortest path
  EXPECT_NE(std::find(shortest.begin(), shortest.end(), "4630579203"), shortest.end());
  EXPECT_NE(std::find(shortest.begin(), shortest.end(), "4630579202"), shortest.end());
  EXPECT_NE(std::find(shortest.begin(), shortest.end(), "4630604681"), shortest.end());
}

TEST(Phase3, TravelingTrojan_BruteForce_MinimalDistance) {
  TrojanMap tm;
  std::vector<std::string> locs = {"4630579203", "4630579202", "4630604681"};

  auto result = tm.TravelingTrojan_Brute_force(locs);
  auto tour = result.second.back();

  double best = tm.CalculatePathLength(tour);  //distance of the optimal path
  
  std::vector<std::string> random_path = {"4630579203", "4630604681", "4630579202", "4630579203"}; //random path; likely not the best path

  double random_length = tm.CalculatePathLength(random_path);

  //should be no worse than the random (possibly bad) path
  EXPECT_LE(best, random_length);
}


//backtracking should return a cycle starting and ending at the first ID
TEST(Phase3, TravelingTrojan_Backtracking_ValidCycle) {
  TrojanMap tm;
  std::vector<std::string> locs = {"4630579203", "4630579202", "4630604681"};

  auto res = tm.TravelingTrojan_Backtracking(locs);
  auto tour = res.second.back();

  EXPECT_EQ(tour.front(), "4630579203");
  EXPECT_EQ(tour.back(),  "4630579203");
}

//backtracking method should include every input ID exactly once in the shortest path
TEST(Phase3, TravelingTrojan_Backtracking_ContainsAllLocations) {
  TrojanMap tm;

  std::vector<std::string> locs = {"4630579203", "4630579202", "4630604681"};

  auto result = tm.TravelingTrojan_Backtracking(locs);
  auto shortest = result.second.back();

  //each location ID in locs must appear somewhere in the shortest path
  EXPECT_NE(std::find(shortest.begin(), shortest.end(), "4630579203"), shortest.end());
  EXPECT_NE(std::find(shortest.begin(), shortest.end(), "4630579202"), shortest.end());
  EXPECT_NE(std::find(shortest.begin(), shortest.end(), "4630604681"), shortest.end());
}

//backtracking should produce the same optimal distance as brute force
TEST(Phase3, TravelingTrojan_Backtracking_MatchesBruteForce) {
  TrojanMap tm;

  std::vector<std::string> locs = {"4630579203", "4630579202", "4630604681"};

  auto brute = tm.TravelingTrojan_Brute_force(locs);
  auto back  = tm.TravelingTrojan_Backtracking(locs);

  //compare distances of the final shortest paths
  double d1 = tm.CalculatePathLength(brute.second.back());
  double d2 = tm.CalculatePathLength(back.second.back());

  EXPECT_NEAR(d1, d2, 1e-6);
}


//2-opt should return a cycle starting and ending at the first ID
TEST(Phase3, TravelingTrojan_2opt_ValidCycle) {
  TrojanMap tm;

  std::vector<std::string> locs = {"4630579203", "4630579202", "4630604681"};

  auto res = tm.TravelingTrojan_2opt(locs);
  auto tour = res.second.back();

  EXPECT_EQ(tour.front(), "4630579203");
  EXPECT_EQ(tour.back(),  "4630579203");
}

// 2-opt should include all input IDs in the final shortest path
TEST(Phase3, TravelingTrojan_2opt_ContainsAll) {
  TrojanMap tm;

  std::vector<std::string> locs = {"4630579203", "4630579202", "4630604681"};

  auto res = tm.TravelingTrojan_2opt(locs);
  auto tour = res.second.back();

  EXPECT_NE(std::find(tour.begin(), tour.end(), "4630579203"), tour.end());
  EXPECT_NE(std::find(tour.begin(), tour.end(), "4630579202"), tour.end());
  EXPECT_NE(std::find(tour.begin(), tour.end(), "4630604681"), tour.end());
}

//2-opt should produce the shortest path with distance that is no worse than the backtracking solution
TEST(Phase3, TravelingTrojan_2opt_ImprovesOrMatches) {
  TrojanMap tm;

  std::vector<std::string> locs = {"4630579203", "4630579202", "4630604681"};

  auto back = tm.TravelingTrojan_Backtracking(locs);
  auto opt  = tm.TravelingTrojan_2opt(locs);

  double d1 = tm.CalculatePathLength(back.second.back());
  double d2 = tm.CalculatePathLength(opt.second.back());

  EXPECT_LE(d2, d1 + 1e-6);
}


// FindNearby should return nearby restaurants when searching around a restaurant ID
TEST(Phase3, FindNearby_Restaurants) {
  TrojanMap tm;

  std::string start = "CAVA";

  //category = "restaurant", radius = 1 mile, max_results = 5
  auto results = tm.FindNearby("restaurant", start, 1, 5);

  //should return at least one restaurant
  EXPECT_FALSE(results.empty());

  //all returned IDs should also be restaurants
  for (auto &id : results) {
    auto attr = tm.data[id].attributes;
    EXPECT_NE(std::find(attr.begin(), attr.end(), "restaurant"), attr.end());
  }
}

//if the category does not exist, FindNearby should return an empty vector
TEST(Phase3, FindNearby_InvalidCategory) {
  TrojanMap tm;

  std::string start = "Target";

  auto results = tm.FindNearby("not_a_real_category", start, 1.0, 5);

  EXPECT_TRUE(results.empty());
}


//smaller radius should return fewer or equal results than a larger radius
TEST(Phase3, FindNearby_RadiusFiltering) {
  TrojanMap tm;

  std::string start = "Porterhouse Fried Chicken";

  auto small = tm.FindNearby("restaurant", start, 0.05, 10); //small radius
  auto large = tm.FindNearby("restaurant", start, 1.0, 10); //larger radius

  //small-radius result should not exceed the large-radius result
  EXPECT_LE(small.size(), large.size());
}


//making sure TrojanPath returns a non-empty path when given valid IDs
TEST(Phase3, TrojanPath_NonEmpty) {
  TrojanMap tm;
  std::vector<std::string> locs = {"Porterhouse Fried Chicken", "Numero Uno Market", "New Orleans Fish Market"};

  auto path = tm.TrojanPath(locs); //compute the full street-level path

  EXPECT_FALSE(path.empty()); //path should contain at least one node
}

//TrojanPath should begin at the first ID and end at the last ID.
TEST(Phase3, TrojanPath_StartAndEndCorrect) {
  TrojanMap tm;

  std::vector<std::string> locs = {"Porterhouse Fried Chicken", "Numero Uno Market", "New Orleans Fish Market"};

  auto path = tm.TrojanPath(locs);
  EXPECT_EQ(path.front(), "4630579202");  //start of path must match the starting location
  EXPECT_EQ(path.back(), "4630604681"); //end of path must match the last location
}


//should include all location IDs somewhere in the returned path.
TEST(Phase3, TrojanPath_ContainsAllPOIs) {
  TrojanMap tm;

  //Porterhouse Fried Chicken: 4630579203
  //Numero Uno Market: 4630579202
  //New Orleans Fish Market: 4630604681

  std::vector<std::string> locs = {"Porterhouse Fried Chicken", "Numero Uno Market", "New Orleans Fish Market"};
  auto path = tm.TrojanPath(locs);

  //each location must appear at least once in the path
  EXPECT_NE(std::find(path.begin(), path.end(), "4630579203"), path.end());
  EXPECT_NE(std::find(path.begin(), path.end(), "4630579202"), path.end());
  EXPECT_NE(std::find(path.begin(), path.end(), "4630604681"), path.end());
}

//4 tests for "Queries". should return true when the tank capacity is large enough to travel between all ID's in the list
TEST(Phase3, Queries) {
  TrojanMap tm;
  std::vector<std::pair<double, std::vector<std::string>>> input {
    {0.5,   {"Porterhouse Fried Chicken", "Numero Uno Market"}}, //reachable
    {0.0001,{"Porterhouse Fried Chicken", "Numero Uno Market"}}, //too small tank
    {0.01,  {"Numero Uno Market", "New Orleans Fish Market"}}, //too small tank
    {999,   {"FAke", "Fake"}} // fake names
  };

  auto actual = tm.Queries(input);

  std::vector<bool> expected {
    true, //enough tank size
    false, //insufficient tank
    false, //insufficient tank
    false //invalid names
  };

  EXPECT_EQ(expected, actual);
}

