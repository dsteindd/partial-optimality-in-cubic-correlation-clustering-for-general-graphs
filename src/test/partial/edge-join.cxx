#include "stdexcept"
#include "andres/partial/edge-join.hxx"

using namespace partial;
namespace {
    inline
    void test(bool condition) {
        if (!condition)
            throw std::logic_error("Error in EdgeJoin Tests.");
    }

    template<class T>
    void testTriangleOneNegativeCostEdgeCost() {
        using Graph = andres::graph::TriangleGraph<>;

        // fulfilled single edge
        {
            Graph graph(3);

            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);

            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = -3;
            edgeCosts[1] = 1;
            edgeCosts[2] = 1;

            std::vector<T> triangleCosts(graph.numberOfTriangles());
            triangleCosts[0] = -1;

            // tests
            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, 0) == 7);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, 0) == 5);
            test(edgeJoin(graph, edgeCosts, triangleCosts, 0));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, 1) == 1);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, 1) == 3);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, 1));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, 2) == 1);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, 2) == 3);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, 2));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 2);
            test(graph.numberOfEdges() == 1);
            test(graph.numberOfTriangles() == 0);
            test(edgeCosts[0] == 1);

        }

        {
            Graph graph(3);

            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);

            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = -3;
            edgeCosts[1] = 3;
            edgeCosts[2] = 3;

            std::vector<T> triangleCosts(graph.numberOfTriangles());
            triangleCosts[0] = -1;

            // tests
            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, 0) == 7);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, 0) == 7);
            test(edgeJoin(graph, edgeCosts, triangleCosts, 0));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, 1) == 1);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, 1) == 7);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, 1));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, 2) == 1);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, 2) == 7);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, 2));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 2);
            test(graph.numberOfEdges() == 1);
            test(graph.numberOfTriangles() == 0);
            test(edgeCosts[0] == 5);
        }

        // not fulfilled
        {
            Graph graph(3);

            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);

            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = -3;
            edgeCosts[1] = 1;
            edgeCosts[2] = 1;

            std::vector<T> triangleCosts(graph.numberOfTriangles());
            triangleCosts[0] = 3;

            // tests
            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, 0) == 6);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, 0) == 7);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, 0));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, 1) == 0);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, 1) == 5);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, 1));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, 2) == 0);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, 2) == 5);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, 2));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 3);
            test(graph.numberOfEdges() == 3);
            test(graph.numberOfTriangles() == 1);
            test(edgeCosts[0] == -3);
            test(edgeCosts[1] == 1);
            test(edgeCosts[2] == 1);
            test(triangleCosts[0] == 3);
        }
    }


    template<class T>
    void testTriangleTwoNegativeCostEdgeCosts() {
        using Graph = andres::graph::TriangleGraph<>;

        // fulfilled for edge 01
        {
            Graph graph(3);

            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);


            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = -3;
            edgeCosts[1] = -1;
            edgeCosts[2] = 4;

            std::vector<T> triangleCosts(graph.numberOfTriangles());
            triangleCosts[0] = -2;

            // tests
            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, 0) == 8);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, 0) == 6);
            test(edgeJoin(graph, edgeCosts, triangleCosts, 0));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, 1) == 4);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, 1) == 6);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, 1));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, 2) == 2);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, 2) == 7);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, 2));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 2);
            test(graph.numberOfEdges() == 1);
            test(graph.numberOfTriangles() == 0);

            test(edgeCosts[0] == 1);
        }

        // fulfilled for edge 01 - valid after first merge
        {
            Graph graph(3);

            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);


            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = -3;
            edgeCosts[1] = -1;
            edgeCosts[2] = 3;

            std::vector<T> triangleCosts(graph.numberOfTriangles());
            triangleCosts[0] = -2;

            // tests
            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, 0) == 8);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, 0) == 6);
            test(edgeJoin(graph, edgeCosts, triangleCosts, 0));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, 1) == 4);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, 1) == 6);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, 1));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, 2) == 2);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, 2) == 6);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, 2));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 1);
            test(graph.numberOfEdges() == 0);
            test(graph.numberOfTriangles() == 0);
        }

        // fulfilled for edge 12
        {
            Graph graph(3);

            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);

            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = 3;
            edgeCosts[1] = -1;
            edgeCosts[2] = -3;

            std::vector<T> triangleCosts(graph.numberOfTriangles());
            triangleCosts[0] = -2;

            // tests
            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, 0) == 2);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, 0) == 6);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, 0));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, 1) == 4);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, 1) == 6);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, 1));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, 2) == 8);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, 2) == 6);
            test(edgeJoin(graph, edgeCosts, triangleCosts, 2));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 1);
            test(graph.numberOfEdges() == 0);
            test(graph.numberOfTriangles() == 0);
        }

        // fulfilled for edge 01 and 12
        {
            Graph graph(3);

            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);

            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = -3;
            edgeCosts[1] = 1;
            edgeCosts[2] = -3;

            std::vector<T> triangleCosts(graph.numberOfTriangles());
            triangleCosts[0] = -2;

            // tests
            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, 0) == 8);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, 0) == 6);
            test(edgeJoin(graph, edgeCosts, triangleCosts, 0));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, 1) == 2);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, 1) == 6);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, 1));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, 2) == 8);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, 2) == 6);
            test(edgeJoin(graph, edgeCosts, triangleCosts, 2));

            // merge 01 first -> e = -4
            // merge 12 first -> e = -4
            // merging leads to a graph with only one node

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 1);
            test(graph.numberOfEdges() == 0);
            test(graph.numberOfTriangles() == 0);
        }

        // not fulfilled for any edge
        {
            Graph graph(3);

            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);

            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = -1;
            edgeCosts[1] = 1;
            edgeCosts[2] = -1;

            std::vector<T> triangleCosts(graph.numberOfTriangles());
            triangleCosts[0] = 4;

            // tests
            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, 0) == 2);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, 0) == 6);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, 0));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, 1) == 0);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, 1) == 6);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, 1));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, 2) == 2);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, 2) == 6);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, 2));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 3);
            test(graph.numberOfEdges() == 3);
            test(graph.numberOfTriangles() == 1);
            test(edgeCosts[0] == -1);
            test(edgeCosts[1] == 1);
            test(edgeCosts[2] == -1);
            test(triangleCosts[0] == 4);
        }
    }

    template<class T>
    void testCompleteGraph(size_t numberOfElements) {

        using Graph = andres::graph::TriangleGraph<>;

        // fulfilled with equality
        {
            Graph graph(numberOfElements);

            for (size_t i = 0; i < numberOfElements; ++i) {
                for (size_t j = 0; j < i; ++j) {
                    graph.insertEdge(i, j);
                }
            }

            std::vector<T> edgeCosts(graph.numberOfEdges(), 1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), 1);

            size_t const edgeIndex = graph.numberOfEdges() / 2;

            T x = -(static_cast<T>(numberOfElements - 2) +
                    static_cast<T>(numberOfElements - 1) * static_cast<T>(numberOfElements - 2) / 2) - 1;
            T lhs = -2 * x;
            T rhs = -x + static_cast<T>(numberOfElements - 2) +
                    static_cast<T>(numberOfElements - 1) * static_cast<T>(numberOfElements - 2) / 2;

            edgeCosts[edgeIndex] = x;

            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex) == rhs);
            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex) == lhs);
            test(edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == numberOfElements - 1);
            test(graph.numberOfEdges() == (numberOfElements - 1) * (numberOfElements - 2) / 2);
            test(graph.numberOfTriangles() ==
                 (numberOfElements - 1) * (numberOfElements - 2) * (numberOfElements - 3) / 6);
        }

        // fulfilled with without equality
        {
            Graph graph(numberOfElements);

            for (size_t i = 0; i < numberOfElements; ++i) {
                for (size_t j = 0; j < i; ++j) {
                    graph.insertEdge(i, j);
                }
            }

            std::vector<T> edgeCosts(graph.numberOfEdges(), 1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), 1);

            size_t const edgeIndex = graph.numberOfEdges() / 2;

            T x = -(static_cast<T>(numberOfElements - 2) +
                    static_cast<T>(numberOfElements - 1) * static_cast<T>(numberOfElements - 2) / 2);
            T lhs = -2 * x;
            T rhs = -x + static_cast<T>(numberOfElements - 2) +
                    static_cast<T>(numberOfElements - 1) * static_cast<T>(numberOfElements - 2) / 2;

            edgeCosts[edgeIndex] = x;

            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex) == rhs);
            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex) == lhs);
            test(edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == numberOfElements - 1);
            test(graph.numberOfEdges() == (numberOfElements - 1) * (numberOfElements - 2) / 2);
            test(graph.numberOfTriangles() ==
                 (numberOfElements - 1) * (numberOfElements - 2) * (numberOfElements - 3) / 6);
        }

        // not fulfilled
        {
            Graph graph(numberOfElements);

            for (size_t i = 0; i < numberOfElements; ++i) {
                for (size_t j = 0; j < i; ++j) {
                    graph.insertEdge(i, j);
                }
            }

            std::vector<T> edgeCosts(graph.numberOfEdges(), 1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), 1);

            size_t const edgeIndex = graph.numberOfEdges() / 2;

            T x = -(static_cast<T>(numberOfElements - 2) +
                    static_cast<T>(numberOfElements - 1) * static_cast<T>(numberOfElements - 2) / 2) + 1;
            T lhs = -2 * x;
            T rhs = -x + static_cast<T>(numberOfElements - 2) +
                    static_cast<T>(numberOfElements - 1) * static_cast<T>(numberOfElements - 2) / 2;

            edgeCosts[edgeIndex] = x;

            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex) == rhs);
            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex) == lhs);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);
            test(graph.numberOfVertices() == numberOfElements);
            test(graph.numberOfEdges() == numberOfElements * (numberOfElements - 1) / 2);
            test(graph.numberOfTriangles() == numberOfElements * (numberOfElements - 1) * (numberOfElements - 2) / 6);
        }

        // fulfilled no triangle costs; with equality
        {
            Graph graph(numberOfElements);

            for (size_t i = 0; i < numberOfElements; ++i) {
                for (size_t j = 0; j < i; ++j) {
                    graph.insertEdge(i, j);
                }
            }

            std::vector<T> edgeCosts(graph.numberOfEdges(), 1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), 1);

            size_t const edgeIndex = graph.numberOfEdges() / 2;

            std::transform(triangleCosts.begin(), triangleCosts.end(), triangleCosts.begin(), [](T) { return 0; });

            T x = -static_cast<T>(numberOfElements - 2);
            T lhs = -2 * x;
            T rhs = -x + static_cast<T>(numberOfElements - 2);

            edgeCosts[edgeIndex] = x;

            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex) == rhs);
            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex) == lhs);
            test(edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);
            test(graph.numberOfVertices() == numberOfElements - 1);
            test(graph.numberOfEdges() == (numberOfElements - 1) * (numberOfElements - 2) / 2);
            test(graph.numberOfTriangles() ==
                 (numberOfElements - 1) * (numberOfElements - 2) * (numberOfElements - 3) / 6);
        }

        // fulfilled no triangle costs; without equality
        {
            Graph graph(numberOfElements);

            for (size_t i = 0; i < numberOfElements; ++i) {
                for (size_t j = 0; j < i; ++j) {
                    graph.insertEdge(i, j);
                }
            }

            std::vector<T> edgeCosts(graph.numberOfEdges(), 1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), 1);

            size_t const edgeIndex = graph.numberOfEdges() / 2;

            std::transform(triangleCosts.begin(), triangleCosts.end(), triangleCosts.begin(), [](T) { return 0; });

            T x = -static_cast<T>(numberOfElements - 2) - 1;
            T lhs = -2 * x;
            T rhs = -x + static_cast<T>(numberOfElements - 2);

            edgeCosts[edgeIndex] = x;

            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex) == rhs);
            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex) == lhs);
            test(edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);
            test(graph.numberOfVertices() == numberOfElements - 1);
            test(graph.numberOfEdges() == (numberOfElements - 1) * (numberOfElements - 2) / 2);
            test(graph.numberOfTriangles() ==
                 (numberOfElements - 1) * (numberOfElements - 2) * (numberOfElements - 3) / 6);
        }

        // not fulfilled; no triangle costs; without equality
        {
            Graph graph(numberOfElements);

            for (size_t i = 0; i < numberOfElements; ++i) {
                for (size_t j = 0; j < i; ++j) {
                    graph.insertEdge(i, j);
                }
            }

            std::vector<T> edgeCosts(graph.numberOfEdges(), 1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), 1);

            size_t const edgeIndex = graph.numberOfEdges() / 2;

            std::transform(triangleCosts.begin(), triangleCosts.end(), triangleCosts.begin(), [](T) { return 0; });

            T x = -static_cast<T>(numberOfElements - 2) + 1;
            T lhs = -2 * x;
            T rhs = -x + static_cast<T>(numberOfElements - 2);

            edgeCosts[edgeIndex] = x;

            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex) == rhs);
            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex) == lhs);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == numberOfElements);
            test(graph.numberOfEdges() == numberOfElements * (numberOfElements - 1) / 2);
            test(graph.numberOfTriangles() == numberOfElements * (numberOfElements - 1) * (numberOfElements - 2) / 6);
        }
    }

    template<class T>
    void
    testSparseGraph() {
        using Graph = andres::graph::TriangleGraph<>;

        // fulfilled edge without any adjacent triangle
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

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex01) == 40);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex01) == 25);
            test(edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex01));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex02) == 30);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex02) == 20);
            test(edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex02));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex13) == 20);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex13) == 15);
            test(edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex13));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex24) == 10);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex24) == 15);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex24));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex34) == 10);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex34) == 28);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex34));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex35) == 16);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex35) == 28);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex35));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex45) == 20);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex45) == 28);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex45));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;
            // test after merge
            edgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 3);
            test(graph.numberOfEdges() == 3);
            test(graph.numberOfTriangles() == 1);
            test(triangleCosts[0] == 10);

            size_t const edge01 = graph.findEdge(0, 1).second;
            size_t const edge02 = graph.findEdge(0, 2).second;
            size_t const edge12 = graph.findEdge(1, 2).second;

            test(edgeCosts[edge01] == -10 || edgeCosts[edge02] == -10);
            test(edgeCosts[edge01] == -8 || edgeCosts[edge02] == -8);
            test(edgeCosts[edge12] == -10);
        }

        // fulfilled edge without adjacent triangles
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
            edgeCosts[0] = 20;
            edgeCosts[1] = 15;
            edgeCosts[2] = -10;
            edgeCosts[3] = 5;
            edgeCosts[4] = 5;
            edgeCosts[5] = 8;
            edgeCosts[6] = 10;

            // define triangle costs
            std::vector<T> triangleCosts(graph.numberOfTriangles(), 10);

            size_t const edgeIndex = 2;

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex) == 20);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex) == 15);
            test(edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex));

            for (size_t eIndex = 0; eIndex < graph.numberOfEdges(); ++eIndex) {
                if (edgeIndex == eIndex)
                    continue;

                test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, eIndex) == 0);
                test(!edgeJoin(graph, edgeCosts, triangleCosts, eIndex));
            }

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 5);
            test(graph.numberOfEdges() == 6);
            test(graph.numberOfTriangles() == 1);

            auto edge01 = graph.findEdge(0, 1);
            auto edge02 = graph.findEdge(0, 2);
            auto edge13 = graph.findEdge(1, 3);
            auto edge14 = graph.findEdge(1, 4);
            auto edge24 = graph.findEdge(2, 4);
            auto edge34 = graph.findEdge(3, 4);

            test(edge01.first);
            test(edge02.first);
            test(edge13.first);
            test(edge14.first);
            test(edge24.first);
            test(edge34.first);

            test(edgeCosts[edge01.second] == 20);
            test(edgeCosts[edge02.second] == 15);
            test(edgeCosts[edge13.second] == 8);
            test(edgeCosts[edge14.second] == 5);
            test(edgeCosts[edge24.second] == 5);
            test(edgeCosts[edge34.second] == 10);

            test(triangleCosts[0] == 10);
        }

        // fulfilled with equality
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
            edgeCosts[2] = -5;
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

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex01) == 40);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex01) == 25);
            test(edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex01));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex02) == 30);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex02) == 20);
            test(edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex02));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex13) == 10);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex13) == 10);
            test(edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex13));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex24) == 10);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex24) == 10);
            test(edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex24));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex34) == 10);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex34) == 28);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex34));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex35) == 16);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex35) == 28);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex35));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex45) == 20);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex45) == 28);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex45));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;
            // after merging
            edgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 3);
            test(graph.numberOfEdges() == 3);
            test(graph.numberOfTriangles() == 1);

            auto edge01 = graph.findEdge(0, 1);
            auto edge12 = graph.findEdge(1, 2);
            auto edge02 = graph.findEdge(0, 2);

            test(edge01.first && edge02.first && edge12.first);

            test(edgeCosts[edge01.second] == -10 || edgeCosts[edge02.second] == -10);
            test(edgeCosts[edge01.second] == -8 || edgeCosts[edge02.second] == -8);
            test(edgeCosts[edge12.second] == -10);
        }

        // fulfilled with equality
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
            edgeCosts[0] = 20;
            edgeCosts[1] = 15;
            edgeCosts[2] = -5;
            edgeCosts[3] = 5;
            edgeCosts[4] = 5;
            edgeCosts[5] = 8;
            edgeCosts[6] = 10;

            // define triangle costs
            std::vector<T> triangleCosts(graph.numberOfTriangles(), 10);

            size_t const edgeIndex = 2;

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex) == 10);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex) == 10);
            test(edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex));

            for (size_t eIndex = 0; eIndex < edgeIndex; ++eIndex) {
                if (eIndex == edgeIndex)
                    continue;

                test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, eIndex) == 0);
                test(!edgeJoin(graph, edgeCosts, triangleCosts, eIndex));
            }

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 5);
            test(graph.numberOfEdges() == 6);
            test(graph.numberOfTriangles() == 1);

            auto edge01 = graph.findEdge(0, 1);
            auto edge02 = graph.findEdge(0, 2);
            auto edge13 = graph.findEdge(1, 3);
            auto edge14 = graph.findEdge(1, 4);
            auto edge24 = graph.findEdge(2, 4);
            auto edge34 = graph.findEdge(3, 4);

            test(edge01.first);
            test(edge02.first);
            test(edge13.first);
            test(edge14.first);
            test(edge24.first);
            test(edge34.first);

            test(edgeCosts[edge01.second] == 20);
            test(edgeCosts[edge02.second] == 15);
            test(edgeCosts[edge13.second] == 8);
            test(edgeCosts[edge14.second] == 5);
            test(edgeCosts[edge24.second] == 5);
            test(edgeCosts[edge34.second] == 10);

            test(triangleCosts[0] == 10);
        }

        // not fulfilled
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
            edgeCosts[2] = -4;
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

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex01) == 40);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex01) == 24);
            test(edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex01));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex02) == 30);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex02) == 19);
            test(edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex02));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex13) == 8);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex13) == 9);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex13));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex24) == 10);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex24) == 9);
            test(edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex24));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex34) == 10);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex34) == 27);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex34));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex35) == 16);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex35) == 27);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex35));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex45) == 20);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex45) == 28);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex45));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;
            // after join
            edgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 3);
            test(graph.numberOfEdges() == 3);
            test(graph.numberOfTriangles() == 1);

            auto edge01 = graph.findEdge(0, 1);
            auto edge02 = graph.findEdge(0, 2);
            auto edge12 = graph.findEdge(1, 2);

            test(edge01.first && edge02.first && edge12.first);
            test(edgeCosts[edge01.second] == -9 || edgeCosts[edge02.second] == -9);
            test(edgeCosts[edge01.second] == -10 || edgeCosts[edge02.second] == -10);
            test(edgeCosts[edge12.second] == -8);

            test(triangleCosts[0] == 10);
        }

        // not fulfilled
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
            edgeCosts[0] = 20;
            edgeCosts[1] = 15;
            edgeCosts[2] = -4;
            edgeCosts[3] = 5;
            edgeCosts[4] = 5;
            edgeCosts[5] = 8;
            edgeCosts[6] = 10;

            // define triangle costs
            std::vector<T> triangleCosts(graph.numberOfTriangles(), 10);

            size_t const edgeIndex = 2;

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex) == 8);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex) == 9);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex));

            for (size_t eIndex = 0; eIndex < edgeIndex; ++eIndex) {
                if (eIndex == edgeIndex)
                    continue;

                test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, eIndex) == 0);
                test(!edgeJoin(graph, edgeCosts, triangleCosts, eIndex));

            }

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 6);
            test(graph.numberOfEdges() == 7);
            test(graph.numberOfTriangles() == 1);

            test(edgeCosts[0] == 20);
            test(edgeCosts[1] == 15);
            test(edgeCosts[2] == -4);
            test(edgeCosts[3] == 5);
            test(edgeCosts[4] == 5);
            test(edgeCosts[5] == 8);
            test(edgeCosts[6] == 10);

            test(triangleCosts[0] == 10);
        }

        // negative triplet cost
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
            edgeCosts[2] = -4;
            edgeCosts[3] = -5;
            edgeCosts[4] = -5;
            edgeCosts[5] = -8;
            edgeCosts[6] = -10;

            // define triangle costs
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -10);

            size_t const edgeIndex01 = 0;
            size_t const edgeIndex02 = 1;
            size_t const edgeIndex13 = 2;
            size_t const edgeIndex24 = 3;
            size_t const edgeIndex34 = 4;
            size_t const edgeIndex35 = 5;
            size_t const edgeIndex45 = 6;

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex01) == 40);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex01) == 24);
            test(edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex01));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex02) == 30);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex02) == 19);
            test(edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex02));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex13) == 8);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex13) == 9);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex13));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex24) == 10);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex24) == 9);
            test(edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex24));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex34) == 20);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex34) == 27);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex34));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex35) == 26);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex35) == 27);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex35));

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex45) == 30);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex45) == 28);
            test(edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex45));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 1);
            test(graph.numberOfEdges() == 0);
            test(graph.numberOfTriangles() == 0);
        }

        // not fulfilled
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
            edgeCosts[0] = 20;
            edgeCosts[1] = 15;
            edgeCosts[2] = -4;
            edgeCosts[3] = 5;
            edgeCosts[4] = 5;
            edgeCosts[5] = 8;
            edgeCosts[6] = 10;

            // define triangle costs
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -10);

            size_t const edgeIndex = 2;

            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex) == 8);
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex) == 9);
            test(!edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex));

            for (size_t eIndex = 0; eIndex < edgeIndex; ++eIndex) {
                if (eIndex == edgeIndex)
                    continue;

                test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, eIndex) == 0);
                test(!edgeJoin(graph, edgeCosts, triangleCosts, eIndex));

            }

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);
            test(graph.numberOfVertices() == 6);
            test(graph.numberOfEdges() == 7);
            test(graph.numberOfTriangles() == 1);

            test(edgeCosts[0] == 20);
            test(edgeCosts[1] == 15);
            test(edgeCosts[2] == -4);
            test(edgeCosts[3] == 5);
            test(edgeCosts[4] == 5);
            test(edgeCosts[5] == 8);
            test(edgeCosts[6] == 10);

            test(triangleCosts[0] == -10);

        }
    }

    template<class T>
    inline
    void testAllPositiveCosts(size_t numberOfElements) {
        using Graph = andres::graph::TriangleGraph<>;

        Graph graph(numberOfElements);

        for (size_t i = 0; i < numberOfElements; ++i) {
            for (size_t j = 0; j < i; ++j) {
                graph.insertEdge(i, j);
            }
        }

        std::vector<T> const edgeCosts(graph.numberOfEdges(), +1);
        std::vector<T> const triangleCosts(graph.numberOfTriangles(), +1);


        for (size_t edgeIndex = 0; edgeIndex < graph.numberOfEdges(); ++edgeIndex) {
            T rhs = numberOfElements - 1 +
                    (numberOfElements - 1) * (numberOfElements - 2) / 2; // NOLINT(*-integer-division)


            test(!edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex));
            test(computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex) == rhs);
            test(computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex) == 0);
        }
    }
}

int main(){ // NOLINT(*-exception-escape)
    testAllPositiveCosts<long>(20);
    testAllPositiveCosts<double>(20);
    testAllPositiveCosts<long>(25);
    testAllPositiveCosts<double>(25);

    testTriangleOneNegativeCostEdgeCost<long>();
    testTriangleOneNegativeCostEdgeCost<double>();

    testTriangleTwoNegativeCostEdgeCosts<long>();
    testTriangleTwoNegativeCostEdgeCosts<double>();

    testCompleteGraph<long>(20);
    testCompleteGraph<double>(20);
    testCompleteGraph<long>(25);
    testCompleteGraph<double>(25);
    testSparseGraph<long>();
    testSparseGraph<double>();
}