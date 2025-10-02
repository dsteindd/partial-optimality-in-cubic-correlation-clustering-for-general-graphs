#include <cassert>
#include "stdexcept"
#include "andres/partial/subset-join.hxx"

using namespace partial;

namespace {
    void test(bool condition) {
        if (!condition)
            throw std::logic_error("Error in 'subset-join' tests.");
    }

    template<class T>
    inline
    void
    testCompleteGraph(size_t n, size_t k) { // NOLINT(*-function-cognitive-complexity)
        assert(k < n);
        using Graph = andres::graph::TriangleGraph<>;

        {
            // k-clique {0, ..., k-1}
            Graph graph(n);
            for (size_t i = 0; i < n; ++i)
                for (size_t j = 0; j < i; ++j)
                    graph.insertEdge(i, j);

            std::vector<T> edgeCosts(graph.numberOfEdges(), +1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), +1);

            for (size_t i = 0; i < k; ++i)
                for (size_t j = 0; j < i; ++j) {
                    auto edge = graph.findEdge(i, j);
                    edgeCosts[edge.second] = -1;

                    for (size_t l = 0; l < j; ++l) {
                        auto triangle = graph.findTriangle(i, j, l);
                        triangleCosts[triangle.second] = -1;
                    }
                }

            std::set<size_t> set1;
            for (size_t i = 0; i < k; ++i) {
                set1.insert(i);
            }

            T lhs = -static_cast<T>(k * (k - 1)) / 2;

            test(computeRHSSubsetJoin(graph, edgeCosts, triangleCosts, set1) == 0);
            test(computeLHSSubsetJoin(graph, edgeCosts, triangleCosts, set1) == lhs);
            test(fulfillsSubsetJoinCondition(graph, edgeCosts, triangleCosts, set1));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            subsetJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == n - k + 1);
            test(graph.numberOfEdges() == (n - k + 1) * (n - k) / 2);
            test(graph.numberOfTriangles() == (n - k + 1) * (n - k) * (n - k - 1) / 6);

            // test costs -- 0 is merge node
            for (size_t i = 0; i < graph.numberOfVertices(); ++i) {
                for (size_t j = 0; j < i; ++j) {
                    size_t const edgeIndex = graph.findEdge(i, j).second;
                    if (j == 0){
                        test(edgeCosts[edgeIndex] == k + static_cast<T>(k*(k-1))/2);
                    } else {
                        test(edgeCosts[edgeIndex] == +1);
                    }

                    for (size_t l = 0; l < j; ++l) {
                        size_t const triangleIndex = graph.findTriangle(i, j, l).second;
                        if (l == 0){
                            test(triangleCosts[triangleIndex] == k);
                        } else {
                            test(triangleCosts[triangleIndex] == +1);
                        }
                    }
                }
            }
        }

        // have single positive edge inside k-clique
        {
            Graph graph(n);
            for (size_t i = 0; i < n; ++i)
                for (size_t j = 0; j < i; ++j)
                    graph.insertEdge(i, j);

            std::vector<T> edgeCosts(graph.numberOfEdges(), +1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), +1);

            for (size_t i = 0; i < k; ++i)
                for (size_t j = 0; j < i; ++j) {
                    auto edge = graph.findEdge(i, j);
                    edgeCosts[edge.second] = -1;

                    for (size_t l = 0; l < j; ++l) {
                        auto triangle = graph.findTriangle(i, j, l);
                        triangleCosts[triangle.second] = -1;
                    }
                }

            auto edge = graph.findEdge(0, 1);
            edgeCosts[edge.second] = +1;

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            subsetJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == n);
            test(graph.numberOfEdges() == n*(n-1)/2);
            test(graph.numberOfTriangles() == n*(n-1)*(n-2)/6);

            std::set<size_t > cliqueMinus0;
            std::set<size_t > cliqueMinus1;

            for (size_t i = 0; i < k; ++i){
                if (i != 0)
                    cliqueMinus0.insert(i);
                if (i != 1)
                    cliqueMinus1.insert(i);
            }

            T expectedLHS = -static_cast<T>((k - 1) * (k - 2)) / 2;
            T expectedRHS = expectedLHS - (k - 2);

            T lhsCliqueMinus0 = computeLHSSubsetJoin(graph, edgeCosts, triangleCosts, cliqueMinus0);
            T rhsCliqueMinus0 = computeRHSSubsetJoin(graph, edgeCosts, triangleCosts, cliqueMinus0);

            test(lhsCliqueMinus0 == expectedLHS);
            test(rhsCliqueMinus0 == expectedRHS);
            test(!fulfillsSubsetJoinCondition(graph, edgeCosts, triangleCosts, cliqueMinus0));

            T lhsCliqueMinus1 = computeLHSSubsetJoin(graph, edgeCosts, triangleCosts, cliqueMinus1);
            T rhsCliqueMinus1 = computeRHSSubsetJoin(graph, edgeCosts, triangleCosts, cliqueMinus1);

            test(lhsCliqueMinus1 == expectedLHS);
            test(rhsCliqueMinus1 == expectedRHS);
            test(!fulfillsSubsetJoinCondition(graph, edgeCosts, triangleCosts, cliqueMinus1));
        }

        // make a single outgoing edge more negative than the max-cut
        {
            Graph graph(n);
            for (size_t i = 0; i < n; ++i)
                for (size_t j = 0; j < i; ++j)
                    graph.insertEdge(i, j);

            std::vector<T> edgeCosts(graph.numberOfEdges(), +1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), +1);

            for (size_t i = 0; i < k; ++i)
                for (size_t j = 0; j < i; ++j) {
                    auto edge = graph.findEdge(i, j);
                    edgeCosts[edge.second] = -1;

                    for (size_t l = 0; l < j; ++l) {
                        auto triangle = graph.findTriangle(i, j, l);
                        triangleCosts[triangle.second] = -1;
                    }
                }

            std::set<size_t> set1;
            for (size_t i = 0; i < k; ++i) {
                set1.insert(i);
            }

            T lhs = -static_cast<T>(k * (k - 1)) / 2;

            auto edge = graph.findEdge(k - 1, k);
            edgeCosts[edge.second] = lhs - 1;

            test(computeRHSSubsetJoin(graph, edgeCosts, triangleCosts, set1) == edgeCosts[edge.second]);
            test(computeLHSSubsetJoin(graph, edgeCosts, triangleCosts, set1) == lhs);
            test(!fulfillsSubsetJoinCondition(graph, edgeCosts, triangleCosts, set1));

            std::set<size_t > const set2 {k, k-1};

            T lhs2 = computeLHSSubsetJoin(graph, edgeCosts, triangleCosts, set2);
            T expectedLHS2 = lhs - 1;

            T rhs2 = computeRHSSubsetJoin(graph, edgeCosts, triangleCosts, set2);
            T expectedRHS2 = -((k - 1) + static_cast<T>((k - 1)*(k - 2)) / 2);

            test(lhs2 == expectedLHS2);
            test(rhs2 == expectedRHS2);
            test(fulfillsSubsetJoinCondition(graph, edgeCosts, triangleCosts, set2));

            // joins {k-1, k}
            // after first join, there is a (k-2)-clique with only negative costs inside and positive costs on the boundary
            // join again -> in total joins all {0, ..., k-2}  and {k-1, k-2} together

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            subsetJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            size_t const numberExpectedVertices = n - k + 1;

            test(graph.numberOfVertices() == numberExpectedVertices);
            test(graph.numberOfEdges() == numberExpectedVertices*(numberExpectedVertices-1)/2);
            test(graph.numberOfTriangles() == numberExpectedVertices*(numberExpectedVertices-1)*(numberExpectedVertices-2)/6);

            for (size_t i = 0; i < graph.numberOfVertices(); ++i) {
                for (size_t j = 0; j < i; ++j) {
                    size_t const edgeIndex = graph.findEdge(i, j).second;
                    T const edgeCost = edgeCosts[edgeIndex];
                    if (j == 0 && i == k - 1){
                        test(edgeCost == (k - 1));
                    }
                    if (j == 0 && i != k - 1){
                        test(edgeCost == (k - 1) + static_cast<T>((k-1)*(k-2))/2);
                    }
                    if (j == k - 1){
                        test(edgeCost == +3);

                        for (size_t l = 0; l < j; ++l) {
                            size_t const triangleIndex = graph.findTriangle(i, j, l).second;
                            T const triangleCost = triangleCosts[triangleIndex];

                            // l == 0
                            if (l == 0){
                                test(triangleCost == 2*(k-1));
                            }
                            // l != 0
                            if (l != 0){
                                test(triangleCost == +2);
                            }
                        }
                    }
                    if (j > k - 1){
                        test(edgeCost == +1);

                        for (size_t l = 0; l < j; ++l) {
                            size_t const triangleIndex = graph.findTriangle(i, j, l).second;
                            T const triangleCost = triangleCosts[triangleIndex];

                            // l == 0; i, j != k - 1
                            if (l == 0){
                                test(triangleCost == (k-1));
                            }
                            // l == k - 1; i, j != k - 1
                            if (l == k -1){
                                test(triangleCost == +2);
                            }
                            if (l > k -1){
                                test(triangleCost == +1);
                            }
                        }
                    }
                }
            }

        }
    }

    template<class T>
    inline
    void
    testSparseGraph() {
        using Graph = andres::graph::TriangleGraph<>;

        {
            Graph graph(6);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);
            graph.insertEdge(1, 4);
            graph.insertEdge(2, 3);
            graph.insertEdge(2, 4);
            graph.insertEdge(3, 5);
            graph.insertEdge(4, 5);

            std::vector<T> edgeCosts(graph.numberOfEdges());
            std::vector<T> triangleCosts(graph.numberOfTriangles());

            edgeCosts[graph.findEdge(0, 1).second] = -1;
            edgeCosts[graph.findEdge(0, 2).second] = +5;
            edgeCosts[graph.findEdge(1, 2).second] = -5;
            edgeCosts[graph.findEdge(1, 4).second] = -5;
            edgeCosts[graph.findEdge(2, 3).second] = -8;
            edgeCosts[graph.findEdge(2, 4).second] = -10;
            edgeCosts[graph.findEdge(3, 5).second] = +5;
            edgeCosts[graph.findEdge(4, 5).second] = -5;

            triangleCosts[graph.findTriangle(0, 1, 2).second] = -1;
            triangleCosts[graph.findTriangle(1, 2, 4).second] = -1;

            std::set<size_t> const subset{1, 2, 3, 4};

            test(computeLHSSubsetJoin(graph, edgeCosts, triangleCosts, subset) == -8);
            test(computeRHSSubsetJoin(graph, edgeCosts, triangleCosts, subset) == -7);
            test(fulfillsSubsetJoinCondition(graph, edgeCosts, triangleCosts, subset));

            std::set<size_t> const subset124{1, 2, 4};

            test(computeLHSSubsetJoin(graph, edgeCosts, triangleCosts, subset124) == -11);
            test(computeRHSSubsetJoin(graph, edgeCosts, triangleCosts, subset124) == -15);
            test(!fulfillsSubsetJoinCondition(graph, edgeCosts, triangleCosts, subset124));

            std::set<size_t> const subset14{1, 4};

            test(computeLHSSubsetJoin(graph, edgeCosts, triangleCosts, subset14) == -5);
            test(computeRHSSubsetJoin(graph, edgeCosts, triangleCosts, subset14) == -23);
            test(!fulfillsSubsetJoinCondition(graph, edgeCosts, triangleCosts, subset14));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            subsetJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 2);
            test(graph.numberOfEdges() == 1);
            test(graph.numberOfTriangles() == 0);
            test(edgeCosts[0] == 3);
            test(triangleCosts.empty());
        }

        {
            Graph graph(6);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);
            graph.insertEdge(1, 4);
            graph.insertEdge(2, 3);
            graph.insertEdge(2, 4);
            graph.insertEdge(3, 5);
            graph.insertEdge(4, 5);

            std::vector<T> edgeCosts(graph.numberOfEdges());
            std::vector<T> triangleCosts(graph.numberOfTriangles());

            edgeCosts[graph.findEdge(0, 1).second] = -1;
            edgeCosts[graph.findEdge(0, 2).second] = +5;
            edgeCosts[graph.findEdge(1, 2).second] = -5;
            edgeCosts[graph.findEdge(1, 4).second] = -5;
            edgeCosts[graph.findEdge(2, 3).second] = -8;
            edgeCosts[graph.findEdge(2, 4).second] = -10;
            edgeCosts[graph.findEdge(3, 5).second] = +6;
            edgeCosts[graph.findEdge(4, 5).second] = -5;

            triangleCosts[graph.findTriangle(0, 1, 2).second] = -1;
            triangleCosts[graph.findTriangle(1, 2, 4).second] = -1;

            std::set<size_t> const subset{1, 2, 3, 4};

            test(computeLHSSubsetJoin(graph, edgeCosts, triangleCosts, subset) == -8);
            test(computeRHSSubsetJoin(graph, edgeCosts, triangleCosts, subset) == -7);
            test(fulfillsSubsetJoinCondition(graph, edgeCosts, triangleCosts, subset));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            subsetJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 3);
            test(graph.numberOfEdges() == 2);
            test(graph.numberOfTriangles() == 0);
            test(edgeCosts[graph.findEdge(0, 1).second] == 3);
            test(edgeCosts[graph.findEdge(1, 2).second] == 1);
            test(triangleCosts.empty());
        }

        {
            Graph graph(6);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);
            graph.insertEdge(1, 4);
            graph.insertEdge(2, 3);
            graph.insertEdge(2, 4);
            graph.insertEdge(3, 5);
            graph.insertEdge(4, 5);

            std::vector<T> edgeCosts(graph.numberOfEdges());
            std::vector<T> triangleCosts(graph.numberOfTriangles());

            edgeCosts[graph.findEdge(0, 1).second] = -1;
            edgeCosts[graph.findEdge(0, 2).second] = +5;
            edgeCosts[graph.findEdge(1, 2).second] = -5;
            edgeCosts[graph.findEdge(1, 4).second] = -5;
            edgeCosts[graph.findEdge(2, 3).second] = -8;
            edgeCosts[graph.findEdge(2, 4).second] = -10;
            edgeCosts[graph.findEdge(3, 5).second] = +5;
            edgeCosts[graph.findEdge(4, 5).second] = -10;

            triangleCosts[graph.findTriangle(0, 1, 2).second] = -1;
            triangleCosts[graph.findTriangle(1, 2, 4).second] = -1;

            std::set<size_t> const subset{1, 2, 3, 4};

            test(computeLHSSubsetJoin(graph, edgeCosts, triangleCosts, subset) == -8);
            test(computeRHSSubsetJoin(graph, edgeCosts, triangleCosts, subset) == -12);
            test(!fulfillsSubsetJoinCondition(graph, edgeCosts, triangleCosts, subset));

            std::set<size_t > cutEdges;
            std::set<size_t > cutTriangles;

            subsetJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 6);
            test(graph.numberOfEdges() == 8);
            test(graph.numberOfTriangles() == 2);
        }

        {
            Graph graph(6);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);
            graph.insertEdge(1, 4);
            graph.insertEdge(2, 3);
            graph.insertEdge(2, 4);
            graph.insertEdge(3, 5);
            graph.insertEdge(4, 5);

            std::vector<T> edgeCosts(graph.numberOfEdges());
            std::vector<T> triangleCosts(graph.numberOfTriangles());

            edgeCosts[graph.findEdge(0, 1).second] = -1;
            edgeCosts[graph.findEdge(0, 2).second] = +5;
            edgeCosts[graph.findEdge(1, 2).second] = -5;
            edgeCosts[graph.findEdge(1, 4).second] = -5;
            edgeCosts[graph.findEdge(2, 3).second] = -3;
            edgeCosts[graph.findEdge(2, 4).second] = -10;
            edgeCosts[graph.findEdge(3, 5).second] = +5;
            edgeCosts[graph.findEdge(4, 5).second] = -5;

            triangleCosts[graph.findTriangle(0, 1, 2).second] = -1;
            triangleCosts[graph.findTriangle(1, 2, 4).second] = -1;

            std::set<size_t> const subset{1, 2, 4};

            test(computeLHSSubsetJoin(graph, edgeCosts, triangleCosts, subset) == -11);
            test(computeRHSSubsetJoin(graph, edgeCosts, triangleCosts, subset) == -10);
            test(fulfillsSubsetJoinCondition(graph, edgeCosts, triangleCosts, subset));

            std::set<size_t> const subset1234{1, 2, 3, 4};

            test(computeLHSSubsetJoin(graph, edgeCosts, triangleCosts, subset1234) == -3);
            test(computeRHSSubsetJoin(graph, edgeCosts, triangleCosts, subset1234) == -7);
            test(!fulfillsSubsetJoinCondition(graph, edgeCosts, triangleCosts, subset1234));
        }

        {
            Graph graph(6);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);
            graph.insertEdge(1, 4);
            graph.insertEdge(2, 3);
            graph.insertEdge(2, 4);
            graph.insertEdge(3, 5);
            graph.insertEdge(4, 5);

            std::vector<T> edgeCosts(graph.numberOfEdges());
            std::vector<T> triangleCosts(graph.numberOfTriangles());

            edgeCosts[graph.findEdge(0, 1).second] = -1;
            edgeCosts[graph.findEdge(0, 2).second] = +5;
            edgeCosts[graph.findEdge(1, 2).second] = -1;
            edgeCosts[graph.findEdge(1, 4).second] = -5;
            edgeCosts[graph.findEdge(2, 3).second] = -3;
            edgeCosts[graph.findEdge(2, 4).second] = +1;
            edgeCosts[graph.findEdge(3, 5).second] = +5;
            edgeCosts[graph.findEdge(4, 5).second] = -1;

            triangleCosts[graph.findTriangle(0, 1, 2).second] = -1;
            triangleCosts[graph.findTriangle(1, 2, 4).second] = 0;

            std::set<size_t> const subset{1, 4};

            test(computeLHSSubsetJoin(graph, edgeCosts, triangleCosts, subset) == -5);
            test(computeRHSSubsetJoin(graph, edgeCosts, triangleCosts, subset) == -4);
            test(fulfillsSubsetJoinCondition(graph, edgeCosts, triangleCosts, subset));
        }
    }
}

int main(){ // NOLINT(*-exception-escape)
    testCompleteGraph<double>(20, 10);
    testCompleteGraph<long>(20, 10);
    testCompleteGraph<double>(25, 10);
    testCompleteGraph<long>(25, 10);

    testSparseGraph<double>();
    testSparseGraph<long>();

    return 0;
}