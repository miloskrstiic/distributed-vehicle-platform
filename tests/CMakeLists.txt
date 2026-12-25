include(FetchContent)

FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.17.0
        GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(googletest)

add_executable(dvp_core_tests
        core_tests.cpp
        motor_tests.cpp
)

target_link_libraries(dvp_core_tests PRIVATE
        dvp_core
        GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(dvp_core_tests)
