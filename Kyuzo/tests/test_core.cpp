#include <catch2/catch_test_macros.hpp>

#include "kyuzo.hpp"

TEST_CASE("Kyuzo core reports version", "[core]") {
  REQUIRE(kyuzo::version_code() >= 100);
}


