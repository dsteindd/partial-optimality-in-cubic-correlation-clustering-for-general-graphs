#include "andres/partial/independent-subproblems.hxx"
#include "stdexcept"
#include "andres/graph/components.hxx"
#include "chrono"

using namespace partial;
namespace {
    void test(bool condition) {
        if (!condition)
            throw std::logic_error("Error in independent-subproblems tests.");
    }

    using Graph = andres::graph::TriangleGraph<>;

    template<class T>
    void
    testCompleteGraphPartition( // NOLINT(*-function-cognitive-complexity)
            size_t n,
            size_t p
    ) {

        assert(n % p == 0);

        size_t const k = n / p;

        Graph graph(n);

        for (size_t i = 0; i < graph.numberOfVertices(); ++i) {
            for (size_t j = 0; j < i; ++j) {
                graph.insertEdge(i, j);
            }
        }

        std::vector<T> edgeCosts(graph.numberOfTriangles());
        std::vector<T> triangleCosts(graph.numberOfTriangles());

        for (size_t i = 0; i < graph.numberOfVertices(); ++i) {
            for (size_t j = 0; j < i; ++j) {
                size_t const edgeIndex = graph.findEdge(i, j).second;

                size_t const si = i / k;
                size_t const sj = j / k;

                if (si != sj) {
                    // different subsets of partition
                    edgeCosts[edgeIndex] = +1;
                } else {
                    edgeCosts[edgeIndex] = -1;
                }

                for (size_t m = 0; m < j; ++m) {
                    size_t const triangleIndex = graph.findTriangle(i, j, m).second;

                    size_t const sm = m / k;

                    if ((si == sj) && (sj == sm)) {
                        triangleCosts[triangleIndex] = -1;
                    } else {
                        triangleCosts[triangleIndex] = +1;
                    }
                }
            }
        }

        std::set<size_t> cutEdges;
        std::set<size_t> cutTriangles;
        findIndependentSubproblems(
                graph,
                edgeCosts,
                triangleCosts,
                cutEdges,
                cutTriangles
        );

        for (size_t i = 0; i < graph.numberOfVertices(); ++i) {
            for (size_t j = 0; j < i; ++j) {
                auto edge = graph.findEdge(i, j);

                size_t const si = i / k;
                size_t const sj = j / k;

                if (si != sj) {
                    // different subsets of partition
                    test(!edge.first);
                } else {
                    test(edge.first);
                    edgeCosts[edge.second] = -1;
                }

                for (size_t m = 0; m < j; ++m) {
                    auto triangle = graph.findTriangle(i, j, m);

                    size_t const sm = m / k;

                    if (si == sj && sj == sm) {
                        test(triangle.first);
                        test(triangleCosts[triangle.second] == -1);
                    } else {
                        test(!triangle.first);
                    }
                }
            }
        }

        for (size_t triangleIndex = 0; triangleIndex < graph.numberOfTriangles(); ++triangleIndex) {
            size_t const u = graph.vertexOfTriangle(triangleIndex, 0);
            size_t const v = graph.vertexOfTriangle(triangleIndex, 1);
            size_t const w = graph.vertexOfTriangle(triangleIndex, 2);

            auto uvEdge = graph.findEdge(u, v);
            auto uwEdge = graph.findEdge(u, w);
            auto vwEdge = graph.findEdge(v, w);

            test(uvEdge.first);
            test(uwEdge.first);
            test(vwEdge.first);
        }
    }

    template<class T>
    void
    testSparse1() {

        Graph graph(6);
        graph.insertEdge(0, 1);
        graph.insertEdge(0, 2);
        graph.insertEdge(1, 2);
        graph.insertEdge(1, 3);
        graph.insertEdge(1, 4);
        graph.insertEdge(1, 5);
        graph.insertEdge(2, 3);
        graph.insertEdge(3, 4);
        graph.insertEdge(4, 5);


        std::vector<T> edgeCosts(graph.numberOfEdges());
        std::vector<T> triangleCosts(graph.numberOfTriangles(), +1);
        edgeCosts[0] = -1;
        edgeCosts[1] = -1;
        edgeCosts[2] = +1;
        edgeCosts[3] = +1;
        edgeCosts[4] = -1;
        edgeCosts[5] = +1;
        edgeCosts[6] = -1;
        edgeCosts[7] = -1;
        edgeCosts[8] = -1;

        std::set<size_t> cutEdges;
        std::set<size_t> cutTriangles;

        findIndependentSubproblems(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

        test(graph.numberOfVertices() == 6);
        test(graph.numberOfEdges() == 9);
        test(graph.numberOfTriangles() == 4);
        test(graph.findEdge(0, 1).first);
        test(graph.findEdge(0, 2).first);
        test(graph.findEdge(1, 2).first);
        test(graph.findEdge(1, 3).first);
        test(graph.findEdge(1, 4).first);
        test(graph.findEdge(1, 5).first);
        test(graph.findEdge(2, 3).first);
        test(graph.findEdge(3, 4).first);
        test(graph.findEdge(4, 5).first);
    }


    template<class T>
    void
    testSparse2() {

        {
            Graph graph(6);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);
            graph.insertEdge(1, 3);
            graph.insertEdge(1, 4);
            graph.insertEdge(1, 5);
            graph.insertEdge(2, 3);
            graph.insertEdge(3, 4);
            graph.insertEdge(4, 5);

            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = -1;
            edgeCosts[1] = -1;
            edgeCosts[2] = +1;
            edgeCosts[3] = +1;
            edgeCosts[4] = -1;
            edgeCosts[5] = +1;
            edgeCosts[6] = -1;
            edgeCosts[7] = -1;
            edgeCosts[8] = +1;

            std::vector<T> triangleCosts(graph.numberOfTriangles(), +1);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            findIndependentSubproblems(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 6);
            test(graph.numberOfEdges() == 7);
            test(graph.numberOfTriangles() == 3);
            test(graph.findEdge(0, 1).first);
            test(graph.findEdge(0, 2).first);
            test(graph.findEdge(1, 2).first);
            test(graph.findEdge(1, 3).first);
            test(graph.findEdge(1, 4).first);
            test(!graph.findEdge(1, 5).first);
            test(graph.findEdge(2, 3).first);
            test(graph.findEdge(3, 4).first);
            test(!graph.findEdge(4, 5).first);
        }

        {
            Graph graph(6);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);
            graph.insertEdge(1, 3);
            graph.insertEdge(1, 4);
            graph.insertEdge(1, 5);
            graph.insertEdge(2, 3);
            graph.insertEdge(3, 4);
            graph.insertEdge(4, 5);


            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = -1;
            edgeCosts[1] = -1;
            edgeCosts[2] = +1;
            edgeCosts[3] = +1;
            edgeCosts[4] = -1;
            edgeCosts[5] = +1;
            edgeCosts[6] = -1;
            edgeCosts[7] = -1;
            edgeCosts[8] = +1;

            std::vector<T> triangleCosts(graph.numberOfTriangles(), +1);
            triangleCosts[graph.findTriangle(1, 4, 5).second] = -1;

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            findIndependentSubproblems(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 6);
            test(graph.numberOfEdges() == 9);
            test(graph.numberOfTriangles() == 4);
            test(graph.findEdge(0, 1).first);
            test(graph.findEdge(0, 2).first);
            test(graph.findEdge(1, 2).first);
            test(graph.findEdge(1, 3).first);
            test(graph.findEdge(1, 4).first);
            test(graph.findEdge(1, 5).first);
            test(graph.findEdge(2, 3).first);
            test(graph.findEdge(3, 4).first);
            test(graph.findEdge(4, 5).first);
        }
    }

    template<class T>
    void
    testSparse3() {

        {
            Graph graph(6);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);
            graph.insertEdge(1, 3);
            graph.insertEdge(1, 4);
            graph.insertEdge(1, 5);
            graph.insertEdge(2, 3);
            graph.insertEdge(3, 4);
            graph.insertEdge(4, 5);

            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = +1;
            edgeCosts[1] = -1;
            edgeCosts[2] = +1;
            edgeCosts[3] = +1;
            edgeCosts[4] = -1;
            edgeCosts[5] = +1;
            edgeCosts[6] = -1;
            edgeCosts[7] = +1;
            edgeCosts[8] = +1;

            std::vector<T> triangleCosts(graph.numberOfTriangles(), +1);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            findIndependentSubproblems(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 6);
            test(graph.numberOfEdges() == 3);
            test(graph.numberOfTriangles() == 0);
            test(!graph.findEdge(0, 1).first);
            test(graph.findEdge(0, 2).first);
            test(!graph.findEdge(1, 2).first);
            test(!graph.findEdge(1, 3).first);
            test(graph.findEdge(1, 4).first);
            test(!graph.findEdge(1, 5).first);
            test(graph.findEdge(2, 3).first);
            test(!graph.findEdge(3, 4).first);
            test(!graph.findEdge(4, 5).first);
        }

        {
            Graph graph(6);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);
            graph.insertEdge(1, 3);
            graph.insertEdge(1, 4);
            graph.insertEdge(1, 5);
            graph.insertEdge(2, 3);
            graph.insertEdge(3, 4);
            graph.insertEdge(4, 5);

            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = +1;
            edgeCosts[1] = -1;
            edgeCosts[2] = +1;
            edgeCosts[3] = +1;
            edgeCosts[4] = -1;
            edgeCosts[5] = +1;
            edgeCosts[6] = -1;
            edgeCosts[7] = +1;
            edgeCosts[8] = +1;

            std::vector<T> triangleCosts(graph.numberOfTriangles(), +1);
            triangleCosts[graph.findTriangle(0, 1, 2).second] = -1;

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            findIndependentSubproblems(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 6);
            test(graph.numberOfEdges() == 7);
            test(graph.numberOfTriangles() == 3);
            test(graph.findEdge(0, 1).first);
            test(graph.findEdge(0, 2).first);
            test(graph.findEdge(1, 2).first);
            test(graph.findEdge(1, 3).first);
            test(graph.findEdge(1, 4).first);
            test(!graph.findEdge(1, 5).first);
            test(graph.findEdge(2, 3).first);
            test(graph.findEdge(3, 4).first);
            test(!graph.findEdge(4, 5).first);
        }

        {
            Graph graph(6);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);
            graph.insertEdge(1, 3);
            graph.insertEdge(1, 4);
            graph.insertEdge(1, 5);
            graph.insertEdge(2, 3);
            graph.insertEdge(3, 4);
            graph.insertEdge(4, 5);

            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = +1;
            edgeCosts[1] = -1;
            edgeCosts[2] = +1;
            edgeCosts[3] = +1;
            edgeCosts[4] = -1;
            edgeCosts[5] = +1;
            edgeCosts[6] = -1;
            edgeCosts[7] = +1;
            edgeCosts[8] = +1;

            std::vector<T> triangleCosts(graph.numberOfTriangles(), +1);
            triangleCosts[graph.findTriangle(1, 4, 5).second] = -1;

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            findIndependentSubproblems(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 6);
            test(graph.numberOfEdges() == 5);
            test(graph.numberOfTriangles() == 1);
            test(!graph.findEdge(0, 1).first);
            test(graph.findEdge(0, 2).first);
            test(!graph.findEdge(1, 2).first);
            test(!graph.findEdge(1, 3).first);
            test(graph.findEdge(1, 4).first);
            test(graph.findEdge(1, 5).first);
            test(graph.findEdge(2, 3).first);
            test(!graph.findEdge(3, 4).first);
            test(graph.findEdge(4, 5).first);
        }
    }


    template<class T>
    void
    testSparseAllNegative() {

        Graph graph(6);
        graph.insertEdge(0, 1);
        graph.insertEdge(0, 2);
        graph.insertEdge(1, 2);
        graph.insertEdge(1, 3);
        graph.insertEdge(1, 4);
        graph.insertEdge(1, 5);
        graph.insertEdge(2, 3);
        graph.insertEdge(3, 4);
        graph.insertEdge(4, 5);

        std::vector<T> edgeCosts(graph.numberOfEdges(), -1);

        std::vector<T> triangleCosts(graph.numberOfTriangles(), +1);

        std::set<size_t> cutEdges;
        std::set<size_t> cutTriangles;

        findIndependentSubproblems(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

        test(graph.numberOfVertices() == 6);
        test(graph.numberOfEdges() == 9);
        test(graph.numberOfTriangles() == 4);
        test(graph.findEdge(0, 1).first);
        test(graph.findEdge(0, 2).first);
        test(graph.findEdge(1, 2).first);
        test(graph.findEdge(1, 3).first);
        test(graph.findEdge(1, 4).first);
        test(graph.findEdge(1, 5).first);
        test(graph.findEdge(2, 3).first);
        test(graph.findEdge(3, 4).first);
        test(graph.findEdge(4, 5).first);
    }

    template<class T>
    void
    testSparseAllPositive() {

        Graph graph(6);
        graph.insertEdge(0, 1);
        graph.insertEdge(0, 2);
        graph.insertEdge(1, 2);
        graph.insertEdge(1, 3);
        graph.insertEdge(1, 4);
        graph.insertEdge(1, 5);
        graph.insertEdge(2, 3);
        graph.insertEdge(3, 4);
        graph.insertEdge(4, 5);

        std::vector<T> edgeCosts(graph.numberOfEdges(), +1);

        std::vector<T> triangleCosts(graph.numberOfTriangles(), +1);

        std::set<size_t> cutEdges;
        std::set<size_t> cutTriangles;

        findIndependentSubproblems(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

        test(graph.numberOfVertices() == 6);
        test(graph.numberOfEdges() == 0);
        test(graph.numberOfTriangles() == 0);
        test(!graph.findEdge(0, 1).first);
        test(!graph.findEdge(0, 2).first);
        test(!graph.findEdge(1, 2).first);
        test(!graph.findEdge(1, 3).first);
        test(!graph.findEdge(1, 4).first);
        test(!graph.findEdge(1, 5).first);
        test(!graph.findEdge(2, 3).first);
        test(!graph.findEdge(3, 4).first);
        test(!graph.findEdge(4, 5).first);
    }
}

int main(){ // NOLINT(*-exception-escape)
    testCompleteGraphPartition<double>(12, 3);
    testCompleteGraphPartition<double>(60, 20);
    testCompleteGraphPartition<double>(12, 12);
    testCompleteGraphPartition<double>(12, 1);
    testCompleteGraphPartition<double>(15, 3);
    testCompleteGraphPartition<double>(76, 19);
    testCompleteGraphPartition<double>(52, 13);
    testCompleteGraphPartition<double>(13, 1);

    testCompleteGraphPartition<long>(12, 3);
    testCompleteGraphPartition<long>(60, 20);
    testCompleteGraphPartition<long>(12, 12);
    testCompleteGraphPartition<long>(12, 1);
    testCompleteGraphPartition<long>(15, 3);
    testCompleteGraphPartition<long>(76, 19);
    testCompleteGraphPartition<long>(52, 13);
    testCompleteGraphPartition<long>(13, 1);

    testSparse1<double>();
    testSparse1<long>();
    testSparse2<double>();
    testSparse2<long>();
    testSparse3<double>();
    testSparse3<long>();
    testSparseAllNegative<double>();
    testSparseAllNegative<long>();
    testSparseAllPositive<double>();
    testSparseAllPositive<long>();


    return 0;
}