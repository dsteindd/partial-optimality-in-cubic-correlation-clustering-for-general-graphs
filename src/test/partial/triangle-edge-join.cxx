#include "stdexcept"
#include "andres/partial/triangle-edge-join.hxx"

using namespace partial;

namespace {
    void
    test(bool condition) {
        if (!condition)
            throw std::logic_error("Error in 'triangle-edge-join' test.");
    }

    template<class T>
    void
    testCompleteGraph(size_t n) {
        using Graph = andres::graph::TriangleGraph<>;
        {
            Graph graph(n);
            for (size_t i = 0; i < n; ++i)
                for (size_t j = 0; j < i; ++j)
                    graph.insertEdge(i, j);

            std::vector<T> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -1);

            auto edge12 = graph.findEdge(1, 2);
            auto edge13 = graph.findEdge(1, 3);
            auto edge23 = graph.findEdge(2, 3);
            auto triangle123 = graph.findTriangle(1, 2, 3);

            T rhs1 = static_cast<T>(n * (n - 1)) / 2;
            T rhs2 = -static_cast<T>((n - 3) * (n - 2)) * 3 / 2;
            T lhs12 = 2 * (n - 3) + 6;
            T lhs3 = -4;

            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 1, 2, 3) == rhs1);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 2, 1, 3) == rhs1);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 3, 2, 1) == rhs1);
            test(computeLastRHS(graph, edgeCosts, triangleCosts, triangle123.second, 1, 2, 3, edge12.second,
                                edge13.second,
                                edge23.second) == rhs2);
            test(computeLHS12(graph, edgeCosts, triangleCosts, edge12.second, edge13.second) == lhs12);
            test(computeLastLHS(graph, edgeCosts, triangleCosts, triangle123.second, edge12.second, edge13.second,
                                edge23.second) == lhs3);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            triangleEdgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == n);
            test(graph.numberOfEdges() == n * (n - 1) / 2);
            test(graph.numberOfTriangles() == n * (n - 1) * (n - 2) / 6);
        }

        {
            Graph graph(n);
            for (size_t i = 0; i < n; ++i)
                for (size_t j = 0; j < i; ++j)
                    graph.insertEdge(i, j);

            std::vector<T> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -1);

            auto edge12 = graph.findEdge(1, 2);
            auto edge13 = graph.findEdge(1, 3);
            auto edge23 = graph.findEdge(2, 3);
            auto triangle123 = graph.findTriangle(1, 2, 3);

            T delta = std::max(static_cast<T>(n * (n - 5)) / 6 + 1, static_cast<T>((n - 2) * (n - 3)) * 3 / 8) - 1;
            edgeCosts[edge12.second] = -delta;
            edgeCosts[edge13.second] = -delta;
            edgeCosts[edge23.second] = -delta;
            triangleCosts[triangle123.second] = -delta;

            T rhs1 = static_cast<T>(n * (n - 1)) / 2 - 3 + 3 * delta;
            T rhs2 = -static_cast<T>((n - 3) * (n - 2)) * 3 / 2;
            T lhs12 = 6 * delta + 2 * (n - 3);
            T lhs3 = -4 * delta;

            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 1, 2, 3) == rhs1);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 2, 1, 3) == rhs1);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 3, 2, 1) == rhs1);
            test(computeLastRHS(graph, edgeCosts, triangleCosts, triangle123.second, 1, 2, 3, edge12.second,
                                edge13.second,
                                edge23.second) == rhs2);
            test(computeLHS12(graph, edgeCosts, triangleCosts, edge12.second, edge13.second) == lhs12);
            test(computeLastLHS(graph, edgeCosts, triangleCosts, triangle123.second, edge12.second, edge13.second,
                                edge23.second) == lhs3);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            triangleEdgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == n);
            test(graph.numberOfEdges() == n * (n - 1) / 2);
            test(graph.numberOfTriangles() == n * (n - 1) * (n - 2) / 6);
        }

        {
            Graph graph(n);
            for (size_t i = 0; i < n; ++i)
                for (size_t j = 0; j < i; ++j)
                    graph.insertEdge(i, j);

            std::vector<T> edgeCosts(graph.numberOfEdges(), -1);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -1);

            auto edge12 = graph.findEdge(1, 2);
            auto edge13 = graph.findEdge(1, 3);
            auto edge23 = graph.findEdge(2, 3);
            auto triangle123 = graph.findTriangle(1, 2, 3);

            T delta = std::max(static_cast<T>(n * (n - 5)) / 6 + 1, static_cast<T>((n - 2) * (n - 3)) * 3 / 8) + 1;
            edgeCosts[edge12.second] = -delta;
            edgeCosts[edge13.second] = -delta;
            edgeCosts[edge23.second] = -delta;
            triangleCosts[triangle123.second] = -delta;

            T rhs1 = static_cast<T>(n * (n - 1)) / 2 - 3 + 3 * delta;
            T rhs2 = -static_cast<T>((n - 3) * (n - 2)) * 3 / 2;
            T lhs12 = 6 * delta + 2 * (n - 3);
            T lhs3 = -4 * delta;

            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 1, 2, 3) == rhs1);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 2, 1, 3) == rhs1);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 3, 2, 1) == rhs1);
            test(computeLastRHS(graph, edgeCosts, triangleCosts, triangle123.second, 1, 2, 3, edge12.second,
                                edge13.second,
                                edge23.second) == rhs2);
            test(computeLHS12(graph, edgeCosts, triangleCosts, edge12.second, edge13.second) == lhs12);
            test(computeLastLHS(graph, edgeCosts, triangleCosts, triangle123.second, edge12.second, edge13.second,
                                edge23.second) == lhs3);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            triangleEdgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == n - 1);
            test(graph.numberOfEdges() == (n - 1) * (n - 2) / 2);
            test(graph.numberOfTriangles() == (n - 1) * (n - 2) * (n - 3) / 6);
        }
    }

    template<class T>
    inline
    void
    testSparseGraphs() {
        using Graph = andres::graph::TriangleGraph<>;

        {
            Graph graph(6);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);
            graph.insertEdge(1, 4);
            graph.insertEdge(2, 4);
            graph.insertEdge(2, 3);
            graph.insertEdge(3, 4);
            graph.insertEdge(3, 5);
            graph.insertEdge(4, 5);

            std::vector<T> edgeCosts(graph.numberOfEdges(), +2);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), +3);

            auto edge23 = graph.findEdge(2, 3);
            auto edge24 = graph.findEdge(2, 4);
            auto edge34 = graph.findEdge(3, 4);
            auto triangle = graph.findTriangle(2, 3, 4);

            edgeCosts[edge23.second] = +1;
            edgeCosts[edge24.second] = -18;
            edgeCosts[edge34.second] = +1;
            triangleCosts[triangle.second] = +1;

            test(computeLHS12(graph, edgeCosts, triangleCosts, edge23.second, edge24.second) == 36);
            test(computeLHS12(graph, edgeCosts, triangleCosts, edge24.second, edge34.second) == 36);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 2, 3, 4) == 25);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 4, 2, 3) == 30);
            test(computeLastRHS(graph, edgeCosts, triangleCosts, triangle.second, 2, 3, 4, edge23.second, edge24.second,
                                edge34.second) == 0);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            // fulfilled for ik
            triangleEdgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 5);
            test(graph.numberOfEdges() == 6);
            test(graph.numberOfTriangles() == 2);

            test(edgeCosts[graph.findEdge(0, 2).second] == 2);
            test(edgeCosts[graph.findEdge(1, 2).second] == +7);
            test(edgeCosts[graph.findEdge(0, 1).second] == +2);
            test(edgeCosts[graph.findEdge(2, 3).second] == +3);
            test(edgeCosts[graph.findEdge(2, 4).second] == 2);
            test(edgeCosts[graph.findEdge(3, 4).second] == +2);
            test(triangleCosts[graph.findTriangle(0, 1, 2).second] == +3);
            test(triangleCosts[graph.findTriangle(2, 3, 4).second] == +3);
        }
        {
            Graph graph(6);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);
            graph.insertEdge(1, 4);
            graph.insertEdge(2, 4);
            graph.insertEdge(2, 3);
            graph.insertEdge(3, 4);
            graph.insertEdge(3, 5);
            graph.insertEdge(4, 5);

            std::vector<T> edgeCosts(graph.numberOfEdges(), +2);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), +3);

            auto edge23 = graph.findEdge(2, 3);
            auto edge24 = graph.findEdge(2, 4);
            auto edge34 = graph.findEdge(3, 4);
            auto triangle = graph.findTriangle(2, 3, 4);


            edgeCosts[edge23.second] = +1;
            edgeCosts[edge24.second] = -12;
            edgeCosts[edge34.second] = +1;
            triangleCosts[triangle.second] = +1;

            test(computeLHS12(graph, edgeCosts, triangleCosts, edge23.second, edge24.second) == 24);
            test(computeLHS12(graph, edgeCosts, triangleCosts, edge24.second, edge34.second) == 24);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 2, 3, 4) == 19);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 4, 2, 3) == 24);
            test(computeLastRHS(graph, edgeCosts, triangleCosts, triangle.second, 2, 3, 4, edge23.second, edge24.second,
                                edge34.second) == 0);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;
            // fulfilled for ik
            triangleEdgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 5);
            test(graph.numberOfEdges() == 6);
            test(graph.numberOfTriangles() == 2);

            test(edgeCosts[graph.findEdge(0, 2).second] == 2);
            test(edgeCosts[graph.findEdge(1, 2).second] == +7);
            test(edgeCosts[graph.findEdge(0, 1).second] == +2);
            test(edgeCosts[graph.findEdge(2, 3).second] == +3);
            test(edgeCosts[graph.findEdge(2, 4).second] == 2);
            test(edgeCosts[graph.findEdge(3, 4).second] == +2);
            test(triangleCosts[graph.findTriangle(0, 1, 2).second] == +3);
            test(triangleCosts[graph.findTriangle(2, 3, 4).second] == +3);
        }
        {
            Graph graph(6);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);
            graph.insertEdge(1, 4);
            graph.insertEdge(2, 4);
            graph.insertEdge(2, 3);
            graph.insertEdge(3, 4);
            graph.insertEdge(3, 5);
            graph.insertEdge(4, 5);

            std::vector<T> edgeCosts(graph.numberOfEdges(), +2);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), +3);

            auto edge23 = graph.findEdge(2, 3);
            auto edge24 = graph.findEdge(2, 4);
            auto edge34 = graph.findEdge(3, 4);
            auto triangle = graph.findTriangle(2, 3, 4);


            edgeCosts[edge23.second] = +1;
            edgeCosts[edge24.second] = -11;
            edgeCosts[edge34.second] = +1;
            triangleCosts[triangle.second] = +1;

            test(computeLHS12(graph, edgeCosts, triangleCosts, edge23.second, edge24.second) == 22);
            test(computeLHS12(graph, edgeCosts, triangleCosts, edge24.second, edge34.second) == 22);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 2, 3, 4) == 18);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 4, 2, 3) == 23);
            test(computeLastRHS(graph, edgeCosts, triangleCosts, triangle.second, 2, 3, 4, edge23.second, edge24.second,
                                edge34.second) == 0);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;
            // fulfilled for ik
            triangleEdgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 6);
        }
        {
            Graph graph(6);
            graph.insertEdge(0, 1);
            graph.insertEdge(0, 2);
            graph.insertEdge(1, 2);
            graph.insertEdge(1, 4);
            graph.insertEdge(2, 4);
            graph.insertEdge(2, 3);
            graph.insertEdge(3, 4);
            graph.insertEdge(3, 5);
            graph.insertEdge(4, 5);

            std::vector<T> edgeCosts(graph.numberOfEdges(), -2);
            std::vector<T> triangleCosts(graph.numberOfTriangles(), -3);

            auto edge23 = graph.findEdge(2, 3);
            auto edge24 = graph.findEdge(2, 4);
            auto edge34 = graph.findEdge(3, 4);
            auto triangle = graph.findTriangle(2, 3, 4);

            edgeCosts[edge24.second] = -5;

            test(computeLHS12(graph, edgeCosts, triangleCosts, edge23.second, edge24.second) == 23);
            test(computeLHS12(graph, edgeCosts, triangleCosts, edge24.second, edge34.second) == 26);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 2, 3, 4) == 15);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 4, 2, 3) == 20);
            test(computeLastRHS(graph, edgeCosts, triangleCosts, triangle.second, 2, 3, 4, edge23.second, edge24.second,
                                edge34.second) == -13);
            test(computeLastLHS(graph, edgeCosts, triangleCosts, triangle.second, edge23.second, edge24.second,
                                edge34.second) == -12);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;
            // fulfilled for ik
            triangleEdgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

            test(graph.numberOfVertices() == 6);
        }
    }


    template<class T>
    void
    testTriangle() {
        using Graph = andres::graph::TriangleGraph<>;

        {
            Graph graph(3);
            graph.insertEdge(0, 1);
            graph.insertEdge(1, 2);
            graph.insertEdge(0, 2);

            std::vector<T> edgeCosts(3);
            std::vector<T> triangleCosts(1);

            edgeCosts[0] = 2;
            edgeCosts[1] = 2;
            edgeCosts[2] = 2;
            triangleCosts[0] = -10;

            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 0, 1, 2) == 14);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 1, 0, 2) == 14);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 2, 1, 0) == 14);
            test(computeLHS12(graph, edgeCosts, triangleCosts, 0, 1) == 20);
            test(computeLHS12(graph, edgeCosts, triangleCosts, 0, 2) == 20);
            test(computeLHS12(graph, edgeCosts, triangleCosts, 1, 2) == 20);
            test(computeLastLHS(graph, edgeCosts, triangleCosts, 0, 0, 1, 2) == -4);
            test(computeLastRHS(graph, edgeCosts, triangleCosts, 0, 0, 1, 2, 0, 1, 2) == 0);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            triangleEdgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);
            test(graph.numberOfVertices() == 2);
            test(graph.numberOfEdges() == 1);
            test(graph.numberOfTriangles() == 0);
            test(edgeCosts[0] == -6);
        }

        {
            Graph graph(3);
            graph.insertEdge(0, 1);
            graph.insertEdge(1, 2);
            graph.insertEdge(0, 2);

            std::vector<T> edgeCosts(3);
            std::vector<T> triangleCosts(1);

            edgeCosts[0] = 2;
            edgeCosts[1] = 2;
            edgeCosts[2] = 2;
            triangleCosts[0] = -5;

            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 0, 1, 2) == 9);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 1, 0, 2) == 9);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 2, 1, 0) == 9);
            test(computeLHS12(graph, edgeCosts, triangleCosts, 0, 1) == 10);
            test(computeLHS12(graph, edgeCosts, triangleCosts, 0, 2) == 10);
            test(computeLHS12(graph, edgeCosts, triangleCosts, 1, 2) == 10);
            test(computeLastLHS(graph, edgeCosts, triangleCosts, 0, 0, 1, 2) == 1);
            test(computeLastRHS(graph, edgeCosts, triangleCosts, 0, 0, 1, 2, 0, 1, 2) == 0);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            triangleEdgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);
            test(graph.numberOfVertices() == 3);
            test(graph.numberOfEdges() == 3);
            test(graph.numberOfTriangles() == 1);
        }

        {
            Graph graph(3);
            graph.insertEdge(0, 1);
            graph.insertEdge(1, 2);
            graph.insertEdge(0, 2);

            std::vector<T> edgeCosts(3);
            std::vector<T> triangleCosts(1);

            edgeCosts[0] = -5;
            edgeCosts[1] = 2;
            edgeCosts[2] = 2;
            triangleCosts[0] = 2;

            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 0, 1, 2) == 9);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 1, 0, 2) == 9);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 2, 1, 0) == 6);
            test(computeLHS12(graph, edgeCosts, triangleCosts, 0, 1) == 10);
            test(computeLHS12(graph, edgeCosts, triangleCosts, 0, 2) == 10);
            test(computeLHS12(graph, edgeCosts, triangleCosts, 1, 2) == 0);
            test(computeLastLHS(graph, edgeCosts, triangleCosts, 0, 0, 1, 2) == +1);
            test(computeLastRHS(graph, edgeCosts, triangleCosts, 0, 0, 1, 2, 0, 1, 2) == 0);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            triangleEdgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);
            test(graph.numberOfVertices() == 3);
            test(graph.numberOfEdges() == 3);
            test(graph.numberOfTriangles() == 1);
        }

        {
            Graph graph(3);
            graph.insertEdge(0, 1);
            graph.insertEdge(1, 2);
            graph.insertEdge(0, 2);

            std::vector<T> edgeCosts(3);
            std::vector<T> triangleCosts(1);

            edgeCosts[0] = -7;
            edgeCosts[1] = 2;
            edgeCosts[2] = 2;
            triangleCosts[0] = 2;

            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 0, 1, 2) == 11);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 1, 0, 2) == 11);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 2, 1, 0) == 6);
            test(computeLHS12(graph, edgeCosts, triangleCosts, 0, 1) == 14);
            test(computeLHS12(graph, edgeCosts, triangleCosts, 0, 2) == 14);
            test(computeLHS12(graph, edgeCosts, triangleCosts, 1, 2) == 0);
            test(computeLastLHS(graph, edgeCosts, triangleCosts, 0, 0, 1, 2) == -1);
            test(computeLastRHS(graph, edgeCosts, triangleCosts, 0, 0, 1, 2, 0, 1, 2) == 0);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            triangleEdgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);
            test(graph.numberOfVertices() == 2);
            test(graph.numberOfEdges() == 1);
            test(graph.numberOfTriangles() == 0);
            test(edgeCosts[0] == 6);
        }

        {
            Graph graph(3);
            graph.insertEdge(0, 1);
            graph.insertEdge(1, 2);
            graph.insertEdge(0, 2);

            std::vector<T> edgeCosts(3);
            std::vector<T> triangleCosts(1);

            edgeCosts[0] = -3;
            edgeCosts[1] = 4;
            edgeCosts[2] = 4;
            triangleCosts[0] = -2;

            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 0, 1, 2) == 9);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 1, 0, 2) == 9);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 2, 1, 0) == 10);
            test(computeLHS12(graph, edgeCosts, triangleCosts, 0, 1) == 10);
            test(computeLHS12(graph, edgeCosts, triangleCosts, 0, 2) == 10);
            test(computeLHS12(graph, edgeCosts, triangleCosts, 1, 2) == 4);
            test(computeLastLHS(graph, edgeCosts, triangleCosts, 0, 0, 1, 2) == 3);
            test(computeLastRHS(graph, edgeCosts, triangleCosts, 0, 0, 1, 2, 0, 1, 2) == 0);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            triangleEdgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);
            test(graph.numberOfVertices() == 3);
            test(graph.numberOfEdges() == 3);
            test(graph.numberOfTriangles() == 1);
        }

        {
            Graph graph(3);
            graph.insertEdge(0, 1);
            graph.insertEdge(1, 2);
            graph.insertEdge(0, 2);

            std::vector<T> edgeCosts(3);
            std::vector<T> triangleCosts(1);

            edgeCosts[0] = -7;
            edgeCosts[1] = 4;
            edgeCosts[2] = 4;
            triangleCosts[0] = -2;

            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 0, 1, 2) == 13);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 1, 0, 2) == 13);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 2, 1, 0) == 10);
            test(computeLHS12(graph, edgeCosts, triangleCosts, 0, 1) == 18);
            test(computeLHS12(graph, edgeCosts, triangleCosts, 0, 2) == 18);
            test(computeLHS12(graph, edgeCosts, triangleCosts, 1, 2) == 4);
            test(computeLastLHS(graph, edgeCosts, triangleCosts, 0, 0, 1, 2) == -1);
            test(computeLastRHS(graph, edgeCosts, triangleCosts, 0, 0, 1, 2, 0, 1, 2) == 0);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            triangleEdgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);
            test(graph.numberOfVertices() == 2);
            test(graph.numberOfEdges() == 1);
            test(graph.numberOfTriangles() == 0);
            test(edgeCosts[0] == 6);
        }

        {
            Graph graph(3);
            graph.insertEdge(0, 1);
            graph.insertEdge(1, 2);
            graph.insertEdge(0, 2);

            std::vector<T> edgeCosts(3);
            std::vector<T> triangleCosts(1);

            edgeCosts[0] = 6;
            edgeCosts[1] = -2;
            edgeCosts[2] = -2;
            triangleCosts[0] = -3;

            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 0, 1, 2) == 11);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 1, 0, 2) == 11);
            test(computeFirstAndSecondRHS(graph, edgeCosts, triangleCosts, 2, 1, 0) == 7);
            test(computeLHS12(graph, edgeCosts, triangleCosts, 0, 1) == 10);
            test(computeLHS12(graph, edgeCosts, triangleCosts, 0, 2) == 10);
            test(computeLHS12(graph, edgeCosts, triangleCosts, 1, 2) == 14);
            test(computeLastLHS(graph, edgeCosts, triangleCosts, 0, 0, 1, 2) == -1);
            test(computeLastRHS(graph, edgeCosts, triangleCosts, 0, 0, 1, 2, 0, 1, 2) == 0);

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            triangleEdgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);
            test(graph.numberOfVertices() == 3);
            test(graph.numberOfEdges() == 3);
            test(graph.numberOfTriangles() == 1);
        }
    }
}

int main(){ // NOLINT(*-exception-escape)
    testCompleteGraph<double>(10);
    testCompleteGraph<long>(10);
    testCompleteGraph<double>(15);
    testCompleteGraph<long>(15);
    testCompleteGraph<double>(20);
    testCompleteGraph<long>(20);

    testSparseGraphs<double>();
    testSparseGraphs<long>();
    testTriangle<double>();
    testTriangle<long>();

    return 0;
}