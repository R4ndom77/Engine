#include <catch2/catch_test_macros.hpp>

#include "Math/Common.h"

TEST_CASE("Math::test returns its input", "[Math][Common]") {
    REQUIRE(Math::test(true));
    REQUIRE_FALSE(Math::test(false));
}
