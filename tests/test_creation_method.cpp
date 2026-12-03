#include "catch_amalgamated.hpp"
#include "CreationMethod.h"

TEST_CASE("stringToMethod accepts valid values", "[CreationMethod]") {
    REQUIRE(stringToMethod("Drawn") == CreationMethod::Drawn);
    REQUIRE(stringToMethod("drawn") == CreationMethod::Drawn);
    REQUIRE(stringToMethod("рисованный") == CreationMethod::Drawn);
    REQUIRE(stringToMethod("CGI") == CreationMethod::CGI);
    REQUIRE(stringToMethod("cgi") == CreationMethod::CGI);
    REQUIRE(stringToMethod("StopMotion") == CreationMethod::StopMotion);
}

TEST_CASE("stringToMethod throws on invalid input", "[CreationMethod]") {
    REQUIRE_THROWS_AS(stringToMethod("unknown"), std::runtime_error);
    REQUIRE_THROWS_AS(stringToMethod(""), std::runtime_error);
    REQUIRE_THROWS_AS(stringToMethod("123"), std::runtime_error);
}

TEST_CASE("methodToString returns readable names", "[CreationMethod]") {
    REQUIRE(methodToString(CreationMethod::Drawn) == "рисованный");
    REQUIRE(methodToString(CreationMethod::CGI) == "CGI");
    REQUIRE(methodToString(CreationMethod::StopMotion) == "покадровая анимация");
}