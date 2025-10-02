#include "andres/partial/edge-subgraph.hxx"
#include "stdexcept"

using namespace partial;
namespace {
    inline
    void
    test(bool condition) {
        if (!condition)
            throw std::logic_error("Error in edgeSubgraph tests.");
    }

    template<class T>
    inline
    void
    testTriangle() {
        using Graph = andres::graph::TriangleGraph<>;

        // single merge; positive triangle cost
        {
            Graph graph(3);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);

            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = -5;
            edgeCosts[1] = 3;
            edgeCosts[2] = 4;

            std::vector<T> triangleCosts(graph.numberOfTriangles());
            triangleCosts[0] = 5;

            size_t const edgeIndex = 0;

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, 0) == -5);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, 0) == 0);
            test(edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeSubgraph(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 2);
            test(graph.numberOfEdges() == 1);
            test(graph.numberOfTriangles() == 0);

            test(edgeCosts[0] == 12);
        }

        // double merge; positive triangle cost
        {
            Graph graph(3);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);

            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = -7;
            edgeCosts[1] = 3;
            edgeCosts[2] = -5;

            std::vector<T> triangleCosts(graph.numberOfTriangles());
            triangleCosts[0] = 2;

            size_t const edgeIndex = 0;

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, 0) == -7);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, 0) == -5);
            test(edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeSubgraph(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 1);
            test(graph.numberOfEdges() == 0);
            test(graph.numberOfTriangles() == 0);
        }

        // single merge; with negative triangle cost
        {
            Graph graph(3);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);

            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = -5;
            edgeCosts[1] = 6;
            edgeCosts[2] = -4;

            std::vector<T> triangleCosts(graph.numberOfTriangles());
            triangleCosts[0] = -1;

            size_t const edgeIndex = 0;

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, 0) == -5);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, 0) == -5);
            test(edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeSubgraph(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 2);
            test(graph.numberOfEdges() == 1);
            test(graph.numberOfTriangles() == 0);

            test(edgeCosts[0] == 1);
        }

        // double merge; with negative triangle cost
        {
            Graph graph(3);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);

            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = -5;
            edgeCosts[1] = 3;
            edgeCosts[2] = -4;

            std::vector<T> triangleCosts(graph.numberOfTriangles());
            triangleCosts[0] = -1;

            size_t const edgeIndex = 0;

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, 0) == -5);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, 0) == -5);
            test(edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeSubgraph(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 1);
            test(graph.numberOfEdges() == 0);
            test(graph.numberOfTriangles() == 0);
        }

    }

    template<class T>
    inline
    void
    testCompleteGraph(size_t numberOfElements) {
        using Graph = andres::graph::TriangleGraph<>;

        {
            Graph graph(numberOfElements);
            for (size_t i = 0; i < numberOfElements; ++i) {
                for (size_t j = 0; j < i; ++j) {
                    graph.insertEdge(i, j);
                }
            }

            std::vector<T> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -3);

            size_t const edgeIndex = numberOfElements * (numberOfElements - 1) / 4;

            T threshold = 2 * static_cast<T>(numberOfElements - 2) * (-1) +
                          static_cast<T>(numberOfElements - 2) * static_cast<T>(numberOfElements - 2) * (-3);

            edgeCosts[edgeIndex] = threshold - 1;

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex) == threshold - 1);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex) == threshold);
            test(edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeSubgraph(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == numberOfElements - 1);
            test(graph.numberOfEdges() == (numberOfElements - 1) * (numberOfElements - 2) / 2);
            test(graph.numberOfTriangles() ==
                 (numberOfElements - 1) * (numberOfElements - 2) * (numberOfElements - 3) / 6);
        }

        {
            Graph graph(numberOfElements);
            for (size_t i = 0; i < numberOfElements; ++i) {
                for (size_t j = 0; j < i; ++j) {
                    graph.insertEdge(i, j);
                }
            }

            std::vector<T> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -3);

            size_t const edgeIndex = numberOfElements * (numberOfElements - 1) / 4;

            T threshold = 2 * static_cast<T>(numberOfElements - 2) * (-1) +
                          static_cast<T>(numberOfElements - 2) * static_cast<T>(numberOfElements - 2) * (-3);

            edgeCosts[edgeIndex] = threshold;

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex) == threshold);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex) == threshold);
            test(edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeSubgraph(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == numberOfElements - 1);
            test(graph.numberOfEdges() == (numberOfElements - 1) * (numberOfElements - 2) / 2);
            test(graph.numberOfTriangles() ==
                 (numberOfElements - 1) * (numberOfElements - 2) * (numberOfElements - 3) / 6);
        }

        {
            Graph graph(numberOfElements);
            for (size_t i = 0; i < numberOfElements; ++i) {
                for (size_t j = 0; j < i; ++j) {
                    graph.insertEdge(i, j);
                }
            }

            std::vector<T> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -3);

            size_t const edgeIndex = numberOfElements * (numberOfElements - 1) / 4;

            T threshold = 2 * static_cast<T>(numberOfElements - 2) * (-1) +
                          static_cast<T>(numberOfElements - 2) * static_cast<T>(numberOfElements - 2) * (-3);

            edgeCosts[edgeIndex] = threshold + 1;

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex) == threshold + 1);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex) == threshold);
            test(!edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeSubgraph(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == numberOfElements);
            test(graph.numberOfEdges() == numberOfElements * (numberOfElements - 1) / 2);
            test(graph.numberOfTriangles() == numberOfElements * (numberOfElements - 1) * (numberOfElements - 2) / 6);
        }
    }

    template<class T>
    inline
    void
    testPositiveEdgeCosts(size_t numberOfElements) {
        using Graph = andres::graph::TriangleGraph<>;

        {
            Graph graph(numberOfElements);
            for (size_t i = 0; i < numberOfElements; ++i) {
                for (size_t j = 0; j < i; ++j) {
                    graph.insertEdge(i, j);
                }
            }

            std::vector<T> const edgeCosts(graph.numberOfEdges(), +1);
            std::vector<T> const triangleCosts(graph.numberOfTriangles(), -1000);

            for (size_t edgeIndex = 0; edgeIndex < graph.numberOfEdges(); ++edgeIndex) {
                test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex) == 1);
                test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex) ==
                     -1000 * static_cast<T>(numberOfElements - 2) * static_cast<T>(numberOfElements - 2));
                test(!edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex));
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
            graph.insertEdge(1, 3);
            graph.insertEdge(2, 4);
            graph.insertEdge(3, 4);
            graph.insertEdge(3, 5);
            graph.insertEdge(4, 5);

            // define edge weights
            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = -20;
            edgeCosts[1] = -15;
            edgeCosts[2] = -10;
            edgeCosts[3] = -5;
            edgeCosts[4] = -5;
            edgeCosts[5] = -8;
            edgeCosts[6] = -10;

            // define triangle costs
            std::vector<T> triangleCosts(graph.numberOfTriangles(), 10);

            size_t const edgeIndex01 = 0;
            size_t const edgeIndex02 = 1;
            size_t const edgeIndex13 = 2;
            size_t const edgeIndex24 = 3;
            size_t const edgeIndex34 = 4;
            size_t const edgeIndex35 = 5;
            size_t const edgeIndex45 = 6;

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex01) == -20);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex01) == -25);
            test(!edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex01));

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex02) == -15);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex02) == -25);
            test(!edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex02));

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex13) == -10);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex13) == -33);
            test(!edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex13));

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex24) == -5);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex24) == -30);
            test(!edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex24));

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex34) == -5);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex34) == -33);
            test(!edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex34));

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex35) == -8);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex35) == -25);
            test(!edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex35));

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex45) == -10);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex45) == -18);
            test(!edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex45));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;
            // test after merge
            edgeSubgraph(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 6);
            test(graph.numberOfEdges() == 7);
            test(graph.numberOfTriangles() == 1);

            test(edgeCosts[0] == -20);
            test(edgeCosts[1] == -15);
            test(edgeCosts[2] == -10);
            test(edgeCosts[3] == -5);
            test(edgeCosts[4] == -5);
            test(edgeCosts[5] == -8);
            test(edgeCosts[6] = -10);

            test(triangleCosts[0] == 10);
        }

        {
            Graph graph(6);

            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 3);
            graph.insertEdge(2, 4);
            graph.insertEdge(3, 4);
            graph.insertEdge(3, 5);
            graph.insertEdge(4, 5);

            // define edge weights
            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = -25;
            edgeCosts[1] = -15;
            edgeCosts[2] = -10;
            edgeCosts[3] = -5;
            edgeCosts[4] = -5;
            edgeCosts[5] = -8;
            edgeCosts[6] = -10;

            // define triangle costs
            std::vector<T> triangleCosts(graph.numberOfTriangles(), 10);

            size_t const edgeIndex01 = 0;
            size_t const edgeIndex02 = 1;
            size_t const edgeIndex13 = 2;
            size_t const edgeIndex24 = 3;
            size_t const edgeIndex34 = 4;
            size_t const edgeIndex35 = 5;
            size_t const edgeIndex45 = 6;

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex01) == -25);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex01) == -25);
            test(edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex01));

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex02) == -15);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex02) == -30);
            test(!edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex02));

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex13) == -10);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex13) == -38);
            test(!edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex13));

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex24) == -5);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex24) == -30);
            test(!edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex24));

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex34) == -5);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex34) == -33);
            test(!edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex34));

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex35) == -8);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex35) == -25);
            test(!edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex35));

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex45) == -10);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex45) == -18);
            test(!edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex45));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;
            // test after merge
            edgeSubgraph(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 4);
            test(graph.numberOfEdges() == 5);
            test(graph.numberOfTriangles() == 2);
        }

        {
            Graph graph(6);

            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 3);
            graph.insertEdge(2, 4);
            graph.insertEdge(3, 4);
            graph.insertEdge(3, 5);
            graph.insertEdge(4, 5);

            // define edge weights
            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = -25;
            edgeCosts[1] = 15;
            edgeCosts[2] = 10;
            edgeCosts[3] = 5;
            edgeCosts[4] = 5;
            edgeCosts[5] = 8;
            edgeCosts[6] = 10;

            // define triangle costs
            std::vector<T> triangleCosts(graph.numberOfTriangles(), 10);

            size_t const edgeIndex01 = 0;
            size_t const edgeIndex02 = 1;
            size_t const edgeIndex13 = 2;
            size_t const edgeIndex24 = 3;
            size_t const edgeIndex34 = 4;
            size_t const edgeIndex35 = 5;
            size_t const edgeIndex45 = 6;

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex01) == -25);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex01) == 0);
            test(edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex01));

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex02) == 15);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex02) == -25);
            test(!edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex02));

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex13) == 10);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex13) == -25);
            test(!edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex13));

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex24) == 5);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex24) == 0);
            test(!edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex24));

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex34) == 5);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex34) == 0);
            test(!edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex34));

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex35) == 8);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex35) == 0);
            test(!edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex35));

            test(computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex45) == 10);
            test(computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex45) == 0);
            test(!edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex45));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;
            // test after merge
            edgeSubgraph(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 5);
            test(graph.numberOfEdges() == 6);
            test(graph.numberOfTriangles() == 1);
        }
    }
}


int main(){ // NOLINT(*-exception-escape)
    testTriangle<long>();
    testTriangle<double>();

    testCompleteGraph<long>(20);
    testCompleteGraph<double>(20);

    testCompleteGraph<long>(25);
    testCompleteGraph<double>(25);

    testPositiveEdgeCosts<long>(5);
    testPositiveEdgeCosts<double>(5);

    testPositiveEdgeCosts<long>(6);
    testPositiveEdgeCosts<double>(6);

    testSparseGraph<long>();
    testSparseGraph<double>();

    return 0;
}