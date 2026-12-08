#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include "../Studentas.h"

TEST_CASE("Numatytasis konstruktorius") {
    studentas<std::vector<int>> s;
    REQUIRE(s.vardas() == "");
    REQUIRE(s.pavarde() == "");
    REQUIRE(s.egz() == 0);
}

TEST_CASE("Konstruktorius issaugo varda") {
    std::vector<int> paz = {8, 9, 10};
    studentas<std::vector<int>> s("Jonas", "Jonaitis", paz, 9);
    REQUIRE(s.vardas() == "Jonas");
}

TEST_CASE("Konstruktorius issaugo pavarde") {
    std::vector<int> paz = {8, 9, 10};
    studentas<std::vector<int>> s("Jonas", "Jonaitis", paz, 9);
    REQUIRE(s.pavarde() == "Jonaitis");
}

TEST_CASE("Konstruktorius issaugo pazymius ir egzamina") {
    std::vector<int> paz = {8, 9, 10};
    studentas<std::vector<int>> s("Jonas", "Jonaitis", paz, 9);
    REQUIRE(s.pazymiai() == paz);
    REQUIRE(s.egz() == 9);
}
