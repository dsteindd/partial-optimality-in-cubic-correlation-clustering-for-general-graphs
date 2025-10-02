#include "andres/partial/triangle-subgraph.hxx"
#include "stdexcept"

using namespace partial;

namespace {

    inline
    void
    test(bool condition) {
        if (!condition)
            throw std::logic_error("Error in triangleSubgraph tests.");
    }

    template<class T>
    void
    testTriangle() {
        using Graph = andres::graph::TriangleGraph<>;

        // not fulfilled
        {
            Graph graph(3);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);

            std::vector<T> edgeCosts(graph.numberOfEdges(), 0);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -1);

            size_t const triangleIndex = graph.findTriangle(0, 1, 2).second;
            size_t const edge01 = graph.findEdge(0, 1).second;
            size_t const edge02 = graph.findEdge(0, 2).second;
            size_t const edge12 = graph.findEdge(1, 2).second;

            edgeCosts[edge01] = 3;
            edgeCosts[edge02] = 6;
            edgeCosts[edge12] = -4;

            test(computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge02) == 8);
            test(computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge12) == -2);
            test(computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex, edge02, edge12) == 1);

            test(computeRHSTriangleSubGraph(graph, edgeCosts, triangleCosts, triangleIndex) == 0);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            triangleSubgraph(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 3);
            test(graph.numberOfEdges() == 3);
            test(graph.numberOfTriangles() == 1);
        }

        // fulfilled
        {
            Graph graph(3);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);

            std::vector<T> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), 1);

            size_t const triangleIndex = graph.findTriangle(0, 1, 2).second;
            size_t const edge01 = graph.findEdge(0, 1).second;
            size_t const edge02 = graph.findEdge(0, 2).second;
            size_t const edge12 = graph.findEdge(1, 2).second;

            test(computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge02) == -1);
            test(computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge12) == -1);
            test(computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex, edge02, edge12) == -1);

            test(computeRHSTriangleSubGraph(graph, edgeCosts, triangleCosts, triangleIndex) == 0);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            triangleSubgraph(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 2);
            test(graph.numberOfEdges() == 1);
            test(graph.numberOfTriangles() == 0);

            test(edgeCosts[0] == -1);
        }

        // fulfilled (single edge)
        {
            Graph graph(3);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);

            std::vector<T> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), 4);

            size_t const triangleIndex = graph.findTriangle(0, 1, 2).second;
            size_t const edge01 = graph.findEdge(0, 1).second;
            size_t const edge02 = graph.findEdge(0, 2).second;
            size_t const edge12 = graph.findEdge(1, 2).second;

            edgeCosts[edge01] = -1;
            edgeCosts[edge12] = -3;
            edgeCosts[edge02] = -2;

            triangleCosts[triangleIndex] = 4;

            test(computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge02) == 1);
            test(computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge12) == 0);
            test(computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex, edge02, edge12) == -1);

            test(computeRHSTriangleSubGraph(graph, edgeCosts, triangleCosts, triangleIndex) == 0);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            triangleSubgraph(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 2);
            test(graph.numberOfEdges() == 1);
            test(graph.numberOfTriangles() == 0);

            test(edgeCosts[0] == 1);
        }
    }

    template<class T>
    inline
    void
    testCompleteGraph(size_t n) { // NOLINT(*-function-cognitive-complexity)
        using Graph = andres::graph::TriangleGraph<>;

        {
            Graph graph(n);

            for (size_t i = 0; i < n; ++i) {
                for (size_t j = 0; j < i; ++j) {
                    graph.insertEdge(i, j);
                }
            }


            std::vector<T> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -1);

            size_t const edge01 = graph.findEdge(0, 1).second;
            size_t const edge02 = graph.findEdge(0, 2).second;
            size_t const edge12 = graph.findEdge(1, 2).second;
            size_t const triangleIndex = graph.findTriangle(0, 1, 2).second;

            T rhs = -static_cast<T>(3 * n * (n - 3)) / 2;

            T epsilon = rhs / 3 + 1;

            edgeCosts[edge01] = epsilon;
            edgeCosts[edge02] = epsilon;
            edgeCosts[edge12] = epsilon;
            triangleCosts[triangleIndex] = epsilon;

            test(computeRHSTriangleSubGraph(graph, edgeCosts, triangleCosts, triangleIndex) == rhs);
            test(computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge02) ==
                 3 * epsilon);
            test(computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge12) ==
                 3 * epsilon);
            test(computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex, edge02, edge12) ==
                 3 * epsilon);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            triangleSubgraph(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == n);
            test(graph.numberOfEdges() == n * (n - 1) / 2);
            test(graph.numberOfTriangles() == n * (n - 1) * (n - 2) / 6);

            // testing costs
            for (size_t i = 0; i < n; ++i) {
                for (size_t j = 0; j < i; ++j) {
                    size_t const edgeIndex = graph.findEdge(i, j).second;
                    if (edgeIndex != edge01 && edgeIndex != edge02 && edgeIndex != edge12) {
                        test(edgeCosts[edgeIndex] == -1);
                    }

                    for (size_t k = 0; k < j; ++k) {
                        size_t const triangleIndexTmp = graph.findTriangle(i, j, k).second;
                        if (triangleIndexTmp != triangleIndex) {
                            test(triangleCosts[triangleIndexTmp] == -1);
                        }
                    }
                }
            }
        }

        {
            Graph graph(n);

            for (size_t i = 0; i < n; ++i) {
                for (size_t j = 0; j < i; ++j) {
                    graph.insertEdge(i, j);
                }
            }


            std::vector<T> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -1);

            size_t const edge01 = graph.findEdge(0, 1).second;
            size_t const edge02 = graph.findEdge(0, 2).second;
            size_t const edge12 = graph.findEdge(1, 2).second;
            size_t const triangleIndex = graph.findTriangle(0, 1, 2).second;

            T rhs = -static_cast<T>(3 * n * (n - 3)) / 2;

            T epsilon = rhs / 3 - 1;

            edgeCosts[edge01] = epsilon;
            edgeCosts[edge02] = epsilon;
            edgeCosts[edge12] = epsilon;
            triangleCosts[triangleIndex] = epsilon;

            test(computeRHSTriangleSubGraph(graph, edgeCosts, triangleCosts, triangleIndex) == rhs);
            test(computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge02) ==
                 3 * epsilon);
            test(computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge12) ==
                 3 * epsilon);
            test(computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex, edge02, edge12) ==
                 3 * epsilon);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            triangleSubgraph(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == n - 1);
            test(graph.numberOfEdges() == (n - 1) * (n - 2) / 2);
            test(graph.numberOfTriangles() == (n - 1) * (n - 2) * (n - 3) / 6);

            // testing costs -- {0, 2} is merged
            for (size_t i = 0; i < graph.numberOfVertices(); ++i) {
                for (size_t j = 0; j < i; ++j) {
                    size_t const edgeIndex = graph.findEdge(i, j).second;
                    // 0-1 edge
                    if (j == 0 && i == 1){
                        T cost = edgeCosts[edgeIndex];
                        test(cost == 3 * epsilon);
                    }
                    // 0-k edge where k != 1
                    if (j == 0 && i != 1){
                        T cost = edgeCosts[edgeIndex];
                        test(cost == -3);
                    }
                    if (j != 0){
                        T cost = edgeCosts[edgeIndex];
                        test(cost == -1);
                    }

                    for (size_t k = 0; k < j; ++k) {
                        size_t const triangleIndexTmp = graph.findTriangle(i, j, k).second;
                        if (k != 0){
                            test(triangleCosts[triangleIndexTmp] == -1);
                        } else {
                            test(triangleCosts[triangleIndexTmp] == -2);
                        }
                    }
                }
            }
        }

        {
            Graph graph(n);

            for (size_t i = 0; i < n; ++i) {
                for (size_t j = 0; j < i; ++j) {
                    graph.insertEdge(i, j);
                }
            }

            std::vector<T> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -1);

            size_t const edge01 = graph.findEdge(0, 1).second;
            size_t const edge02 = graph.findEdge(0, 2).second;
            size_t const edge12 = graph.findEdge(1, 2).second;
            size_t const triangleIndex = graph.findTriangle(0, 1, 2).second;

            T rhs = -static_cast<T>(3 * n * (n - 3)) / 2;

            T epsilon = -rhs + 1;

            edgeCosts[edge01] = -epsilon;
            edgeCosts[edge12] = -4 * epsilon;
            edgeCosts[edge02] = -2 * epsilon;
            triangleCosts[triangleIndex] = 4 * epsilon;

            test(computeRHSTriangleSubGraph(graph, edgeCosts, triangleCosts, triangleIndex) == rhs);
            test(computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge02) == epsilon);
            test(computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge12) ==
                 -epsilon);
            test(computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex, edge02, edge12) ==
                 -2 * epsilon);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            triangleSubgraph(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == n - 1);
            test(graph.numberOfEdges() == (n - 1) * (n - 2) / 2);
            test(graph.numberOfTriangles() == (n - 1) * (n - 2) * (n - 3) / 6);

            // merged 1-2
            // mergeIndex is 1
            // index 2 is lastIndex
            size_t const mergeIndex = 1;

            size_t edgesChecked = 0;
            size_t trianglesChecked = 0;

            // edge costs and triangle costs for edges and triangles containing merge index
            for (size_t i = 0; i < graph.numberOfVertices(); ++i) {
                if (i == mergeIndex)
                    continue;

                auto edgeIndex = graph.findEdge(mergeIndex, i).second;
                if (i == 0) {
                    test(edgeCosts[edgeIndex] == epsilon);
                    edgesChecked += 1;
                } else {
                    test(edgeCosts[edgeIndex] == -3);
                    edgesChecked += 1;
                }

                for (size_t j = 0; j < i; ++j) {
                    if ((j == i) || (j == mergeIndex))
                        continue;
                    auto tIndex = graph.findTriangle(mergeIndex, i, j).second;

                    test(triangleCosts[tIndex] == -2);
                    trianglesChecked += 1;
                }
            }

            // edge costs and triangle costs for edges and triangles not containing merge index
            for (auto edge = 0; edge < graph.numberOfEdges(); ++edge) {
                size_t const u = graph.vertexOfEdge(edge, 0);
                size_t const v = graph.vertexOfEdge(edge, 1);

                if ((u == mergeIndex) || (v == mergeIndex))
                    continue;

                test(edgeCosts[edge] == -1);
                edgesChecked += 1;
            }

            for (auto triangle = 0; triangle < graph.numberOfTriangles(); ++triangle) {
                size_t const u = graph.vertexOfTriangle(triangle, 0);
                size_t const v = graph.vertexOfTriangle(triangle, 1);
                size_t const w = graph.vertexOfTriangle(triangle, 2);

                if ((u == mergeIndex) || (v == mergeIndex) || (w == mergeIndex))
                    continue;

                test(triangleCosts[triangle] == -1);
                trianglesChecked += 1;
            }

            test(edgesChecked == graph.numberOfEdges());
            test(trianglesChecked == graph.numberOfTriangles());
        }
    }

    template<class T>
    inline
    void
    testSparseGraph1() {
        using Graph = andres::graph::TriangleGraph<>;

        // not fulfilled
        {
            Graph graph(6);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);

            graph.insertEdge(1, 3);
            graph.insertEdge(2, 3);
            graph.insertEdge(1, 4);
            graph.insertEdge(2, 4);
            graph.insertEdge(0, 4);
            graph.insertEdge(0, 5);
            graph.insertEdge(1, 5);

            std::vector<T> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -1);

            size_t const triangleIndex = graph.findTriangle(0, 1, 2).second;
            size_t const edge01 = graph.findEdge(0, 1).second;
            size_t const edge02 = graph.findEdge(0, 2).second;
            size_t const edge12 = graph.findEdge(1, 2).second;

            edgeCosts[edge01] = 3;
            edgeCosts[edge02] = 6;
            edgeCosts[edge12] = -4;

            test(computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge02) == 8);
            test(computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex, edge01, edge12) == -2);
            test(computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex, edge02, edge12) == 1);

            test(computeRHSTriangleSubGraph(graph, edgeCosts, triangleCosts, triangleIndex) == -12);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            triangleSubgraph(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 6);
            test(graph.numberOfEdges() == 10);
            test(graph.numberOfTriangles() == 6);
        }

        // fulfilled
        {
            Graph graph(6);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);

            graph.insertEdge(1, 3);
            graph.insertEdge(2, 3);
            graph.insertEdge(1, 4);
            graph.insertEdge(2, 4);
            graph.insertEdge(0, 4);
            graph.insertEdge(0, 5);
            graph.insertEdge(1, 5);

            std::vector<T> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -1);

            size_t const edge01 = graph.findEdge(0, 1).second;
            size_t const edge02 = graph.findEdge(0, 2).second;
            size_t const edge12 = graph.findEdge(1, 2).second;

            edgeCosts[edge01] = +5;
            edgeCosts[edge02] = +5;
            edgeCosts[edge12] = -7;

            size_t const triangleIndex123 = graph.findTriangle(1, 2, 3).second;
            size_t const edge23 = graph.findEdge(2, 3).second;
            size_t const edge13 = graph.findEdge(1, 3).second;

            T lhs0 = computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex123, edge12, edge13);
            T lhs1 = computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex123, edge13, edge23);
            T lhs2 = computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex123, edge12, edge23);

            test(lhs0 == -9);
            test(lhs1 == -3);
            test(lhs2 == -9);

            T rhs = computeRHSTriangleSubGraph(graph, edgeCosts, triangleCosts, triangleIndex123);

            test(rhs == -8);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            // merged 1-2
            triangleSubgraph(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 5);
            test(graph.numberOfEdges() == 6);
            test(graph.numberOfTriangles() == 2);
            test(edgeCosts.size() == graph.numberOfEdges());
            test(triangleCosts.size() == graph.numberOfTriangles());

            // test costs
            test(edgeCosts[graph.findEdge(0, 1).second] == 9);
            test(edgeCosts[graph.findEdge(0, 2).second] == -1);
            test(edgeCosts[graph.findEdge(0, 4).second] == -1);
            test(edgeCosts[graph.findEdge(1, 2).second] == -1);
            test(edgeCosts[graph.findEdge(1, 3).second] == -3);
            test(edgeCosts[graph.findEdge(1, 4).second] == -3);
            test(triangleCosts[graph.findTriangle(0, 1, 4).second] == -2);
            test(triangleCosts[graph.findTriangle(0, 1, 2).second] == -1);
        }
    }
}

int main() { // NOLINT(*-exception-escape)
    testTriangle<double>();
    testTriangle<long>();
    testCompleteGraph<double>(10);
    testCompleteGraph<long>(10);
    testCompleteGraph<double>(15);
    testCompleteGraph<long>(15);
    testCompleteGraph<double>(20);
    testCompleteGraph<long>(20);

    testSparseGraph1<double>();
    testSparseGraph1<long>();

    return 0;
}