#include "andres/graph/triangle-graph.hxx"
#include "andres/partial/helpers.hxx"

using namespace partial;
namespace {
    using Graph = andres::graph::TriangleGraph<>;

    void test(bool condition) {
        if (!condition)
            throw std::logic_error("Error occurred in tests.");
    }

    void testMergingSimple() {
        Graph graph(3);
        graph.insertEdge(0, 1);
        graph.insertEdge(0, 2);
        graph.insertEdge(1, 2);

        std::vector<long> edgeCosts{
                -2,
                -4,
                3
        };

        std::vector<long> triangleCosts{
                5
        };

        mergeVertices(
                graph,
                edgeCosts,
                triangleCosts,
                {0, 1}
        );


        test(graph.numberOfVertices() == 2);
        test(graph.numberOfEdges() == 1);
        test(graph.numberOfTriangles() == 0);

        test(edgeCosts.size() == 1);
        test(triangleCosts.empty());

        test(edgeCosts[0] == 4);
    }

    void testMergingCompleteGraph(size_t n = 50, size_t vertex0 = 0, size_t vertex1 = 1) { // NOLINT(*-function-cognitive-complexity)
        assert(vertex0 < vertex1);
        Graph graph(n);

        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < i; ++j) {
                graph.insertEdge(i, j);
            }
        }

        std::vector<long> edgeCosts(graph.numberOfEdges(), 1);
        std::vector<long> triangleCosts(graph.numberOfTriangles(), 2);

        size_t const lastVertex = n - 1;

        for (size_t j = 0; j < graph.numberOfEdgesFromVertex(lastVertex); ++j) {
            size_t const edgeIndex = graph.edgeFromVertex(lastVertex, j);
            edgeCosts[edgeIndex] = 3;

            for (size_t k = 0; k < graph.numberOfEdgeTriangles(edgeIndex); ++k) {
                size_t const triangleIndex = graph.triangleOfEdge(edgeIndex, k);
                triangleCosts[triangleIndex] = 4;
            }
        }

        mergeVertices(
                graph,
                edgeCosts,
                triangleCosts,
                {vertex0, vertex1}
        );

        test(graph.numberOfVertices() == n - 1);
        test(graph.numberOfEdges() == (n - 1) * (n - 2) / 2);
        test(graph.numberOfTriangles() == (n - 1) * (n - 2) * (n - 3) / 6);

        size_t edgeTestCount = 0;
        // test costs of edges
        for (size_t edgeIndex = 0; edgeIndex < graph.numberOfEdges(); ++edgeIndex) {
            size_t u = graph.vertexOfEdge(edgeIndex, 0);
            size_t v = graph.vertexOfEdge(edgeIndex, 1);


            if (v == vertex0)
                std::swap(u, v);

            if (u == vertex1)
                std::swap(u, v);

            if (u == vertex0 && v == vertex1) {
                // cpij + cpi + cpj = 4 (last triangle) + 3 (last edge 1) + 3 (last edge 2)
                test(edgeCosts[edgeIndex] == 10);
                edgeTestCount += 1;
            } else if (u == vertex0 && v != vertex1) {
                if (vertex1 != lastVertex) {
                    // 1 (vertex0-v edge) + 1 (vertex1-v edge) + 2 (vertex0-vertex1-v triangle) if vertex1 is not last element
                    test(edgeCosts[edgeIndex] == 4);
                    edgeTestCount += 1;
                } else {
                    // vertex1 = lastVertex
                    test(edgeCosts[edgeIndex] == 1 + 3 + 4);
                    edgeTestCount += 1;
                }
            } else if (u != vertex0 && v == vertex1) {
                test(edgeCosts[edgeIndex] == 3);
                edgeTestCount += 1;
            } else {
                // u != vertex0 && v != vertex1
                test(edgeCosts[edgeIndex] == 1);
                edgeTestCount += 1;
            }
        }
        test(edgeTestCount == graph.numberOfEdges());

        // test triangle costs
        size_t triangleTestCount = 0;
        for (size_t triangleIndex = 0; triangleIndex < graph.numberOfTriangles(); ++triangleIndex) {
            size_t u = graph.vertexOfTriangle(triangleIndex, 0);
            size_t v = graph.vertexOfTriangle(triangleIndex, 1);
            size_t w = graph.vertexOfTriangle(triangleIndex, 2);

            if (v == vertex0)
                std::swap(u, v);
            if (w == vertex0)
                std::swap(u, w);

            if (u == vertex1)
                std::swap(u, v);

            if (w == vertex1)
                std::swap(v, w);

            if (u == vertex0 && v == vertex1) {
                // c_{v0(last)w} + c_{v1(last)w}
                // 4 + 4
                test(triangleCosts[triangleIndex] == 4 + 4);
                triangleTestCount += 1;
            } else if (u == vertex0 && v != vertex1) {
                // c_{v0vw} + c_{v1vw}
                if (vertex1 != lastVertex) {
                    // 2 + 2
                    test(triangleCosts[triangleIndex] == 2 + 2);
                    triangleTestCount += 1;
                } else {
                    // 2 + 4
                    test(triangleCosts[triangleIndex] == 2 + 4);
                    triangleTestCount += 1;
                }
            } else if (u != vertex0 && v == vertex1) {
                // 4
                test(triangleCosts[triangleIndex] == 4);
                triangleTestCount += 1;
            } else {
                // u != vertex0 && v != vertex1
                test(triangleCosts[triangleIndex] == 2);
                triangleTestCount += 1;
            }
        }
        test(triangleTestCount == graph.numberOfTriangles());
    }

    void testMergingNoInitialTriangles() {

        Graph graph(4);

        graph.insertEdge(0, 1);
        graph.insertEdge(1, 2);
        graph.insertEdge(2, 3);
        graph.insertEdge(3, 0);

        test(graph.numberOfEdges() == 4);
        test(graph.numberOfTriangles() == 0);

        std::vector<long> edgeCosts{
                1, 2, 3, 4
        };
        std::vector<long> triangleCosts(graph.numberOfTriangles(), 0);

        size_t const vertex0 = 0;
        size_t const vertex1 = 1;

        mergeVertices(
                graph,
                edgeCosts,
                triangleCosts,
                {vertex0, vertex1}
        );

        test(graph.numberOfEdges() == 3);
        test(graph.numberOfTriangles() == 1);
        test(edgeCosts.size() == 3);
        test(triangleCosts.size() == 1);

        test(triangleCosts[0] == 0);

        auto edge01 = graph.findEdge(0, 1);
        auto edge02 = graph.findEdge(0, 2);
        auto edge12 = graph.findEdge(1, 2);

        test(edge01.first);
        test(edge02.first);
        test(edge12.first);

        // 0 -> {0, 1}
        // 1 -> 3
        // 0-1 -> c013 + c30 + c31 (does not exist)
        test(edgeCosts[edge01.second] == 0 + 4 + 0);

        // 0-2 -> c012 + c02 + c12
        test(edgeCosts[edge02.second] == 0 + 0 + 2);

        // 1-2 -> c_32
        test(edgeCosts[edge12.second] == 3);
    }

    void testMergingSubsetOnCompleteGraph(
            size_t n,
            std::vector<size_t> const &vertices
    ) {
        for (auto v: vertices) {
            assert(v < n);
        }

        Graph graph(n);
        for (size_t i = 0; i < graph.numberOfVertices(); ++i) {
            for (size_t j = 0; j < i; ++j) {
                graph.insertEdge(i, j);
            }
        }

        size_t const mergeVertex = *std::min_element(vertices.begin(), vertices.end());

        std::vector<long> edgeCosts(graph.numberOfEdges(), 1);
        std::vector<long> triangleCosts(graph.numberOfTriangles(), 2);

        mergeVertices(
                graph,
                edgeCosts,
                triangleCosts,
                vertices
        );

        test(graph.numberOfVertices() == n - vertices.size() + 1);
        test(graph.numberOfEdges() == graph.numberOfVertices() * (graph.numberOfVertices() - 1) / 2);
        test(graph.numberOfTriangles() ==
             graph.numberOfVertices() * (graph.numberOfVertices() - 1) * (graph.numberOfVertices() - 2) / 6);

        for (size_t edgeIndex = 0; edgeIndex < graph.numberOfEdges(); ++edgeIndex) {
            size_t const u = graph.vertexOfEdge(edgeIndex, 0);
            size_t const v = graph.vertexOfEdge(edgeIndex, 1);

            if (u == mergeVertex || v == mergeVertex) {
                test(edgeCosts[edgeIndex] == vertices.size() + 2 * vertices.size() * (vertices.size() - 1) / 2);
            } else {
                test(edgeCosts[edgeIndex] == 1);
            }
        }

        for (size_t triangleIndex = 0; triangleIndex < graph.numberOfEdges(); ++triangleIndex) {
            size_t const u = graph.vertexOfTriangle(triangleIndex, 0);
            size_t const v = graph.vertexOfTriangle(triangleIndex, 1);
            size_t const w = graph.vertexOfTriangle(triangleIndex, 2);

            if (u == mergeVertex || v == mergeVertex || w == mergeVertex) {
                test(triangleCosts[triangleIndex] == 2 * vertices.size());
            } else {
                test(triangleCosts[triangleIndex] == 2);
            }
        }
    }
}

int main(){ // NOLINT(*-exception-escape)
    testMergingSimple();
    testMergingNoInitialTriangles();
    testMergingCompleteGraph(10, 0, 1);
    testMergingCompleteGraph(50, 0, 1);
    testMergingCompleteGraph(10, 0, 5);
    testMergingCompleteGraph(50, 0, 25);
    testMergingCompleteGraph(10, 0, 9);
    testMergingCompleteGraph(50, 0, 49);
    testMergingCompleteGraph(10, 5, 7);
    testMergingCompleteGraph(50, 5, 7);
    testMergingCompleteGraph(10, 5, 9);
    testMergingCompleteGraph(50, 5, 49);

    testMergingSubsetOnCompleteGraph(
            10,
            {0, 2, 3, 4, 5}
            );
    testMergingSubsetOnCompleteGraph(
            50,
            {0, 2, 3, 4, 5}
    );
    testMergingSubsetOnCompleteGraph(
            10,
            {0, 2, 3, 4, 9}
    );
    testMergingSubsetOnCompleteGraph(
            50,
            {0, 2, 3, 4, 49}
    );



    return 0;
}