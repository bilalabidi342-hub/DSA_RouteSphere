cmake_minimum_required(VERSION 3.16)
project(SchoolBus CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Shared routing sources (no STL containers in core routing)
set(ROUTING_SOURCES
    core/routing/RoutingEngine.cpp
    core/routing/Graph.cpp
)

# Console program
add_executable(console_app
    console/main_console.cpp
    ${ROUTING_SOURCES}
)

# Unit & integration test targets
enable_testing()

add_executable(test_routing
    tests/test_routing.cpp
    ${ROUTING_SOURCES}
)

add_executable(account_test
    tests/account_test.cpp
)

add_executable(fleet_test
    tests/fleet_test.cpp
    ${ROUTING_SOURCES}
)

add_executable(student_test
    tests/student_test.cpp
    ${ROUTING_SOURCES}
)

add_executable(search_bst_test
    tests/search_bst_test.cpp
    ${ROUTING_SOURCES}
)

add_executable(trip_test
    tests/trip_test.cpp
    ${ROUTING_SOURCES}
)

add_executable(benchmark_test
    tests/benchmark_test.cpp
    ${ROUTING_SOURCES}
)

add_executable(e2e_dryrun_test
    tests/e2e_dryrun_test.cpp
    ${ROUTING_SOURCES}
)

add_executable(qa_full_test
    tests/qa_full_test.cpp
    ${ROUTING_SOURCES}
)

set(ALL_TEST_TARGETS
    test_routing
    account_test
    fleet_test
    student_test
    search_bst_test
    trip_test
    benchmark_test
    e2e_dryrun_test
    qa_full_test
)

foreach(t ${ALL_TEST_TARGETS})
    add_test(NAME ${t} COMMAND ${t})
endforeach()

add_custom_target(run_all_tests
    COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
    DEPENDS ${ALL_TEST_TARGETS}
    COMMENT "Running all RouteSphere asserted tests"
)
