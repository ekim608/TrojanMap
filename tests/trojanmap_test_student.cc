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
