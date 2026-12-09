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

TEST_CASE("Kopijavimo konstruktorius") {
    std::vector<int> paz = {8, 9, 10};
    studentas<std::vector<int>> a("Jonas", "Jonaitis", paz, 9);
    studentas<std::vector<int>> b(a);
    REQUIRE(b.vardas() == "Jonas");
    REQUIRE(b.pavarde() == "Jonaitis");
    REQUIRE(b.pazymiai() == paz);
    REQUIRE(b.egz() == 9);
}

TEST_CASE("Kopijavimo priskyrimas") {
    std::vector<int> paz = {8, 9, 10};
    studentas<std::vector<int>> a("Jonas", "Jonaitis", paz, 9);
    studentas<std::vector<int>> b;
    b = a;
    REQUIRE(b.vardas() == "Jonas");
    REQUIRE(b.pavarde() == "Jonaitis");
    REQUIRE(b.pazymiai() == paz);
    REQUIRE(b.egz() == 9);
}

TEST_CASE("Destruktorius") {
    int pradzia = studentas<std::vector<int>>::objektu_kiekis();
    {
        studentas<std::vector<int>> s;
        REQUIRE(studentas<std::vector<int>>::objektu_kiekis() == pradzia + 1);
    }
    REQUIRE(studentas<std::vector<int>>::objektu_kiekis() == pradzia);
}
