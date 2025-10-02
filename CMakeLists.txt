cmake_minimum_required(VERSION 3.30.5)

set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++17")

project(partial-optimality-in-cubic-correlation-clustering-for-general-graphs)
enable_testing()
include_directories(include)

find_package(Eigen3 REQUIRED)
include_directories(${EIGEN3_INCLUDE_DIR})

# TESTS
set(TEST_TARGETS)

add_executable(test-construction src/test/test-construction.cxx)
target_include_directories(test-construction PUBLIC include)
list(APPEND TEST_TARGETS test-construction)
add_test(test-construction test-construction)

add_executable(qpbo-problem src/test/qpbo-problem.cxx)
target_include_directories(qpbo-problem PUBLIC include)
list(APPEND TEST_TARGETS qpbo-problem)
add_test(qpbo-problem qpbo-problem)

add_executable(instance-helpers src/test/instance-helper.cxx)
target_include_directories(instance-helpers PUBLIC include)
list(APPEND TEST_TARGETS instance-helpers)
add_test(instance-helpers instance-helpers)

add_executable(k-nearest-neighbors-test src/test/nearest-neighbor-graph.cxx)
target_include_directories(k-nearest-neighbors-test PUBLIC include)
list(APPEND TEST_TARGETS k-nearest-neighbors-test)
add_test(k-nearest-neighbors-test k-nearest-neighbors-test)

add_executable(triangle-graph-test src/test/triangle-graph.cxx)
target_include_directories(triangle-graph-test PUBLIC include)
list(APPEND TEST_TARGETS triangle-graph-test)
add_test(triangle-graph-test triangle-graph-test)

add_executable(triangle-test src/test/triangle.cxx)
target_include_directories(triangle-test PUBLIC include)
list(APPEND TEST_TARGETS triangle-test)
add_test(triangle-test triangle-test)

add_executable(edge-merging-test src/test/edge-merging.cxx)
target_include_directories(edge-merging-test PUBLIC include)
list(APPEND TEST_TARGETS edge-merging-test)
add_test(edge-merging-test edge-merging-test)

add_executable(subset-merging-test src/test/subset-merging.cxx)
target_include_directories(subset-merging-test PUBLIC include)
list(APPEND TEST_TARGETS subset-merging-test)
add_test(subset-merging-test subset-merging-test)

add_executable(maxflow-test src/test/max-flow.cxx)
target_include_directories(maxflow-test PUBLIC include)
list(APPEND TEST_TARGETS maxflow-test)
add_test(maxflow-test maxflow-test)

add_executable(minimal-separation-cost-tests src/test/minimal-separation-cost.cxx)
target_include_directories(minimal-separation-cost-tests PUBLIC include)
list(APPEND TEST_TARGETS minimal-separation-cost-tests)
add_test(minimal-separation-cost-tests minimal-separation-cost-tests)

add_executable(max-cut-tests src/test/max-cut.cxx)
target_include_directories(max-cut-tests PUBLIC include)
list(APPEND TEST_TARGETS max-cut-tests)
add_test(max-cut-tests max-cut-tests)

add_executable(find-independent-subproblems-tests src/test/partial/independent-subproblems.cxx)
target_include_directories(find-independent-subproblems-tests PUBLIC include)
list(APPEND TEST_TARGETS find-independent-subproblems-tests)
add_test(find-independent-subproblems-tests find-independent-subproblems-tests)

add_executable(edge-cut-tests src/test/partial/edge-cut.cxx)
target_include_directories(edge-cut-tests PUBLIC include)
list(APPEND TEST_TARGETS edge-cut-tests)
add_test(edge-cut-tests edge-cut-tests)

add_executable(edge-join-tests src/test/partial/edge-join.cxx)
target_include_directories(edge-join-tests PUBLIC include)
list(APPEND TEST_TARGETS edge-join-tests)
add_test(edge-join-tests edge-join-tests)

add_executable(edge-subgraph-tests src/test/partial/edge-subgraph.cxx)
target_include_directories(edge-subgraph-tests PUBLIC include)
list(APPEND TEST_TARGETS edge-subgraph-tests)
add_test(edge-subgraph-tests edge-subgraph-tests)

add_executable(triangle-cut-tests src/test/partial/triangle-cut.cxx)
target_include_directories(triangle-cut-tests PUBLIC include)
list(APPEND TEST_TARGETS triangle-cut-tests)
add_test(triangle-cut-tests triangle-cut-tests)

add_executable(triangle-subgraph-tests src/test/partial/triangle-subgraph.cxx)
target_include_directories(triangle-subgraph-tests PUBLIC include)
list(APPEND TEST_TARGETS triangle-subgraph-tests)
add_test(triangle-subgraph-tests triangle-subgraph-tests)

add_executable(subset-join-test src/test/partial/subset-join.cxx)
target_include_directories(subset-join-test PUBLIC include)
list(APPEND TEST_TARGETS subset-join-test)
add_test(subset-join-test subset-join-test)

add_executable(triangle-edge-join-test src/test/partial/triangle-edge-join.cxx)
target_include_directories(triangle-edge-join-test PUBLIC include)
list(APPEND TEST_TARGETS triangle-edge-join-test)
add_test(triangle-edge-join-test triangle-edge-join-test)


add_executable(triangle-join-test src/test/partial/triangle-join.cxx)
target_include_directories(triangle-join-test PUBLIC include)
list(APPEND TEST_TARGETS triangle-join-test)
add_test(triangle-join-test triangle-join-test)

add_executable(geometric-adaptor-test src/test/geometric-adaptor.cxx)
target_include_directories(geometric-adaptor-test PUBLIC include)
list(APPEND TEST_TARGETS geometric-adaptor-test)
add_test(geometric-adaptor-test geometric-adaptor-test)

add_custom_target(tests DEPENDS ${TEST_TARGETS})

# EXPERIMENTS
# Partition
add_executable(partition-alphas src/experiments/partition/partition-alphas.cxx)
target_include_directories(partition-alphas PUBLIC include)

add_executable(partition-ns src/experiments/partition/partition-ns.cxx)
target_include_directories(partition-ns PUBLIC include)

add_executable(partition src/driver/partition.cxx)
target_include_directories(partition PUBLIC include)

# Geometric Dataset
add_executable(geometric-sigmas src/experiments/geometric/geometric-sigmas.cxx)
target_include_directories(geometric-sigmas PUBLIC include)

add_executable(geometric-ns src/experiments/geometric/geometric-ns.cxx)
target_include_directories(geometric-ns PUBLIC include)

add_executable(geometric src/driver/geometric.cxx)
target_include_directories(geometric PUBLIC include)

add_custom_target(experiments)
add_dependencies(experiments partition-alphas partition-ns geometric-sigmas geometric-ns partition geometric)