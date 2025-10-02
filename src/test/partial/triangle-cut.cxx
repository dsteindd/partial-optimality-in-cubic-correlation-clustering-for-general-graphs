#include "stdexcept"
#include "andres/partial/triangle-cut.hxx"

using namespace partial;

namespace {
    double const EPSILON = 1e-6;

    void
    test(bool condition) {
        if (!condition)
            throw std::logic_error("Error in triangle-cut tests.");
    }

    template<class T>
    bool
    isCloseOrEqual(T first, T second) {
        if constexpr (std::is_integral_v<T>) {
            return first == second;
        } else {
            return std::abs(first - second) < EPSILON;
        }
    }

    template<class T>
    void
    testCompleteGraph(size_t n) {
        assert(n >= 3);
        using Graph = andres::graph::TriangleGraph<>;

        // not fulfilled
        {
            Graph graph(n);
            for (size_t i = 0; i < n; ++i) {
                for (size_t j = 0; j < i; ++j) {
                    graph.insertEdge(i, j);
                }
            }

            T rhs = static_cast<T>(n * (n - 1)) / 2 - 3;

            T epsilon = (rhs - 1) / 3;

            std::vector<T> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -1);

            triangleCosts[graph.findTriangle(0, 1, 2).second] = epsilon;
            edgeCosts[graph.findEdge(0, 1).second] = epsilon;
            edgeCosts[graph.findEdge(1, 2).second] = epsilon;
            edgeCosts[graph.findEdge(0, 2).second] = epsilon;

            size_t const edge01 = graph.findEdge(0, 1).second;
            size_t const edge02 = graph.findEdge(0, 2).second;
            size_t const edge12 = graph.findEdge(1, 2).second;

            size_t const triangleIndex = graph.findTriangle(0, 1, 2).second;

            test(isCloseOrEqual(computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge02),
                                3 * epsilon));
            test(isCloseOrEqual(computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge12),
                                3 * epsilon));
            test(isCloseOrEqual(computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge02, edge12),
                                3 * epsilon));
            test(isCloseOrEqual(computeRHSTriangleCut(graph, edgeCosts, triangleCosts, 0, 1, 2), rhs));
            test(!triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 0));
            test(!triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 1));
            test(!triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 2));
            test(!triangleCut(graph, edgeCosts, triangleCosts, triangleIndex));


            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            triangleCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutTriangles.empty());
        }

        // fulfilled
        {
            Graph graph(n);
            for (size_t i = 0; i < n; ++i) {
                for (size_t j = 0; j < i; ++j) {
                    graph.insertEdge(i, j);
                }
            }

            T rhs = static_cast<T>(n * (n - 1)) / 2 - 3;

            T epsilon = rhs / 3 + 1;

            std::vector<T> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -1);

            triangleCosts[graph.findTriangle(0, 1, 2).second] = epsilon;
            edgeCosts[graph.findEdge(0, 1).second] = epsilon;
            edgeCosts[graph.findEdge(1, 2).second] = epsilon;
            edgeCosts[graph.findEdge(0, 2).second] = epsilon;

            size_t const edge01 = graph.findEdge(0, 1).second;
            size_t const edge02 = graph.findEdge(0, 2).second;
            size_t const edge12 = graph.findEdge(1, 2).second;

            size_t const triangleIndex = graph.findTriangle(0, 1, 2).second;

            test(isCloseOrEqual(computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge02),
                                3 * epsilon));
            test(isCloseOrEqual(computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge12),
                                3 * epsilon));
            test(isCloseOrEqual(computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge02, edge12),
                                3 * epsilon));
            test(isCloseOrEqual(computeRHSTriangleCut(graph, edgeCosts, triangleCosts, 0, 1, 2), rhs));
            test(triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 0));
            test(triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 1));
            test(triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 2));
            test(triangleCut(graph, edgeCosts, triangleCosts, triangleIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            triangleCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutTriangles.size() == 1);
            test(cutTriangles.find(triangleIndex) != cutTriangles.end());
        }

        if constexpr (std::is_floating_point_v<T>) {
            // fulfilled with equality
            {
                Graph graph(n);
                for (size_t i = 0; i < n; ++i) {
                    for (size_t j = 0; j < i; ++j) {
                        graph.insertEdge(i, j);
                    }
                }

                T rhs = static_cast<T>(n * (n - 1)) / 2 - 3;

                T epsilon = rhs / 3;

                std::vector<T> edgeCosts(graph.numberOfEdges(), -1);
                std::vector<T> triangleCosts(graph.numberOfTriangles(), -1);

                triangleCosts[graph.findTriangle(0, 1, 2).second] = epsilon;
                edgeCosts[graph.findEdge(0, 1).second] = epsilon;
                edgeCosts[graph.findEdge(1, 2).second] = epsilon;
                edgeCosts[graph.findEdge(0, 2).second] = epsilon;

                size_t const edge01 = graph.findEdge(0, 1).second;
                size_t const edge02 = graph.findEdge(0, 2).second;
                size_t const edge12 = graph.findEdge(1, 2).second;

                size_t const triangleIndex = graph.findTriangle(0, 1, 2).second;

                test(isCloseOrEqual(
                        computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge02),
                        3 * epsilon));
                test(isCloseOrEqual(
                        computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge12),
                        3 * epsilon));
                test(isCloseOrEqual(
                        computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge02, edge12),
                        3 * epsilon));
                test(isCloseOrEqual(computeRHSTriangleCut(graph, edgeCosts, triangleCosts, 0, 1, 2), rhs));
                test(triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 0));
                test(triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 1));
                test(triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 2));
                test(triangleCut(graph, edgeCosts, triangleCosts, triangleIndex));

                std::set<size_t> cutEdges;
                std::set<size_t> cutTriangles;

                triangleCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

                test(cutTriangles.size() == 1);
                test(cutTriangles.find(triangleIndex) != cutTriangles.end());
            }
        }
    }

    template<class T>
    void
    testTriangle() {
        using Graph = andres::graph::TriangleGraph<>;

        Graph graph(3);
        graph.insertEdge(0, 1);
        graph.insertEdge(1, 2);
        graph.insertEdge(0, 2);

        size_t const edge01 = graph.findEdge(0, 1).second;
        size_t const edge02 = graph.findEdge(0, 2).second;
        size_t const edge12 = graph.findEdge(1, 2).second;

        size_t const triangleIndex = graph.findTriangle(0, 1, 2).second;

        {

            std::vector<T> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -1);

            test(computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge02) == 0);
            test(computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge12) == 0);
            test(computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge02, edge12) == 0);
            test(computeRHSTriangleCut(graph, edgeCosts, triangleCosts, 0, 1, 2) == 3);
            test(computeRHSTriangleCut(graph, edgeCosts, triangleCosts, 1, 0, 2) == 3);
            test(computeRHSTriangleCut(graph, edgeCosts, triangleCosts, 2, 1, 0) == 3);

            test(!triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 0));
            test(!triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 1));
            test(!triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 2));
            test(!triangleCut(graph, edgeCosts, triangleCosts, triangleIndex));


            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            triangleCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutTriangles.empty());
        }

        {
            std::vector<T> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -1);
            edgeCosts[edge12] = +1;

            test(computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge02) == 0);
            test(computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge12) == 1);
            test(computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge02, edge12) == 1);
            test(computeRHSTriangleCut(graph, edgeCosts, triangleCosts, 0, 1, 2) == 3);
            test(computeRHSTriangleCut(graph, edgeCosts, triangleCosts, 1, 2, 0) == 2);
            test(computeRHSTriangleCut(graph, edgeCosts, triangleCosts, 2, 1, 0) == 2);


            test(!triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 0));
            test(!triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 1));
            test(!triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 2));
            test(!triangleCut(graph, edgeCosts, triangleCosts, triangleIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            triangleCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.empty());
        }

        {
            std::vector<T> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -1);
            edgeCosts[edge12] = +3;

            test(computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge02) == 0);
            test(computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge12) == 3);
            test(computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge02, edge12) == 3);
            test(computeRHSTriangleCut(graph, edgeCosts, triangleCosts, 0, 1, 2) == 3);
            test(computeRHSTriangleCut(graph, edgeCosts, triangleCosts, 1, 2, 0) == 2);
            test(computeRHSTriangleCut(graph, edgeCosts, triangleCosts, 2, 1, 0) == 2);

            test(!triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 0));
            test(triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 1));
            test(triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 2));
            test(triangleCut(graph, edgeCosts, triangleCosts, triangleIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            triangleCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutTriangles.size() == 1);
            test(cutTriangles.find(triangleIndex) != cutTriangles.end());
        }

        {
            std::vector<T> edgeCosts(graph.numberOfEdges(), +1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), +1);

            test(computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge02) == 3);
            test(computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge12) == 3);
            test(computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge02, edge12) == 3);
            test(computeRHSTriangleCut(graph, edgeCosts, triangleCosts, 0, 1, 2) == 0);
            test(computeRHSTriangleCut(graph, edgeCosts, triangleCosts, 1, 2, 0) == 0);
            test(computeRHSTriangleCut(graph, edgeCosts, triangleCosts, 2, 1, 0) == 0);

            test(triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 0));
            test(triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 1));
            test(triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 2));
            test(triangleCut(graph, edgeCosts, triangleCosts, triangleIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            triangleCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutTriangles.size() == 1);
            test(cutTriangles.find(triangleIndex) != cutTriangles.end());
        }

        {
            std::vector<T> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -1);

            edgeCosts[edge12] = +1;
            triangleCosts[triangleIndex] = +1;

            test(computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge02) == 1);
            test(computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge12) == 2);
            test(computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge02, edge12) == 2);
            test(computeRHSTriangleCut(graph, edgeCosts, triangleCosts, 0, 1, 2) == 2);
            test(computeRHSTriangleCut(graph, edgeCosts, triangleCosts, 1, 2, 0) == 1);
            test(computeRHSTriangleCut(graph, edgeCosts, triangleCosts, 2, 1, 0) == 1);

            test(!triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 0));
            test(triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 1));
            test(triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 2));
            test(triangleCut(graph, edgeCosts, triangleCosts, triangleIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            triangleCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutTriangles.size() == 1);
            test(cutTriangles.find(triangleIndex) != cutTriangles.end());
        }

        {
            std::vector<T> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -1);

            edgeCosts[edge12] = +1;
            edgeCosts[edge02] = +1;

            test(computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge02) == 1);
            test(computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge12) == 1);
            test(computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, edge02, edge12) == 2);
            test(computeRHSTriangleCut(graph, edgeCosts, triangleCosts, 0, 1, 2) == 2);
            test(computeRHSTriangleCut(graph, edgeCosts, triangleCosts, 1, 2, 0) == 2);
            test(computeRHSTriangleCut(graph, edgeCosts, triangleCosts, 2, 1, 0) == 1);

            test(!triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 0));
            test(!triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 1));
            test(triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, 2));
            test(triangleCut(graph, edgeCosts, triangleCosts, triangleIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            triangleCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutTriangles.size() == 1);
            test(cutTriangles.find(triangleIndex) != cutTriangles.end());
        }
    }


    template<class T>
    inline
    void
    testSparseGraph() {
        using Graph = andres::graph::TriangleGraph<>;

        {
            // fulfilled
            Graph graph(6);

            size_t const edgeIndex01 = graph.insertEdge(0, 1);
            size_t const edgeIndex02 = graph.insertEdge(0, 2);
            size_t const edgeIndex13 = graph.insertEdge(1, 3);
            size_t const edgeIndex24 = graph.insertEdge(2, 4);
            size_t const edgeIndex34 = graph.insertEdge(3, 4);
            size_t const edgeIndex35 = graph.insertEdge(3, 5);
            size_t const edgeIndex45 = graph.insertEdge(4, 5);

            // define edge weights
            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[edgeIndex01] = -20;
            edgeCosts[edgeIndex02] = -15;
            edgeCosts[edgeIndex13] = -10;
            edgeCosts[edgeIndex24] = -5;
            edgeCosts[edgeIndex34] = +1;
            edgeCosts[edgeIndex35] = +1;
            edgeCosts[edgeIndex45] = +1;

            // define triangle costs
            std::vector<T> triangleCosts(graph.numberOfTriangles(), +1);
            size_t const triangleIndex345 = graph.findTriangle(3, 4, 5).second;
            triangleCosts[triangleIndex345] = +1;

            T expectedLHS3 = 3;
            T expectedLHS4 = 3;
            T expectedLHS5 = 3;
            T expectedRHS5 = 0;
            T expectedRHS4 = 5;
            T expectedRHS3 = 5;

            T lhs5 = partial::computeLHSTriangleCut(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    triangleIndex345,
                    edgeIndex35,
                    edgeIndex45
            );
            T lhs3 = partial::computeLHSTriangleCut(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    triangleIndex345,
                    edgeIndex35,
                    edgeIndex34
            );
            T lhs4 = partial::computeLHSTriangleCut(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    triangleIndex345,
                    edgeIndex34,
                    edgeIndex45
            );
            T rhs5 = partial::computeRHSTriangleCut(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    5,
                    3,
                    4
            );
            T rhs4 = partial::computeRHSTriangleCut(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    4,
                    3,
                    5
            );
            T rhs3 = partial::computeRHSTriangleCut(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    3,
                    4,
                    5
            );

            test(rhs3 == expectedRHS3);
            test(rhs4 == expectedRHS4);
            test(rhs5 == expectedRHS5);
            test(lhs5 == expectedLHS5);
            test(lhs4 == expectedLHS4);
            test(lhs3 == expectedLHS3);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            partial::triangleCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.empty());
            test(cutTriangles.size() == 1);
            test(cutTriangles.find(triangleIndex345) != cutTriangles.end());
        }
        {
            // not fulfilled

            Graph graph(6);

            size_t const edgeIndex01 = graph.insertEdge(0, 1);
            size_t const edgeIndex02 = graph.insertEdge(0, 2);
            size_t const edgeIndex13 = graph.insertEdge(1, 3);
            size_t const edgeIndex24 = graph.insertEdge(2, 4);
            size_t const edgeIndex34 = graph.insertEdge(3, 4);
            size_t const edgeIndex35 = graph.insertEdge(3, 5);
            size_t const edgeIndex45 = graph.insertEdge(4, 5);

            // define edge weights
            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[edgeIndex01] = -20;
            edgeCosts[edgeIndex02] = -15;
            edgeCosts[edgeIndex13] = -10;
            edgeCosts[edgeIndex24] = -5;
            edgeCosts[edgeIndex34] = +1;
            edgeCosts[edgeIndex35] = -1;
            edgeCosts[edgeIndex45] = -1;

            // define triangle costs
            std::vector<T> triangleCosts(graph.numberOfTriangles(), +1);
            size_t const triangleIndex345 = graph.findTriangle(3, 4, 5).second;
            triangleCosts[triangleIndex345] = +1;

            T expectedLHS5 = +1;
            T expectedLHS4 = +2;
            T expectedLHS3 = +2;
            T expectedRHS5 = 2;
            T expectedRHS4 = 6;
            T expectedRHS3 = 6;

            T lhs5 = partial::computeLHSTriangleCut(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    triangleIndex345,
                    edgeIndex35,
                    edgeIndex45
            );
            T lhs3 = partial::computeLHSTriangleCut(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    triangleIndex345,
                    edgeIndex35,
                    edgeIndex34
            );
            T lhs4 = partial::computeLHSTriangleCut(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    triangleIndex345,
                    edgeIndex34,
                    edgeIndex45
            );
            T rhs5 = partial::computeRHSTriangleCut(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    5,
                    3,
                    4
            );
            T rhs4 = partial::computeRHSTriangleCut(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    4,
                    3,
                    5
            );
            T rhs3 = partial::computeRHSTriangleCut(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    3,
                    4,
                    5
            );

            test(rhs3 == expectedRHS3);
            test(rhs4 == expectedRHS4);
            test(rhs5 == expectedRHS5);
            test(lhs5 == expectedLHS5);
            test(lhs4 == expectedLHS4);
            test(lhs3 == expectedLHS3);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            partial::triangleCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.empty());
            test(cutTriangles.empty());
        }
        {
            // fulfilled again
            Graph graph(6);

            size_t const edgeIndex01 = graph.insertEdge(0, 1);
            size_t const edgeIndex02 = graph.insertEdge(0, 2);
            size_t const edgeIndex13 = graph.insertEdge(1, 3);
            size_t const edgeIndex24 = graph.insertEdge(2, 4);
            size_t const edgeIndex34 = graph.insertEdge(3, 4);
            size_t const edgeIndex35 = graph.insertEdge(3, 5);
            size_t const edgeIndex45 = graph.insertEdge(4, 5);

            // define edge weights
            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[edgeIndex01] = -20;
            edgeCosts[edgeIndex02] = -15;
            edgeCosts[edgeIndex13] = -10;
            edgeCosts[edgeIndex24] = -5;
            edgeCosts[edgeIndex34] = +5;
            edgeCosts[edgeIndex35] = -1;
            edgeCosts[edgeIndex45] = -1;

            // define triangle costs
            std::vector<T> triangleCosts(graph.numberOfTriangles(), +1);
            size_t const triangleIndex345 = graph.findTriangle(3, 4, 5).second;
            triangleCosts[triangleIndex345] = +1;

            T expectedLHS5 = +1;
            T expectedLHS4 = +6;
            T expectedLHS3 = +6;
            T expectedRHS5 = 2;
            T expectedRHS4 = 6;
            T expectedRHS3 = 6;

            T lhs5 = partial::computeLHSTriangleCut(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    triangleIndex345,
                    edgeIndex35,
                    edgeIndex45
            );
            T lhs3 = partial::computeLHSTriangleCut(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    triangleIndex345,
                    edgeIndex35,
                    edgeIndex34
            );
            T lhs4 = partial::computeLHSTriangleCut(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    triangleIndex345,
                    edgeIndex34,
                    edgeIndex45
            );
            T rhs5 = partial::computeRHSTriangleCut(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    5,
                    3,
                    4
            );
            T rhs4 = partial::computeRHSTriangleCut(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    4,
                    3,
                    5
            );
            T rhs3 = partial::computeRHSTriangleCut(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    3,
                    4,
                    5
            );

            test(rhs3 == expectedRHS3);
            test(rhs4 == expectedRHS4);
            test(rhs5 == expectedRHS5);
            test(lhs5 == expectedLHS5);
            test(lhs4 == expectedLHS4);
            test(lhs3 == expectedLHS3);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            partial::triangleCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.empty());
            test(cutTriangles.size() == 1);
            test(cutTriangles.find(triangleIndex345) != cutTriangles.end());
        }
        {
            // fulfilled again
            Graph graph(6);

            size_t const edgeIndex01 = graph.insertEdge(0, 1);
            size_t const edgeIndex02 = graph.insertEdge(0, 2);
            size_t const edgeIndex13 = graph.insertEdge(1, 3);
            size_t const edgeIndex24 = graph.insertEdge(2, 4);
            size_t const edgeIndex34 = graph.insertEdge(3, 4);
            size_t const edgeIndex35 = graph.insertEdge(3, 5);
            size_t const edgeIndex45 = graph.insertEdge(4, 5);

            // define edge weights
            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[edgeIndex01] = -20;
            edgeCosts[edgeIndex02] = -15;
            edgeCosts[edgeIndex13] = -10;
            edgeCosts[edgeIndex24] = -5;
            edgeCosts[edgeIndex34] = +1;
            edgeCosts[edgeIndex35] = -1;
            edgeCosts[edgeIndex45] = -1;

            // define triangle costs
            std::vector<T> triangleCosts(graph.numberOfTriangles(), +1);
            size_t const triangleIndex345 = graph.findTriangle(3, 4, 5).second;
            triangleCosts[triangleIndex345] = +3;

            T expectedLHS5 = +3;
            T expectedLHS4 = +4;
            T expectedLHS3 = +4;
            T expectedRHS5 = 2;
            T expectedRHS4 = 6;
            T expectedRHS3 = 6;

            T lhs5 = partial::computeLHSTriangleCut(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    triangleIndex345,
                    edgeIndex35,
                    edgeIndex45
            );
            T lhs3 = partial::computeLHSTriangleCut(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    triangleIndex345,
                    edgeIndex35,
                    edgeIndex34
            );
            T lhs4 = partial::computeLHSTriangleCut(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    triangleIndex345,
                    edgeIndex34,
                    edgeIndex45
            );
            T rhs5 = partial::computeRHSTriangleCut(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    5,
                    3,
                    4
            );
            T rhs4 = partial::computeRHSTriangleCut(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    4,
                    3,
                    5
            );
            T rhs3 = partial::computeRHSTriangleCut(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    3,
                    4,
                    5
            );

            test(rhs3 == expectedRHS3);
            test(rhs4 == expectedRHS4);
            test(rhs5 == expectedRHS5);
            test(lhs5 == expectedLHS5);
            test(lhs4 == expectedLHS4);
            test(lhs3 == expectedLHS3);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            partial::triangleCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.empty());
            test(cutTriangles.size() == 1);
            test(cutTriangles.find(triangleIndex345) != cutTriangles.end());
        }
    }
}

int main(){ // NOLINT(*-exception-escape)
    testCompleteGraph<double>(9);
    testCompleteGraph<double>(10);
    testCompleteGraph<double>(29);
    testCompleteGraph<double>(30);
    testCompleteGraph<long>(9);
    testCompleteGraph<long>(10);
    testCompleteGraph<long>(29);
    testCompleteGraph<long>(30);

    testTriangle<double>();
    testTriangle<long>();

    testSparseGraph<double>();
    testSparseGraph<long>();

    return 0;
}