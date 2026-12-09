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

TEST_CASE("Galutinis balas pagal vidurki") {
    std::vector<int> paz = {8, 9, 10};
    studentas<std::vector<int>> s("Jonas", "Jonaitis", paz, 10);
    REQUIRE(s.galutinis(false) == 9.6);
}

TEST_CASE("Galutinis balas pagal mediana, nelyginis pazymiu kiekis") {
    std::vector<int> paz = {2, 10, 6};
    studentas<std::vector<int>> s("Jonas", "Jonaitis", paz, 10);
    REQUIRE(s.galutinis(true) == 8.4);
}

TEST_CASE("Galutinis balas pagal mediana, lyginis pazymiu kiekis") {
    std::vector<int> paz = {4, 6, 8, 10};
    studentas<std::vector<int>> s("Jonas", "Jonaitis", paz, 10);
    REQUIRE(s.galutinis(true) == 8.8);
}

TEST_CASE("Ivesties operatorius >>") {
    std::istringstream iss("Jonaitis Jonas 8 9 10 9");
    studentas<std::vector<int>> s;
    iss >> s;
    std::vector<int> paz = {8, 9, 10};
    REQUIRE(s.vardas() == "Jonas");
    REQUIRE(s.pavarde() == "Jonaitis");
    REQUIRE(s.pazymiai() == paz);
    REQUIRE(s.egz() == 9);
}

TEST_CASE("Isvesties operatorius <<") {
    std::vector<int> paz = {8, 9, 10};
    studentas<std::vector<int>> s("Jonas", "Jonaitis", paz, 9);
    std::ostringstream oss;
    oss << s;
    REQUIRE(oss.str() == "Jonaitis Jonas 8 9 10 9");
}
