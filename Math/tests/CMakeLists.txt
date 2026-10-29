add_executable(MathTests
    CommonTests.cpp
    VectorTests.cpp
)
target_link_libraries(MathTests PRIVATE Engine::Math Catch2::Catch2WithMain)
engine_set_warnings(MathTests)

catch_discover_tests(MathTests)
