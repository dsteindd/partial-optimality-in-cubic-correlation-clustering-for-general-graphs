#include "andres/partial/triangle-join.hxx"

#include <numeric>

using namespace partial;

namespace {
    void
    test(bool condition) {
        if (!condition)
            throw std::logic_error("Error in triangle-join tests.");
    }

    template<class R>
    inline
    void
    testTriangle() { // NOLINT(*-function-cognitive-complexity)
        using Graph = andres::graph::TriangleGraph<>;

        {
            // fulfilled
            Graph graph(3);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);

            // define edge weights
            std::vector<R> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<R> triangleCosts(graph.numberOfTriangles(), -1);

            R positiveCostsSum = std::transform_reduce(
                    edgeCosts.begin(), edgeCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            )
                                 + std::transform_reduce(
                    triangleCosts.begin(), triangleCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            );

            test(positiveCostsSum == 0);

            size_t const triangleIndex = graph.findTriangle(0, 1, 2).second;

            R lhs0 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 0, positiveCostsSum);
            R lhs1 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 1, positiveCostsSum);
            R lhs2 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 2, positiveCostsSum);

            R rhs0 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 0, 1, 2);
            R rhs1 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 1, 0, 2);
            R rhs2 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 2, 0, 1);

            test(lhs0 == 6);
            test(lhs1 == 6);
            test(lhs2 == 6);

            test(rhs0 == 3);
            test(rhs1 == 3);
            test(rhs2 == 3);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            partial::triangleJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 1);
            test(graph.numberOfEdges() == 0);
            test(graph.numberOfTriangles() == 0);
            test(edgeCosts.empty());
            test(triangleCosts.empty());
        }

        {
            // also fulfilled
            Graph graph(3);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            size_t const edge12 = graph.insertEdge(1, 2);

            // define edge weights
            std::vector<R> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<R> triangleCosts(graph.numberOfTriangles(), -1);

            edgeCosts[edge12] = -7;

            R positiveCostsSum = std::transform_reduce(
                    edgeCosts.begin(), edgeCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            )
                                 + std::transform_reduce(
                    triangleCosts.begin(), triangleCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            );

            test(positiveCostsSum == 0);

            size_t const triangleIndex = graph.findTriangle(0, 1, 2).second;

            R lhs0 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 0, positiveCostsSum);
            R lhs1 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 1, positiveCostsSum);
            R lhs2 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 2, positiveCostsSum);

            R rhs0 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 0, 1, 2);
            R rhs1 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 1, 0, 2);
            R rhs2 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 2, 0, 1);

            test(lhs0 == 6);
            test(lhs1 == 12);
            test(lhs2 == 12);

            test(rhs0 == 3);
            test(rhs1 == 9);
            test(rhs2 == 9);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            partial::triangleJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 1);
            test(graph.numberOfEdges() == 0);
            test(graph.numberOfTriangles() == 0);
            test(edgeCosts.empty());
            test(triangleCosts.empty());
        }
        {
            // not fulfilled
            Graph graph(3);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);

            size_t const triangleIndex = graph.findTriangle(0, 1, 2).second;

            // define edge weights
            std::vector<R> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<R> triangleCosts(graph.numberOfTriangles(), -1);

            triangleCosts[triangleIndex] = +1;

            R positiveCostsSum = std::transform_reduce(
                    edgeCosts.begin(), edgeCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            )
                                 + std::transform_reduce(
                    triangleCosts.begin(), triangleCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            );

            test(positiveCostsSum == 1);

            R lhs0 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 0, positiveCostsSum);
            R lhs1 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 1, positiveCostsSum);
            R lhs2 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 2, positiveCostsSum);

            R rhs0 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 0, 1, 2);
            R rhs1 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 1, 0, 2);
            R rhs2 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 2, 0, 1);

            test(lhs0 == 3);
            test(lhs1 == 3);
            test(lhs2 == 3);

            test(rhs0 == 2);
            test(rhs1 == 2);
            test(rhs2 == 2);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            partial::triangleJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 1);
            test(graph.numberOfEdges() == 0);
            test(graph.numberOfTriangles() == 0);
            test(edgeCosts.empty());
            test(triangleCosts.empty());
        }
        {
            // not fulfilled
            Graph graph(3);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);

            size_t const triangleIndex = graph.findTriangle(0, 1, 2).second;

            // define edge weights
            std::vector<R> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<R> triangleCosts(graph.numberOfTriangles(), -1);

            triangleCosts[triangleIndex] = +3;

            R positiveCostsSum = std::transform_reduce(
                    edgeCosts.begin(), edgeCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            )
                                 + std::transform_reduce(
                    triangleCosts.begin(), triangleCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            );

            test(positiveCostsSum == 3);

            R lhs0 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 0, positiveCostsSum);
            R lhs1 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 1, positiveCostsSum);
            R lhs2 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 2, positiveCostsSum);

            R rhs0 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 0, 1, 2);
            R rhs1 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 1, 0, 2);
            R rhs2 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 2, 0, 1);

            test(lhs0 == 1);
            test(lhs1 == 1);
            test(lhs2 == 1);

            test(rhs0 == 2);
            test(rhs1 == 2);
            test(rhs2 == 2);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            partial::triangleJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 3);
            test(graph.numberOfEdges() == 3);
            test(graph.numberOfTriangles() == 1);
            test(edgeCosts[0] == -1);
            test(edgeCosts[1] == -1);
            test(edgeCosts[2] == -1);
            test(triangleCosts[0] == +3);

        }
        {
            // not fulfilled
            Graph graph(3);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            size_t const edge12 = graph.insertEdge(1, 2);

            size_t const triangleIndex = graph.findTriangle(0, 1, 2).second;

            // define edge weights
            std::vector<R> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<R> triangleCosts(graph.numberOfTriangles(), -1);

            edgeCosts[edge12] = +3;

            R positiveCostsSum = std::transform_reduce(
                    edgeCosts.begin(), edgeCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            )
                                 + std::transform_reduce(
                    triangleCosts.begin(), triangleCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            );

            test(positiveCostsSum == 3);

            R lhs0 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 0, positiveCostsSum);
            R lhs1 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 1, positiveCostsSum);
            R lhs2 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 2, positiveCostsSum);

            R rhs0 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 0, 1, 2);
            R rhs1 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 1, 0, 2);
            R rhs2 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 2, 0, 1);

            test(lhs0 == 2);
            test(lhs1 == 1);
            test(lhs2 == 1);

            test(rhs0 == 3);
            test(rhs1 == 2);
            test(rhs2 == 2);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            partial::triangleJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 3);
            test(graph.numberOfEdges() == 3);
            test(graph.numberOfTriangles() == 1);
            test(edgeCosts[0] == -1);
            test(edgeCosts[1] == -1);
            test(edgeCosts[2] == +3);
            test(triangleCosts[0] == -1);
        }
        {
            // fulfilled
            Graph graph(3);
            graph.insertEdge(0, 1);
            size_t const edge02 = graph.insertEdge(0, 2);
            size_t const edge12 = graph.insertEdge(1, 2);

            size_t const triangleIndex = graph.findTriangle(0, 1, 2).second;

            // define edge weights
            std::vector<R> edgeCosts(graph.numberOfEdges(), -2);
            std::vector<R> triangleCosts(graph.numberOfTriangles(), -2);

            edgeCosts[edge02] = +1;
            edgeCosts[edge12] = +1;

            R positiveCostsSum = std::transform_reduce(
                    edgeCosts.begin(), edgeCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            )
                                 + std::transform_reduce(
                    triangleCosts.begin(), triangleCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            );

            test(positiveCostsSum == 2);

            R lhs0 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 0, positiveCostsSum);
            R lhs1 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 1, positiveCostsSum);
            R lhs2 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 2, positiveCostsSum);

            R rhs0 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 0, 1, 2);
            R rhs1 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 1, 0, 2);
            R rhs2 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 2, 0, 1);

            test(lhs0 == 4);
            test(lhs1 == 4);
            test(lhs2 == 2);

            test(rhs0 == 4);
            test(rhs1 == 4);
            test(rhs2 == 2);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            partial::triangleJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 1);
            test(graph.numberOfEdges() == 0);
            test(graph.numberOfTriangles() == 0);
            test(edgeCosts.empty());
            test(triangleCosts.empty());
        }
        {
            // not fulfilled
            Graph graph(3);
            size_t const edge01 = graph.insertEdge(0, 1);
            size_t const edge02 = graph.insertEdge(0, 2);
            size_t const edge12 = graph.insertEdge(1, 2);

            size_t const triangleIndex = graph.findTriangle(0, 1, 2).second;

            // define edge weights
            std::vector<R> edgeCosts(graph.numberOfEdges(), -2);
            std::vector<R> triangleCosts(graph.numberOfTriangles(), -2);

            edgeCosts[edge02] = +2;
            edgeCosts[edge12] = +2;

            R positiveCostsSum = std::transform_reduce(
                    edgeCosts.begin(), edgeCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            )
                                 + std::transform_reduce(
                    triangleCosts.begin(), triangleCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            );

            test(positiveCostsSum == 4);

            R lhs0 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 0, positiveCostsSum);
            R lhs1 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 1, positiveCostsSum);
            R lhs2 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 2, positiveCostsSum);

            R rhs0 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 0, 1, 2);
            R rhs1 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 1, 0, 2);
            R rhs2 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 2, 0, 1);

            test(lhs0 == 2);
            test(lhs1 == 2);
            test(lhs2 == 0);

            test(rhs0 == 4);
            test(rhs1 == 4);
            test(rhs2 == 2);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            partial::triangleJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 3);
            test(graph.numberOfEdges() == 3);
            test(graph.numberOfTriangles() == 1);
            test(edgeCosts[edge01] == -2);
            test(edgeCosts[edge12] == +2);
            test(edgeCosts[edge02] == +2);
            test(triangleCosts[0] == -2);
        }
        {
            // not fulfilled
            Graph graph(3);
            size_t const edge01 = graph.insertEdge(0, 1);
            size_t const edge02 = graph.insertEdge(0, 2);
            size_t const edge12 = graph.insertEdge(1, 2);

            size_t const triangleIndex = graph.findTriangle(0, 1, 2).second;

            // define edge weights
            std::vector<R> edgeCosts(graph.numberOfEdges(), +1);
            std::vector<R> triangleCosts(graph.numberOfTriangles(), +1);

            edgeCosts[edge12] = -4;

            R positiveCostsSum = std::transform_reduce(
                    edgeCosts.begin(), edgeCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            )
                                 + std::transform_reduce(
                    triangleCosts.begin(), triangleCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            );

            test(positiveCostsSum == 3);

            R lhs0 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 0, positiveCostsSum);
            R lhs1 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 1, positiveCostsSum);
            R lhs2 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 2, positiveCostsSum);

            R rhs0 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 0, 1, 2);
            R rhs1 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 1, 0, 2);
            R rhs2 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 2, 0, 1);

            test(lhs0 == -3);
            test(lhs1 == 1);
            test(lhs2 == 1);

            test(rhs0 == 0);
            test(rhs1 == 4);
            test(rhs2 == 4);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            partial::triangleJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 3);
            test(graph.numberOfEdges() == 3);
            test(graph.numberOfTriangles() == 1);
            test(edgeCosts[edge01] == +1);
            test(edgeCosts[edge12] == -4);
            test(edgeCosts[edge02] == +1);
            test(triangleCosts[0] == +1);
        }
        {
            // not fulfilled
            Graph graph(3);
            size_t const edge01 = graph.insertEdge(0, 1);
            size_t const edge02 = graph.insertEdge(0, 2);
            size_t const edge12 = graph.insertEdge(1, 2);

            size_t const triangleIndex = graph.findTriangle(0, 1, 2).second;

            // define edge weights
            std::vector<R> edgeCosts(graph.numberOfEdges(), +1);
            std::vector<R> triangleCosts(graph.numberOfTriangles(), +1);

            R delta = 2;

            triangleCosts[triangleIndex] = -delta;

            R positiveCostsSum = std::transform_reduce(
                    edgeCosts.begin(), edgeCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            )
                                 + std::transform_reduce(
                    triangleCosts.begin(), triangleCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            );

            test(positiveCostsSum == 3);

            R lhs0 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 0, positiveCostsSum);
            R lhs1 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 1, positiveCostsSum);
            R lhs2 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 2, positiveCostsSum);

            R rhs0 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 0, 1, 2);
            R rhs1 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 1, 0, 2);
            R rhs2 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 2, 0, 1);

            test(lhs0 == 2 * delta - 3);
            test(lhs1 == 2 * delta - 3);
            test(lhs2 == 2 * delta - 3);

            test(rhs0 == delta);
            test(rhs1 == delta);
            test(rhs2 == delta);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            partial::triangleJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 3);
            test(graph.numberOfEdges() == 3);
            test(graph.numberOfTriangles() == 1);
            test(edgeCosts[edge01] == +1);
            test(edgeCosts[edge12] == +1);
            test(edgeCosts[edge02] == +1);
            test(triangleCosts[0] == -delta);
        }
        {
            // not fulfilled
            Graph graph(3);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);

            size_t const triangleIndex = graph.findTriangle(0, 1, 2).second;

            // define edge weights
            std::vector<R> edgeCosts(graph.numberOfEdges(), +1);
            std::vector<R> triangleCosts(graph.numberOfTriangles(), +1);

            R delta = 4;

            triangleCosts[triangleIndex] = -delta;

            R positiveCostsSum = std::transform_reduce(
                    edgeCosts.begin(), edgeCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            )
                                 + std::transform_reduce(
                    triangleCosts.begin(), triangleCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            );

            test(positiveCostsSum == 3);

            R lhs0 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 0, positiveCostsSum);
            R lhs1 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 1, positiveCostsSum);
            R lhs2 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 2, positiveCostsSum);

            R rhs0 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 0, 1, 2);
            R rhs1 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 1, 0, 2);
            R rhs2 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 2, 0, 1);

            test(lhs0 == 2 * delta - 3);
            test(lhs1 == 2 * delta - 3);
            test(lhs2 == 2 * delta - 3);

            test(rhs0 == delta);
            test(rhs1 == delta);
            test(rhs2 == delta);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            partial::triangleJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 1);
            test(graph.numberOfEdges() == 0);
            test(graph.numberOfTriangles() == 0);
            test(edgeCosts.empty());
            test(edgeCosts.empty());
        }
    }

    template<class R>
    inline
    void
    testCompleteGraph(size_t numberOfElements) { // NOLINT(*-function-cognitive-complexity)
        using Graph = andres::graph::TriangleGraph<>;

        {
            // fulfilled
            Graph graph(numberOfElements);
            for (size_t i = 0; i < numberOfElements; i++) {
                for (size_t j = 0; j < i; ++j) {
                    graph.insertEdge(i, j);
                }
            }

            // define edge weights
            std::vector<R> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<R> triangleCosts(graph.numberOfTriangles(), -1);

            R positiveCostsSum = std::transform_reduce(
                    edgeCosts.begin(), edgeCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            )
                                 + std::transform_reduce(
                    triangleCosts.begin(), triangleCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            );

            test(positiveCostsSum == 0);

            size_t const triangleIndex = graph.findTriangle(0, 1, 2).second;

            R lhs0 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 0, positiveCostsSum);
            R lhs1 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 1, positiveCostsSum);
            R lhs2 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 2, positiveCostsSum);

            R rhs0 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 0, 1, 2);
            R rhs1 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 1, 0, 2);
            R rhs2 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 2, 0, 1);

            test(lhs0 == 6);
            test(lhs1 == 6);
            test(lhs2 == 6);

            R expectedRHS = static_cast<R>(numberOfElements * (numberOfElements - 1)) / 2;

            test(rhs0 == expectedRHS);
            test(rhs1 == expectedRHS);
            test(rhs2 == expectedRHS);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            partial::triangleJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == numberOfElements);
            test(graph.numberOfEdges() == numberOfElements * (numberOfElements - 1) / 2);
            test(graph.numberOfTriangles() == numberOfElements * (numberOfElements - 1) * (numberOfElements - 2) / 6);
            test(std::all_of(edgeCosts.begin(), edgeCosts.end(), [](R x) { return x == -1; }));
            test(std::all_of(triangleCosts.begin(), triangleCosts.end(), [](R x) { return x == -1; }));
        }
        {
            // not fulfilled
            Graph graph(numberOfElements);
            for (size_t i = 0; i < numberOfElements; i++) {
                for (size_t j = 0; j < i; ++j) {
                    graph.insertEdge(i, j);
                }
            }

            // define edge weights
            std::vector<R> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<R> triangleCosts(graph.numberOfTriangles(), -1);

            R positiveCostsSum = std::transform_reduce(
                    edgeCosts.begin(), edgeCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            )
                                 + std::transform_reduce(
                    triangleCosts.begin(), triangleCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            );

            test(positiveCostsSum == 0);

            R delta = static_cast<R>(numberOfElements * (numberOfElements - 1)) / 2 - 6;

            size_t const triangleIndex = graph.findTriangle(0, 1, 2).second;
            triangleCosts[triangleIndex] = -delta;

            R lhs0 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 0, positiveCostsSum);
            R lhs1 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 1, positiveCostsSum);
            R lhs2 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 2, positiveCostsSum);

            R rhs0 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 0, 1, 2);
            R rhs1 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 1, 0, 2);
            R rhs2 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 2, 0, 1);

            test(lhs0 == 4 + 2 * delta);
            test(lhs1 == 4 + 2 * delta);
            test(lhs2 == 4 + 2 * delta);

            R expectedRHS = static_cast<R>(numberOfElements * (numberOfElements - 1)) / 2 + delta - 1;

            test(rhs0 == expectedRHS);
            test(rhs1 == expectedRHS);
            test(rhs2 == expectedRHS);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            partial::triangleJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == numberOfElements);
            test(graph.numberOfEdges() == numberOfElements * (numberOfElements - 1) / 2);
            test(graph.numberOfTriangles() == numberOfElements * (numberOfElements - 1) * (numberOfElements - 2) / 6);
            for (size_t i = 0; i < numberOfElements; ++i) {
                for (size_t j = 0; j < i; ++j) {
                    test(edgeCosts[graph.findEdge(i, j).second] == -1);

                    for (size_t k = 0; k < j; ++k) {
                        if (i == 2 && j == 1 && k == 0) {
                            test(triangleCosts[graph.findTriangle(i, j, k).second] == -delta);
                        } else {
                            test(triangleCosts[graph.findTriangle(i, j, k).second] == -1);
                        }
                    }
                }
            }
        }
        {
            // fulfilled
            Graph graph(numberOfElements);
            for (size_t i = 0; i < numberOfElements; i++) {
                for (size_t j = 0; j < i; ++j) {
                    graph.insertEdge(i, j);
                }
            }

            // define edge weights
            std::vector<R> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<R> triangleCosts(graph.numberOfTriangles(), -1);

            R positiveCostsSum = std::transform_reduce(
                    edgeCosts.begin(), edgeCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            )
                                 + std::transform_reduce(
                    triangleCosts.begin(), triangleCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            );

            test(positiveCostsSum == 0);

            R delta = static_cast<R>(numberOfElements * (numberOfElements - 1)) / 2 - 5;

            size_t const v0 = numberOfElements / 3;
            size_t const v1 = 2 * numberOfElements / 3;
            size_t const v2 = numberOfElements - 1;

            size_t const triangleIndex = graph.findTriangle(v0, v1, v2).second;
            triangleCosts[triangleIndex] = -delta;

            R lhs0 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 0, positiveCostsSum);
            R lhs1 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 1, positiveCostsSum);
            R lhs2 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 2, positiveCostsSum);

            R rhs0 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, v0, v1, v2);
            R rhs1 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, v1, v0, v2);
            R rhs2 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, v2, v0, v1);

            test(lhs0 == 4 + 2 * delta);
            test(lhs1 == 4 + 2 * delta);
            test(lhs2 == 4 + 2 * delta);

            R expectedRHS = static_cast<R>(numberOfElements * (numberOfElements - 1)) / 2 + delta - 1;

            test(rhs0 == expectedRHS);
            test(rhs1 == expectedRHS);
            test(rhs2 == expectedRHS);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            partial::triangleJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            // there is only exactly one merge for n >= 7
            if (numberOfElements >= 7) {
                test(graph.numberOfVertices() == numberOfElements - 2);
                test(graph.numberOfEdges() == (numberOfElements - 2) * (numberOfElements - 3) / 2);
                test(graph.numberOfTriangles() ==
                     (numberOfElements - 2) * (numberOfElements - 3) * (numberOfElements - 4) / 6);

                size_t const mergeNode = std::min({v0, v1, v2});

                for (size_t i = 0; i < numberOfElements - 2; ++i) {
                    for (size_t j = 0; j < i; ++j) {
                        if (j == mergeNode || i == mergeNode) {
                            test(edgeCosts[graph.findEdge(i, j).second] == -6);
                        } else {
                            test(edgeCosts[graph.findEdge(i, j).second] == -1);
                        }

                        for (size_t k = 0; k < j; ++k) {
                            if (i == mergeNode || j == mergeNode || k == mergeNode) {
                                test(graph.findTriangle(i, j, k).first);
                                test(triangleCosts[graph.findTriangle(i, j, k).second] == -3);

                                size_t const tIndex = graph.findTriangle(i, j, k).second;

                                // i as root
                                lhs0 = partial::computeLHS(graph, edgeCosts, triangleCosts, tIndex, 2,
                                                           positiveCostsSum);
                                // j as root
                                lhs1 = partial::computeLHS(graph, edgeCosts, triangleCosts, tIndex, 1,
                                                           positiveCostsSum);
                                // k as root
                                lhs2 = partial::computeLHS(graph, edgeCosts, triangleCosts, tIndex, 0,
                                                           positiveCostsSum);
                                if (i == mergeNode) {
                                    test(lhs0 == 25);
                                } else {
                                    test(lhs0 == 20);
                                }
                                if (j == mergeNode) {
                                    test(lhs1 == 25);
                                } else {
                                    test(lhs1 == 20);
                                }
                                if (k == mergeNode) {
                                    test(lhs2 == 25);
                                } else {
                                    test(lhs2 == 20);
                                }

                                rhs0 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, i, j, k);
                                rhs1 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, j, i, k);
                                rhs2 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, k, i, j);
                                R expectedRHS0 = -12 + 9 * (numberOfElements - 2) +
                                                 static_cast<R>((numberOfElements - 5) * (numberOfElements - 6));
                                R expectedRHS12 = 4 * (numberOfElements - 2) - 2 +
                                                  static_cast<R>((numberOfElements - 4) * (numberOfElements - 5)) / 2;
                                if (i == mergeNode) {
                                    test(rhs0 == expectedRHS0);
                                } else {
                                    test(rhs0 == expectedRHS12);
                                }

                                if (j == mergeNode) {
                                    test(rhs1 == expectedRHS0);
                                } else {
                                    test(rhs1 == expectedRHS12);
                                }

                                if (k == mergeNode) {
                                    test(rhs2 == expectedRHS0);
                                } else {
                                    test(rhs2 == expectedRHS12);
                                }
                            } else {
                                test(triangleCosts[graph.findTriangle(i, j, k).second] == -1);

                                size_t const tIndex = graph.findTriangle(i, j, k).second;
                                R lhs = partial::computeLHS(graph, edgeCosts, triangleCosts, tIndex, 0,
                                                            positiveCostsSum);
                                test(lhs == 6);
                                R rhs = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, i, j, k);
                                expectedRHS = 4 * (numberOfElements - 2) - 2 +
                                              static_cast<R>((numberOfElements - 4) * (numberOfElements - 5)) / 2;
                                test(rhs == expectedRHS);
                            }
                        }
                    }
                }
            }

        }
    }

    template<class R>
    inline
    void testSparseGraph1() {
        using Graph = andres::graph::TriangleGraph<>;

        {
            // fulfilled
            Graph graph(6);

            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            size_t const edge13 = graph.insertEdge(1, 3);
            size_t const edge24 = graph.insertEdge(2, 4);
            graph.insertEdge(3, 4);
            graph.insertEdge(3, 5);
            graph.insertEdge(4, 5);

            // define edge weights
            std::vector<R> edgeCosts(graph.numberOfEdges(), -1);
            edgeCosts[edge13] = +1;
            edgeCosts[edge24] = +1;

            // define triangle costs
            std::vector<R> triangleCosts(graph.numberOfTriangles(), -1);

            R positiveCostsSum = std::transform_reduce(
                    edgeCosts.begin(), edgeCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            )
                                 + std::transform_reduce(
                    triangleCosts.begin(), triangleCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            );

            auto [found, triangleIndex] = graph.findTriangle(3, 4, 5);
            test(found);

            R lhs34 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 2, positiveCostsSum);
            R lhs45 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 0, positiveCostsSum);
            R lhs35 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 1, positiveCostsSum);

            test(lhs34 == 4);
            test(lhs45 == 4);
            test(lhs35 == 4);

            R rhs3 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 3, 4, 5);
            R rhs4 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 4, 3, 5);
            R rhs5 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 5, 4, 3);

            R expectedRHS = 3;
            test(rhs3 == expectedRHS);
            test(rhs4 == expectedRHS);
            test(rhs5 == expectedRHS);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            partial::triangleJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 4);
            test(graph.numberOfEdges() == 4);
            test(graph.numberOfTriangles() == 0);

            // 3 is merge node
            test(edgeCosts[graph.findEdge(0, 1).second] == -1);
            test(edgeCosts[graph.findEdge(0, 2).second] == -1);
            test(edgeCosts[graph.findEdge(1, 3).second] == +1);
            test(edgeCosts[graph.findEdge(2, 3).second] == +1);
            test(triangleCosts.empty());
        }
        {
            // not fulfilled
            Graph graph(6);

            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            size_t const edge13 = graph.insertEdge(1, 3);
            size_t const edge24 = graph.insertEdge(2, 4);
            graph.insertEdge(3, 4);
            graph.insertEdge(3, 5);
            graph.insertEdge(4, 5);

            // define edge weights
            std::vector<R> edgeCosts(graph.numberOfEdges(), -1);
            edgeCosts[edge13] = +2;
            edgeCosts[edge24] = +2;

            // define triangle costs
            std::vector<R> triangleCosts(graph.numberOfTriangles(), -1);

            R positiveCostsSum = std::transform_reduce(
                    edgeCosts.begin(), edgeCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            )
                                 + std::transform_reduce(
                    triangleCosts.begin(), triangleCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            );

            auto [found, triangleIndex] = graph.findTriangle(3, 4, 5);
            test(found);

            R lhs34 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 2, positiveCostsSum);
            R lhs45 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 0, positiveCostsSum);
            R lhs35 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangleIndex, 1, positiveCostsSum);

            test(lhs34 == 2);
            test(lhs45 == 2);
            test(lhs35 == 2);

            R rhs3 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 3, 4, 5);
            R rhs4 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 4, 3, 5);
            R rhs5 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 5, 4, 3);

            R expectedRHS = 3;
            test(rhs3 == expectedRHS);
            test(rhs4 == expectedRHS);
            test(rhs5 == expectedRHS);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            partial::triangleJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 6);
            test(graph.numberOfEdges() == 7);
            test(graph.numberOfTriangles() == 1);
        }
    }

    template<class R>
    inline
    void testSparseGraph2() {
        using Graph = andres::graph::TriangleGraph<>;

        {
            // fulfilled
            Graph graph(6);

            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);
            size_t const edge13 = graph.insertEdge(1, 3);
            size_t const edge24 = graph.insertEdge(2, 4);
            graph.insertEdge(3, 4);
            graph.insertEdge(3, 5);
            graph.insertEdge(4, 5);
            size_t triangle012 = graph.findTriangle(0, 1, 2).second;
            size_t const triangle345 = graph.findTriangle(3, 4, 5).second;

            // define edge weights
            std::vector<R> edgeCosts(graph.numberOfEdges(), -1);
            edgeCosts[edge13] = +1;
            edgeCosts[edge24] = +1;


            // define triangle costs
            std::vector<R> triangleCosts(graph.numberOfTriangles(), -1);
            triangleCosts[triangle012] = +3;
            triangleCosts[triangle345] = -6;

            R positiveCostsSum = std::transform_reduce(
                    edgeCosts.begin(), edgeCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            )
                                 + std::transform_reduce(
                    triangleCosts.begin(), triangleCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            );

            R lhs34 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangle345, 2, positiveCostsSum);
            R lhs45 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangle345, 0, positiveCostsSum);
            R lhs35 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangle345, 1, positiveCostsSum);

            test(lhs34 == 11);
            test(lhs45 == 11);
            test(lhs35 == 11);

            R rhs3 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 3, 4, 5);
            R rhs4 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 4, 3, 5);
            R rhs5 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 5, 4, 3);

            R expectedRHS = 8;
            test(rhs3 == expectedRHS);
            test(rhs4 == expectedRHS);
            test(rhs5 == expectedRHS);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            partial::triangleJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 4);
            test(graph.numberOfEdges() == 5);
            test(graph.numberOfTriangles() == 2);

            triangle012 = graph.findTriangle(0, 1, 2).second;
            size_t const triangle123 = graph.findTriangle(1, 2, 3).second;

            // 3 is merge node
            test(edgeCosts[graph.findEdge(0, 1).second] == -1);
            test(edgeCosts[graph.findEdge(0, 2).second] == -1);
            test(edgeCosts[graph.findEdge(1, 3).second] == +1);
            test(edgeCosts[graph.findEdge(2, 3).second] == +1);
            test(edgeCosts[graph.findEdge(1, 2).second] == -1);
            test(triangleCosts[triangle012] == +3);
            test(triangleCosts[triangle123] == 0);
        }
    }

    template<class R>
    inline
    void testSparseGraph3() {
        using Graph = andres::graph::TriangleGraph<>;

        {
            // fulfilled
            Graph graph(6);

            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);
            size_t const edge13 = graph.insertEdge(1, 3);
            size_t const edge24 = graph.insertEdge(2, 4);
            graph.insertEdge(3, 4);
            graph.insertEdge(3, 5);
            graph.insertEdge(4, 5);
            size_t triangle012 = graph.findTriangle(0, 1, 2).second;
            size_t const triangle345 = graph.findTriangle(3, 4, 5).second;

            // define edge weights
            std::vector<R> edgeCosts(graph.numberOfEdges(), -1);
            edgeCosts[edge13] = +1;
            edgeCosts[edge24] = +1;


            // define triangle costs
            std::vector<R> triangleCosts(graph.numberOfTriangles(), -1);
            triangleCosts[triangle012] = +3;
            triangleCosts[triangle345] = -6;

            R positiveCostsSum = std::transform_reduce(
                    edgeCosts.begin(), edgeCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            )
                                 + std::transform_reduce(
                    triangleCosts.begin(), triangleCosts.end(), R(0), std::plus<>(),
                    [](R x) { return x > 0 ? x : 0; }
            );

            R lhs34 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangle345, 2, positiveCostsSum);
            R lhs45 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangle345, 0, positiveCostsSum);
            R lhs35 = partial::computeLHS(graph, edgeCosts, triangleCosts, triangle345, 1, positiveCostsSum);

            test(lhs34 == 11);
            test(lhs45 == 11);
            test(lhs35 == 11);

            R rhs3 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 3, 4, 5);
            R rhs4 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 4, 3, 5);
            R rhs5 = partial::computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, 5, 4, 3);

            R expectedRHS = 8;
            test(rhs3 == expectedRHS);
            test(rhs4 == expectedRHS);
            test(rhs5 == expectedRHS);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            partial::triangleJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 4);
            test(graph.numberOfEdges() == 5);
            test(graph.numberOfTriangles() == 2);

            triangle012 = graph.findTriangle(0, 1, 2).second;
            size_t const triangle123 = graph.findTriangle(1, 2, 3).second;

            // 3 is merge node
            test(edgeCosts[graph.findEdge(0, 1).second] == -1);
            test(edgeCosts[graph.findEdge(0, 2).second] == -1);
            test(edgeCosts[graph.findEdge(1, 3).second] == +1);
            test(edgeCosts[graph.findEdge(2, 3).second] == +1);
            test(edgeCosts[graph.findEdge(1, 2).second] == -1);
            test(triangleCosts[triangle012] == +3);
            test(triangleCosts[triangle123] == 0);
        }
    }

}

int main() { // NOLINT(*-exception-escape)
    testTriangle<double>();
    testTriangle<long>();
     testCompleteGraph<long>(7);
     testCompleteGraph<double>(7);
     testCompleteGraph<long>(10);
     testCompleteGraph<double>(10);
     testCompleteGraph<long>(15);
     testCompleteGraph<double>(15);
     testCompleteGraph<long>(20);
     testCompleteGraph<double>(20);

    testSparseGraph1<double>();
    testSparseGraph1<long>();

    testSparseGraph2<double>();
    testSparseGraph2<long>();

    testSparseGraph3<double>();
    testSparseGraph3<long>();

    return 0;
}
