#include <catch2/catch_test_macros.hpp>

#include "Math/Vector.h"

TEST_CASE("Vectors store values", "[Math][Vector]") {
    Math::Vec2 vector2{1.0f, 2.0f};
    Math::Vec3 vector3{1.0f, 2.0f, 3.0f};
    Math::Vec4 vector4{1.0f, 2.0f, 3.0f, 4.0f};

    CHECK(vector2.x == 1.0f);
    CHECK(vector2.y == 2.0f);

    CHECK(vector3.x == 1.0f);
    CHECK(vector3.y == 2.0f);
    CHECK(vector3.z == 3.0f);

    CHECK(vector4.x == 1.0f);
    CHECK(vector4.y == 2.0f);
    CHECK(vector4.z == 3.0f);
    CHECK(vector4.w == 4.0f);
}

TEST_CASE("Vectors default to zero", "[Math][Vector]") {
    Math::Vec2 vector2;
    CHECK(vector2.x == 0.0f);
    CHECK(vector2.y == 0.0f);

    Math::Vec3 vector3;
    CHECK(vector3.x == 0.0f);
    CHECK(vector3.y == 0.0f);
    CHECK(vector3.z == 0.0f);

    Math::Vec4 vector4;
    CHECK(vector4.x == 0.0f);
    CHECK(vector4.y == 0.0f);
    CHECK(vector4.z == 0.0f);
    CHECK(vector4.w == 0.0f);
}
