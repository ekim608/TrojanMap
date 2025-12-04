#include "gtest/gtest.h"
#include "src/lib/trojanmap.h"


//-----TEST FOR GETPOSITION FUNCTION-----
TEST(TrojanMapTest, GetPosition) {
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
TEST(TrojanMapTest, Autocomplete) {
  TrojanMap m;
  auto names = m.Autocomplete("The Row House");
  EXPECT_EQ(names.size(), 1);
  EXPECT_EQ(names[0], "The Row House");

}


//-----TEST FOR AUTOCOMPLETE FUNCTION (With case sensitive inputs and Empty input)-----
TEST(TrojanMapTest, Autocomplete_CaseSensitivityAndEmpty) {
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

  //test empty string. should return an empty vector
  auto empty_names = m.Autocomplete("");
  EXPECT_TRUE(empty_names.empty());
}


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
