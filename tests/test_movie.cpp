#include "catch_amalgamated.hpp"
#include "Movie.h"
#include <sstream>

TEST_CASE("FeatureFilm stores data and matches correctly", "[Movie]") {
    FeatureFilm f("Интерстеллар", "Кристофер Нолан");

    REQUIRE(f.title() == "Интерстеллар");
    REQUIRE(f.type() == "Feature");
    REQUIRE(f.matches("title", "Интерстеллар"));
    REQUIRE(f.matches("type", "Feature"));
    REQUIRE(f.matches("director", "Кристофер Нолан"));
    REQUIRE_FALSE(f.matches("title", "Начало"));
    REQUIRE_FALSE(f.matches("director", "Другой"));
}

TEST_CASE("Cartoon matches by method", "[Movie]") {
    Cartoon c("Валли", CreationMethod::CGI);

    REQUIRE(c.type() == "Cartoon");
    REQUIRE(c.matches("method", "CGI"));
    REQUIRE(c.matches("method", "cgi"));
    REQUIRE_FALSE(c.matches("method", "Drawn"));
}

TEST_CASE("Series matches by episodes", "[Movie]") {
    Series s("Чернобыль", "Йохан Ренк", 5);

    REQUIRE(s.type() == "Series");
    REQUIRE(s.matches("episodes", "5"));
    REQUIRE_FALSE(s.matches("episodes", "10"));
    REQUIRE_FALSE(s.matches("episodes", "abc")); // некорректный ввод
}

TEST_CASE("print outputs expected format", "[Movie]") {
    FeatureFilm f("Начало", "Кристофер Нолан");
    std::ostringstream oss;
    f.print(oss);
    REQUIRE(oss.str().find("Игровой") != std::string::npos);
    REQUIRE(oss.str().find("Начало") != std::string::npos);
    REQUIRE(oss.str().find("Кристофер Нолан") != std::string::npos);
}