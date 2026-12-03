#include "catch_amalgamated.hpp"
#include "MovieContainer.h"
#include "Movie.h"
#include <memory>

TEST_CASE("Container add and size", "[MovieContainer]") {
    MovieContainer c;
    REQUIRE(c.empty());
    REQUIRE(c.size() == 0);

    c.add(std::make_unique<FeatureFilm>("A", "Dir"));
    REQUIRE_FALSE(c.empty());
    REQUIRE(c.size() == 1);

    c.add(std::make_unique<Cartoon>("B", CreationMethod::Drawn));
    REQUIRE(c.size() == 2);
}

TEST_CASE("Container remove by type", "[MovieContainer]") {
    MovieContainer c;
    c.add(std::make_unique<FeatureFilm>("F1", "D1"));
    c.add(std::make_unique<FeatureFilm>("F2", "D2"));
    c.add(std::make_unique<Cartoon>("C1", CreationMethod::CGI));

    size_t removed = c.remove("type", "Feature");
    REQUIRE(removed == 2);
    REQUIRE(c.size() == 1);
}

TEST_CASE("Container remove by title", "[MovieContainer]") {
    MovieContainer c;
    c.add(std::make_unique<Series>("S1", "D", 3));
    c.add(std::make_unique<Series>("S2", "D", 5));

    size_t removed = c.remove("title", "S1");
    REQUIRE(removed == 1);
    REQUIRE(c.size() == 1);
}

TEST_CASE("Container remove non-existing returns 0", "[MovieContainer]") {
    MovieContainer c;
    c.add(std::make_unique<FeatureFilm>("X", "Y"));
    size_t removed = c.remove("title", "НетТакого");
    REQUIRE(removed == 0);
    REQUIRE(c.size() == 1);
}