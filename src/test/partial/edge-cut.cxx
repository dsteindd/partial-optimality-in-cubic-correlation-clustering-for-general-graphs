#include "stdexcept"
#include "andres/partial/edge-cut.hxx"

using namespace partial;
namespace {
    inline
    void test(bool condition) {
        if (!condition)
            throw std::logic_error("Error in EdgeCut tests.");
    }

    template<class T>
    void testTriangleOnePositiveCostEdgeCost() {
        using Graph = andres::graph::TriangleGraph<>;

        Graph graph(3);

        graph.insertEdge(0, 1);
        graph.insertEdge(0, 2);
        graph.insertEdge(1, 2);

        // fulfilled single edge
        {
            size_t const edgeIndex = 0;

            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = 3;
            edgeCosts[1] = -3;
            edgeCosts[2] = -1;

            std::vector<T> triangleCosts(graph.numberOfTriangles());
            triangleCosts[0] = -1;

            // tests
            test(computeLHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 3);
            test(computeRHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 2);
            test(edgeCut(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.size() == 1);
            test(cutEdges.find(edgeIndex) != cutEdges.end());
        }

        {
            size_t const edgeIndex = 0;

            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = 3;
            edgeCosts[1] = -2;
            edgeCosts[2] = -3;

            std::vector<T> triangleCosts(graph.numberOfTriangles());
            triangleCosts[0] = -1;

            // tests
            test(computeLHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 3);
            test(computeRHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 3);
            test(edgeCut(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.size() == 1);
            test(cutEdges.find(edgeIndex) != cutEdges.end());
        }

        // not fulfilled
        {
            size_t const edgeIndex = 0;

            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = 3;
            edgeCosts[1] = -1;
            edgeCosts[2] = -2;

            std::vector<T> triangleCosts(graph.numberOfTriangles());
            triangleCosts[0] = -4;

            // tests
            test(computeLHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 3);
            test(computeRHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 5);
            test(!edgeCut(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.empty());
        }
    }


    template<class T>
    void testTriangleTwoPositiveCostEdgeCosts() {
        using Graph = andres::graph::TriangleGraph<>;

        Graph graph(3);

        graph.insertEdge(0, 1);
        graph.insertEdge(0, 2);
        graph.insertEdge(1, 2);

        // fulfilled for edge 01
        {
            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = 3;
            edgeCosts[1] = -1;
            edgeCosts[2] = 1;

            std::vector<T> triangleCosts(graph.numberOfTriangles());
            triangleCosts[0] = -2;

            // tests
            test(computeLHSEdgeCut(graph, edgeCosts, triangleCosts, 0) == 3);
            test(computeRHSEdgeCut(graph, edgeCosts, triangleCosts, 0) == 2);
            test(edgeCut(graph, edgeCosts, triangleCosts, 0));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.size() == 1);
            test(cutEdges.find(0) != cutEdges.end());
        }

        // fulfilled for edge 12
        {
            size_t const edgeIndex = 2;

            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = 1;
            edgeCosts[1] = -1;
            edgeCosts[2] = 3;

            std::vector<T> triangleCosts(graph.numberOfTriangles());
            triangleCosts[0] = -2;

            // tests
            test(computeLHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 3);
            test(computeRHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 2);
            test(edgeCut(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.size() == 1);
            test(cutEdges.find(edgeIndex) != cutEdges.end());
        }

        // fulfilled for edge 01 and 12
        {
            size_t const edgeIndex01 = 0;
            size_t const edgeIndex12 = 2;

            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = 3;
            edgeCosts[1] = -1;
            edgeCosts[2] = 2;

            std::vector<T> triangleCosts(graph.numberOfTriangles());
            triangleCosts[0] = -2;

            // tests
            test(computeLHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex01) == 3);
            test(computeRHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex01) == 2);
            test(edgeCut(graph, edgeCosts, triangleCosts, edgeIndex01));

            test(computeLHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex12) == 2);
            test(computeRHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex12) == 2);
            test(edgeCut(graph, edgeCosts, triangleCosts, edgeIndex12));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.size() == 2);
            test(cutEdges.find(edgeIndex01) != cutEdges.end());
            test(cutEdges.find(edgeIndex12) != cutEdges.end());
        }

        // not fulfilled for any edge
        {
            size_t const edgeIndex01 = 0;
            size_t const edgeIndex12 = 2;

            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = 1;
            edgeCosts[1] = -1;
            edgeCosts[2] = 1;

            std::vector<T> triangleCosts(graph.numberOfTriangles());
            triangleCosts[0] = -2;

            // tests
            test(computeLHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex01) == 1);
            test(computeRHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex01) == 2);
            test(!edgeCut(graph, edgeCosts, triangleCosts, edgeIndex01));

            test(computeLHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex12) == 1);
            test(computeRHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex12) == 2);
            test(!edgeCut(graph, edgeCosts, triangleCosts, edgeIndex12));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.empty());
        }
    }

    template<class T>
    void testCompleteGraph(size_t numberOfElements) {

        using Graph = andres::graph::TriangleGraph<>;

        Graph graph(numberOfElements);

        for (size_t i = 0; i < numberOfElements; ++i) {
            for (size_t j = 0; j < i; ++j) {
                graph.insertEdge(i, j);
            }
        }

        std::vector<T> edgeCosts(graph.numberOfEdges(), -1);
        std::vector<T> triangleCosts(graph.numberOfTriangles(), -1);

        size_t const edgeIndex = graph.numberOfEdges() / 2;

        // fulfilled with equality
        {
            T rhs = static_cast<T>(numberOfElements - 2) +
                    static_cast<T>(numberOfElements - 1) * static_cast<T>(numberOfElements - 2) / 2;

            edgeCosts[edgeIndex] = static_cast<T>(numberOfElements - 2) +
                                   static_cast<T>(numberOfElements - 1) * static_cast<T>(numberOfElements - 2) / 2;

            test(computeRHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == rhs);
            test(computeLHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == rhs);

            test(edgeCut(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.size() == 1);
            test(cutEdges.find(edgeIndex) != cutEdges.end());
        }

        // fulfilled with without equality
        {
            T rhs = static_cast<T>(numberOfElements - 2) +
                    static_cast<T>(numberOfElements - 1) * static_cast<T>(numberOfElements - 2) / 2;

            edgeCosts[edgeIndex] = static_cast<T>(numberOfElements - 2) +
                                   static_cast<T>(numberOfElements - 1) * static_cast<T>(numberOfElements - 2) / 2 + 1;

            test(computeRHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == rhs);
            test(computeLHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == rhs + 1);

            test(edgeCut(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.size() == 1);
            test(cutEdges.find(edgeIndex) != cutEdges.end());
        }

        // not fulfilled
        {
            T rhs = static_cast<T>(numberOfElements - 2) +
                    static_cast<T>(numberOfElements - 1) * static_cast<T>(numberOfElements - 2) / 2;

            edgeCosts[edgeIndex] = static_cast<T>(numberOfElements - 2) +
                                   static_cast<T>(numberOfElements - 1) * static_cast<T>(numberOfElements - 2) / 2 - 1;

            test(computeRHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == rhs);
            test(computeLHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == rhs - 1);

            test(!edgeCut(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.empty());
        }

        // fulfilled no triangle costs; with equality
        {
            std::transform(triangleCosts.begin(), triangleCosts.end(), triangleCosts.begin(), [](T) { return 0; });

            T rhs = static_cast<T>(numberOfElements - 2);

            edgeCosts[edgeIndex] = static_cast<T>(numberOfElements - 2);

            test(computeRHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == rhs);
            test(computeLHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == rhs);

            test(edgeCut(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.size() == 1);
            test(cutEdges.find(edgeIndex) != cutEdges.end());
        }

        // fulfilled no triangle costs; without equality
        {
            std::transform(triangleCosts.begin(), triangleCosts.end(), triangleCosts.begin(), [](T) { return 0; });

            T rhs = static_cast<T>(numberOfElements - 2);

            edgeCosts[edgeIndex] = static_cast<T>(numberOfElements - 2) + 1;

            test(computeRHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == rhs);
            test(computeLHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == rhs + 1);

            test(edgeCut(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.size() == 1);
            test(cutEdges.find(edgeIndex) != cutEdges.end());
        }

        // fulfilled no triangle costs; without equality
        {
            std::transform(triangleCosts.begin(), triangleCosts.end(), triangleCosts.begin(), [](T) { return 0; });

            T rhs = static_cast<T>(numberOfElements - 2);

            edgeCosts[edgeIndex] = static_cast<T>(numberOfElements - 2) - 1;

            test(computeRHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == rhs);
            test(computeLHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == rhs - 1);

            test(!edgeCut(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.empty());
        }
    }

    template<class T>
    void
    testSparseGraph() {
        using Graph = andres::graph::TriangleGraph<>;

        Graph graph(6);

        graph.insertVertices(6);
        graph.insertEdge(0, 1);
        graph.insertEdge(0, 2);
        graph.insertEdge(1, 3);
        graph.insertEdge(2, 4);
        graph.insertEdge(3, 4);
        graph.insertEdge(3, 5);
        graph.insertEdge(4, 5);

        {
            // define edge weights
            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = -20;
            edgeCosts[1] = -15;
            edgeCosts[2] = 10;
            edgeCosts[3] = -5;
            edgeCosts[4] = -5;
            edgeCosts[5] = -8;
            edgeCosts[6] = -10;

            // define triangle costs
            std::vector<T> triangleCosts(graph.numberOfTriangles(), 10);

            size_t const edgeIndex = 2;

            test(computeLHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 10);
            test(computeRHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 5);
            test(edgeCut(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.size() == 1);
            test(cutEdges.find(edgeIndex) != cutEdges.end());
        }

        {
            // define edge weights
            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = -20;
            edgeCosts[1] = -15;
            edgeCosts[2] = 5;
            edgeCosts[3] = -5;
            edgeCosts[4] = -5;
            edgeCosts[5] = -8;
            edgeCosts[6] = -10;

            // define triangle costs
            std::vector<T> triangleCosts(graph.numberOfTriangles(), 10);

            size_t const edgeIndex = 2;

            test(computeLHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 5);
            test(computeRHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 5);
            test(edgeCut(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.size() == 1);
            test(cutEdges.find(edgeIndex) != cutEdges.end());
        }

        {
            // define edge weights
            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = -20;
            edgeCosts[1] = -15;
            edgeCosts[2] = 3;
            edgeCosts[3] = -5;
            edgeCosts[4] = -5;
            edgeCosts[5] = -8;
            edgeCosts[6] = -10;

            // define triangle costs
            std::vector<T> triangleCosts(graph.numberOfTriangles(), 10);

            size_t const edgeIndex = 2;

            test(computeLHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 3);
            test(computeRHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 5);
            test(!edgeCut(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.empty());
        }

        // test edgeIndex = 2 with triangle cost in cut
        {
            // define edge weights
            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = -20;
            edgeCosts[1] = -15;
            edgeCosts[2] = 3;
            edgeCosts[3] = -25;
            edgeCosts[4] = -5;
            edgeCosts[5] = -8;
            edgeCosts[6] = -10;

            // define triangle costs
            std::vector<T> triangleCosts(graph.numberOfTriangles(), 10);

            size_t const edgeIndex = 2;

            test(computeLHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 3);
            test(computeRHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 13);
            test(!edgeCut(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.empty());
        }

        // test edgeIndex = 2 with triangle cost in cut
        {
            // define edge weights
            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = -20;
            edgeCosts[1] = -15;
            edgeCosts[2] = 13;
            edgeCosts[3] = -25;
            edgeCosts[4] = -5;
            edgeCosts[5] = -8;
            edgeCosts[6] = -10;

            // define triangle costs
            std::vector<T> triangleCosts(graph.numberOfTriangles(), 10);

            size_t const edgeIndex = 2;

            test(computeLHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 13);
            test(computeRHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 13);
            test(edgeCut(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.size() == 1);
            test(cutEdges.find(edgeIndex) != cutEdges.end());
        }

        // test edgeIndex = 2 with triangle cost in cut
        {
            // define edge weights
            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = -20;
            edgeCosts[1] = -15;
            edgeCosts[2] = 13;
            edgeCosts[3] = -25;
            edgeCosts[4] = -5;
            edgeCosts[5] = -8;
            edgeCosts[6] = -10;

            // define triangle costs
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -1);

            size_t const edgeIndex = 2;

            test(computeLHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 13);
            test(computeRHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 14);
            test(!edgeCut(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.empty());
        }

        // test edgeIndex = 2 with triangle cost in cut
        {
            // define edge weights
            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = -20;
            edgeCosts[1] = -15;
            edgeCosts[2] = 14;
            edgeCosts[3] = -25;
            edgeCosts[4] = -5;
            edgeCosts[5] = -8;
            edgeCosts[6] = -10;

            // define triangle costs
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -1);

            size_t const edgeIndex = 2;

            test(computeLHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 14);
            test(computeRHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 14);
            test(edgeCut(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.size() == 1);
            test(cutEdges.find(edgeIndex) != cutEdges.end());
        }

        // test edgeIndex = 2 with triangle cost in cut
        {
            // define edge weights
            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = -20;
            edgeCosts[1] = -15;
            edgeCosts[2] = 14;
            edgeCosts[3] = -25;
            edgeCosts[4] = -5;
            edgeCosts[5] = -8;
            edgeCosts[6] = -10;

            // define triangle costs
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -3);

            size_t const edgeIndex = 2;

            test(computeLHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 14);
            test(computeRHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 15);
            test(!edgeCut(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(cutEdges.empty());
        }

        // test edgeIndex = 2 with triangle cost in cut
        {
            // define edge weights
            std::vector<T> edgeCosts(graph.numberOfEdges());
            edgeCosts[0] = -20;
            edgeCosts[1] = -15;
            edgeCosts[2] = 16;
            edgeCosts[3] = -25;
            edgeCosts[4] = -5;
            edgeCosts[5] = -8;
            edgeCosts[6] = -10;

            // define triangle costs
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -20);

            size_t const edgeIndex = 2;

            test(computeLHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 16);
            test(computeRHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 15);
            test(edgeCut(graph, edgeCosts, triangleCosts, edgeIndex));

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            edgeCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);
            test(cutEdges.size() == 1);
            test(cutEdges.find(edgeIndex) != cutEdges.end());
        }
    }

    template<class T>
    inline
    void testAllNegativeCosts(size_t numberOfElements) {
        using Graph = andres::graph::TriangleGraph<>;

        Graph graph(numberOfElements);

        for (size_t i = 0; i < numberOfElements; ++i) {
            for (size_t j = 0; j < i; ++j) {
                graph.insertEdge(i, j);
            }
        }

        std::vector<T> edgeCosts(graph.numberOfEdges(), +1);
        std::vector<T> triangleCosts(graph.numberOfTriangles(), +1);


        for (size_t edgeIndex = 0; edgeIndex < graph.numberOfEdges(); ++edgeIndex) {
            test(edgeCut(graph, edgeCosts, triangleCosts, edgeIndex));
            test(computeRHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 0);
            test(computeLHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex) == 1);
        }

        std::set<size_t> cutEdges;
        std::set<size_t> cutTriangles;

        edgeCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

        test(cutEdges.size() == graph.numberOfEdges());

        for (size_t edgeIndex = 0; edgeIndex < graph.numberOfEdges(); ++edgeIndex) {
            test(cutEdges.find(edgeIndex) != cutEdges.end());
        }
    }
}


int main(){ // NOLINT(*-exception-escape)
    testAllNegativeCosts<long>(50);
    testAllNegativeCosts<double>(50);
    testAllNegativeCosts<long>(51);
    testAllNegativeCosts<double>(51);

    testTriangleOnePositiveCostEdgeCost<long>();
    testTriangleOnePositiveCostEdgeCost<double>();

    testTriangleTwoPositiveCostEdgeCosts<long>();
    testTriangleTwoPositiveCostEdgeCosts<double>();

    testCompleteGraph<long>(20);
    testCompleteGraph<double>(20);
    testCompleteGraph<long>(25);
    testCompleteGraph<double>(25);

    testSparseGraph<long>();
    testSparseGraph<double>();

    return 0;
}