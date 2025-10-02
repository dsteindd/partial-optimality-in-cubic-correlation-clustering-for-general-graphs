#include "andres/partial/helpers.hxx"
#include "stdexcept"

using namespace partial;
namespace {

    void testMaxFlowProblems();

    void testDisconnectedGraph();

    void test(bool condition) {
        if (!condition)
            throw std::logic_error("Error in minimal-separation-cost tests.");
    }

    void testPath() {
        using Graph = andres::graph::TriangleGraph<>;

        Graph graph(4);
        graph.insertEdge(0, 1);
        graph.insertEdge(1, 2);
        graph.insertEdge(2, 3);

        std::vector<double> edgeCosts(graph.numberOfEdges());
        edgeCosts[0] = 1;
        edgeCosts[1] = 2;
        edgeCosts[2] = 3;

        std::vector<double> const triangleCosts(graph.numberOfTriangles());

        size_t const sourceVertex = 0;
        size_t const sinkVertex = 3;

        auto separationCost = getMinimalSeparationCost<double>(
                graph,
                edgeCosts,
                triangleCosts,
                {sourceVertex},
                {sinkVertex}
        );

        test(separationCost == 1);
    }


    void testMaxFlowProblems() {
        using Graph = andres::graph::TriangleGraph<>;

        // define graph
        Graph graph;
        graph.insertVertices(6);
        graph.insertEdge(0, 1);
        graph.insertEdge(0, 2);
        graph.insertEdge(1, 3);
        graph.insertEdge(2, 4);
        graph.insertEdge(3, 4);
        graph.insertEdge(3, 5);
        graph.insertEdge(4, 5);

        // define edge weights
        std::vector<double> edgeCosts(graph.numberOfEdges());
        edgeCosts[0] = 20;
        edgeCosts[1] = 15;
        edgeCosts[2] = 10;
        edgeCosts[3] = 5;
        edgeCosts[4] = 5;
        edgeCosts[5] = 8;
        edgeCosts[6] = 10;

        // define triangle costs
        std::vector<double> triangleCosts(graph.numberOfTriangles(), 0);

        // define source and sink vertex
        size_t const sourceVertexIndex = 0;
        size_t const sinkVertexIndex = 5;

        auto separationCost = getMinimalSeparationCost<double>(
                graph,
                edgeCosts,
                triangleCosts,
                {sourceVertexIndex},
                {sinkVertexIndex}
        );

        test(separationCost == 15);

        edgeCosts[3] = 10;
        separationCost = getMinimalSeparationCost<double>(
                graph,
                edgeCosts,
                triangleCosts,
                {sourceVertexIndex},
                {sinkVertexIndex}
        );

        test(separationCost == 18);

        triangleCosts[0] = 1;
        separationCost = getMinimalSeparationCost<double>(
                graph,
                edgeCosts,
                triangleCosts,
                {sourceVertexIndex},
                {sinkVertexIndex}
        );

        test(separationCost == 19);

        triangleCosts[0] = 3;
        separationCost = getMinimalSeparationCost<double>(
                graph,
                edgeCosts,
                triangleCosts,
                {sourceVertexIndex},
                {sinkVertexIndex}
        );

        test(separationCost == 20);


    }


    void testDisconnectedGraph() {
        using Graph = andres::graph::TriangleGraph<>;

        Graph graph(5);
        graph.insertEdge(0, 1);
        graph.insertEdge(0, 2);
        graph.insertEdge(3, 4);

        size_t const sourceVertex = 0;
        size_t const sinkVertex = 0;

        std::vector<double> const edgeCosts(graph.numberOfEdges(), 1);
        std::vector<double> const triangleCosts(graph.numberOfTriangles(), 2);

        auto separationCost = getMinimalSeparationCost<double>(
                graph,
                edgeCosts,
                triangleCosts,
                {sourceVertex},
                {sinkVertex}
        );

        test(separationCost == 0);
    }

    template<class T = double>
    void testCompleteGraph(size_t n, T edgeCost, T triangleCost, size_t sourceVertex, size_t sinkVertex) {
        using Graph = andres::graph::TriangleGraph<>;

        Graph graph(n);

        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < i; ++j) {
                graph.insertEdge(i, j);
            }
        }

        std::vector<T> const edgeCosts(graph.numberOfEdges(), edgeCost);
        std::vector<T> const triangleCosts(graph.numberOfTriangles(), triangleCost);

        test(graph.numberOfEdges() == n * (n - 1) / 2);
        test(graph.numberOfTriangles() == n * (n - 1) * (n - 2) / 6);

        auto separationCost = getMinimalSeparationCost<T>(
                graph,
                edgeCosts,
                triangleCosts,
                {sourceVertex},
                {sinkVertex}
        );

        T expectedSeparationCost = edgeCost * (n - 1) + triangleCost * ((n - 1) * (n - 2)) / 2;

        test(separationCost == expectedSeparationCost);
    }

    void testCompleteGraphSettings() {

        testCompleteGraph<long>(50, 2, 3, 0, 49);
        testCompleteGraph<long>(100, 2, 3, 0, 99);
        testCompleteGraph<long>(50, 17, 37, 0, 49);
        testCompleteGraph<long>(100, 17, 37, 0, 99);
        testCompleteGraph<long>(51, 2, 3, 0, 50);
        testCompleteGraph<long>(101, 2, 3, 0, 100);
        testCompleteGraph<long>(51, 17, 37, 0, 50);
        testCompleteGraph<long>(101, 17, 37, 0, 100);

        testCompleteGraph<double>(50, 2, 3, 0, 49);
        testCompleteGraph<double>(100, 2, 3, 0, 99);
        testCompleteGraph<double>(50, 17, 37, 0, 49);
        testCompleteGraph<double>(100, 17, 37, 0, 99);
        testCompleteGraph<double>(51, 2, 3, 0, 50);
        testCompleteGraph<double>(101, 2, 3, 0, 100);
        testCompleteGraph<double>(51, 17, 37, 0, 50);
        testCompleteGraph<double>(101, 17, 37, 0, 100);


        testCompleteGraph<long>(50, 2, 3, 5, 33);
        testCompleteGraph<long>(100, 2, 3, 5, 33);
        testCompleteGraph<long>(50, 17, 37, 5, 33);
        testCompleteGraph<long>(100, 17, 37, 5, 33);
        testCompleteGraph<long>(51, 2, 3, 5, 33);
        testCompleteGraph<long>(101, 2, 3, 5, 33);
        testCompleteGraph<long>(51, 17, 37, 5, 33);
        testCompleteGraph<long>(101, 17, 37, 5, 33);

        testCompleteGraph<double>(50, 2, 3, 5, 33);
        testCompleteGraph<double>(100, 2, 3, 5, 33);
        testCompleteGraph<double>(50, 17, 37, 5, 33);
        testCompleteGraph<double>(100, 17, 37, 5, 33);
        testCompleteGraph<double>(51, 2, 3, 5, 33);
        testCompleteGraph<double>(101, 2, 3, 5, 33);
        testCompleteGraph<double>(51, 17, 37, 5, 33);
        testCompleteGraph<double>(101, 17, 37, 5, 33);
    }
}

int main(){ // NOLINT(*-exception-escape)
    testPath();
    testMaxFlowProblems();
    testDisconnectedGraph();
    testCompleteGraphSettings();

    return 0;
}


