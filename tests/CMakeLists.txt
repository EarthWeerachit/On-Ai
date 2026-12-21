if(NOT OR_CREATOR_BUILD_TESTS)
    return()
endif()

find_package(GTest 1.14 CONFIG REQUIRED)

add_executable(or_creator_tests test_core.cpp)
target_link_libraries(or_creator_tests
    PRIVATE
        ORCreator::Core
        GTest::gtest_main
)
target_compile_features(or_creator_tests PRIVATE cxx_std_20)

include(GoogleTest)
gtest_discover_tests(or_creator_tests
    DISCOVERY_MODE PRE_TEST
    PROPERTIES LABELS "unit;policy;or-creator"
)
