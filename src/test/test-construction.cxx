#include "stdexcept"
#include "andres/graph/triangle-graph.hxx"

namespace {
    void test(bool const condition) {
        if (!condition) {
            throw std::logic_error("Test did not pass.");
        }
    }


    void testSimpleConstruction() {
        using Graph = andres::graph::TriangleGraph<>;

        Graph graph(10);

        size_t const edgeIndex1 = graph.insertEdge(0, 1);
        size_t const edgeIndex2 = graph.insertEdge(1, 2);
        size_t const edgeIndex3 = graph.insertEdge(0, 2);

        auto edge1 = graph.findEdge(0, 1);
        auto edge2 = graph.findEdge(1, 2);
        auto edge3 = graph.findEdge(0, 2);

        test(edge1.first);
        test(edge2.first);
        test(edge3.first);
        test(edgeIndex1 == edge1.second);
        test(edgeIndex2 == edge2.second);
        test(edgeIndex3 == edge3.second);


        test(graph.numberOfTriangles() == 1);
        auto numberEdge1Triangles = graph.numberOfEdgeTriangles(edgeIndex1);
        auto numberEdge2Triangles = graph.numberOfEdgeTriangles(edgeIndex2);
        auto numberEdge3Triangles = graph.numberOfEdgeTriangles(edgeIndex2);

        test(numberEdge1Triangles == 1);
        test(numberEdge2Triangles == 1);
        test(numberEdge3Triangles == 1);

        auto edge1TriangleAdj = graph.triangleAdjacencyOfEdge(edgeIndex1, 0);
        auto edge2TriangleAdj = graph.triangleAdjacencyOfEdge(edgeIndex2, 0);
        auto edge3TriangleAdj = graph.triangleAdjacencyOfEdge(edgeIndex3, 0);

        test(edge1TriangleAdj.vertex() == 2);
        test(edge2TriangleAdj.vertex() == 0);
        test(edge3TriangleAdj.vertex() == 1);
    }

    void testCompleteGraphConstruction(const std::size_t n = 5) {
        using Graph = andres::graph::TriangleGraph<>;

        Graph graph(n);

        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < i; ++j) {
                if (i == j)
                    continue;

                graph.insertEdge(i, j);
            }
        }

        // test edge existence
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < i; ++j) {
                auto edge = graph.findEdge(i, j);

                test(edge.first);
            }
        }

        // test number of triangles for each edge is (n-2)
        for (size_t edgeIndex = 0; edgeIndex < graph.numberOfEdges(); ++edgeIndex) {
            test(graph.numberOfEdgeTriangles(edgeIndex) == n - 2);
        }

        // test for each edge the adjacent triangles contain the remaining vertex indices
        for (size_t edgeIndex = 0; edgeIndex < graph.numberOfEdges(); ++edgeIndex) {
            auto vertex0 = graph.vertexOfEdge(edgeIndex, 0);
            auto vertex1 = graph.vertexOfEdge(edgeIndex, 1);

            std::vector<bool> remainingVertices(n);
            remainingVertices[vertex0] = true;
            remainingVertices[vertex1] = true;

            for (size_t j = 0; j < graph.numberOfEdgeTriangles(edgeIndex); ++j) {
                auto triangleAdjacency = graph.triangleAdjacencyOfEdge(edgeIndex, j);
                test(triangleAdjacency.vertex() != vertex0);
                test(triangleAdjacency.vertex() != vertex1);
                remainingVertices[triangleAdjacency.vertex()] = true;
            }
            test(std::all_of(remainingVertices.begin(), remainingVertices.end(), [](bool v) { return v; }));
        }
    }


    void testCompleteGraphConstructionWithSingleAdditionalEdge(const std::size_t n = 5) {
        using Graph = andres::graph::TriangleGraph<>;

        Graph graph(n + 1);

        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < i; ++j) {
                if (i == j)
                    continue;

                graph.insertEdge(i, j);
            }
        }

        graph.insertEdge(n - 1, n);


        // test edge existence
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < i; ++j) {
                auto edge = graph.findEdge(i, j);

                test(edge.first);
            }
        }
        auto edge = graph.findEdge(n - 1, n);
        test(edge.first);

        // test that the number of triangles for each edge is (n-2); except for the last edge
        for (size_t edgeIndex = 0; edgeIndex < graph.numberOfEdges(); ++edgeIndex) {
            if (edge.second == edgeIndex)
                continue;
            test(graph.numberOfEdgeTriangles(edgeIndex) == n - 2);
        }
        test(graph.numberOfEdgeTriangles(edge.second) == 0);

        // test that for each edge the adjacent triangles contain the remaining vertex indices; except for the last edge
        for (size_t edgeIndex = 0; edgeIndex < graph.numberOfEdges(); ++edgeIndex) {
            if (edgeIndex == edge.second)
                continue;

            auto vertex0 = graph.vertexOfEdge(edgeIndex, 0);
            auto vertex1 = graph.vertexOfEdge(edgeIndex, 1);

            std::vector<bool> remainingVertices(n);
            remainingVertices[vertex0] = true;
            remainingVertices[vertex1] = true;

            for (size_t j = 0; j < graph.numberOfEdgeTriangles(edgeIndex); ++j) {
                auto triangleAdjacency = graph.triangleAdjacencyOfEdge(edgeIndex, j);
                test(triangleAdjacency.vertex() != vertex0);
                test(triangleAdjacency.vertex() != vertex1);
                remainingVertices[triangleAdjacency.vertex()] = true;
            }
            test(std::all_of(remainingVertices.begin(), remainingVertices.end(), [](bool v) { return v; }));
        }
    }

    void testCycle(std::size_t n = 5) {
        using Graph = andres::graph::TriangleGraph<>;

        Graph graph(n + 1);

        for (size_t i = 0; i < n; ++i) {
            graph.insertEdge(i % n, (i + 1) % n);
        }


        // test edge existence
        for (size_t i = 0; i < n; ++i) {
            auto edge = graph.findEdge(i % n, (i + 1) % n);
            test(edge.first);
        }

        test(graph.numberOfTriangles() == 0);
    }
}

int main(){ // NOLINT(*-exception-escape)
    testSimpleConstruction();
    testCompleteGraphConstruction(5);
    testCompleteGraphConstruction(20);
    testCompleteGraphConstruction(100);

    testCompleteGraphConstructionWithSingleAdditionalEdge(5);
    testCompleteGraphConstructionWithSingleAdditionalEdge(20);
    testCompleteGraphConstructionWithSingleAdditionalEdge(100);

    testCycle(5);
    testCycle(20);
    testCycle(100);

    return 0;
}