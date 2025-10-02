#pragma once
#ifndef PARTIAL_TRIANGLE_JOIN_HXX
#define PARTIAL_TRIANGLE_JOIN_HXX

#include "andres/graph/triangle-graph.hxx"
#include "helpers.hxx"

namespace partial {
    /// This function computes the left-hand side of Proposition 18, Eq. (9).
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param triangleIndex The index of the triangle whose left-hand side we want to compute.
    /// \param j Enumerates vertex index of triangle.
    /// \param positiveCostsSum Sum of all positive-cost edges and positive-cost triangles.
    /// \return Left-hand side of Proposition 18, Eq. (9).
    template<class T>
    inline
    T
    computeLHS(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts,
            size_t const triangleIndex,
            size_t const j,
            T const positiveCostsSum
    ) {
        assert(j < 3);

        size_t const u = graph.vertexOfTriangle(triangleIndex, j);
        size_t const v = graph.vertexOfTriangle(triangleIndex, (j + 1) % 3);
        size_t const w = graph.vertexOfTriangle(triangleIndex, (j + 2) % 3);

        auto uvEdge = graph.findEdge(u, v);
        auto uwEdge = graph.findEdge(u, w);
        auto vwEdge = graph.findEdge(v, w);

        if (!uvEdge.first || !uwEdge.first || !vwEdge.first)
            throw std::runtime_error("Error in triangle-join condition.");

        T value = 0;

        value += 2 * negativePart(triangleCosts[triangleIndex])
                 + 2 * negativePart(edgeCosts[uvEdge.second])
                 + 2 * negativePart(edgeCosts[uwEdge.second])
                 + negativePart(edgeCosts[vwEdge.second]);
        value -= positiveCostsSum;

        std::set<T> possibleValues{
                edgeCosts[uvEdge.second],
                edgeCosts[uwEdge.second],
                edgeCosts[vwEdge.second],
                0
        };

        value += *std::min_element(possibleValues.begin(), possibleValues.end());

        return value;
    }

    /// This function computes the sum of all positive-cost edges and positive-cost triangles.
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \return Sum of all positive-cost edges and positive-cost triangles.
    template<class T>
    inline
    T
    computeSumOfPositiveCosts(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts
    ) {
        T value = 0;
        for (size_t edgeIndex = 0; edgeIndex < graph.numberOfEdges(); ++edgeIndex) {
            if (edgeCosts[edgeIndex] > 0) {
                value += edgeCosts[edgeIndex];
            }
        }

        for (size_t triangleIndex = 0; triangleIndex < graph.numberOfTriangles(); ++triangleIndex) {
            if (triangleCosts[triangleIndex] > 0) {
                value += triangleCosts[triangleIndex];
            }
        }

        return value;
    }

    /// This function computes the right-hand side of Proposition 18, Eq. (9).
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param u First vertex of the triangle.
    /// \param v Second vertex of the triangle.
    /// \param w Third vertex of the triangle.
    /// \return Right-hand side of Proposition 18, Eq. (9).
    template<class T>
    inline
    T
    computeRHSTriangleJoin(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts,
            size_t const &u,
            size_t const &v,
            size_t const &w
    ) {
        NegativePartWrapper negativePartEdgeCosts(edgeCosts);
        NegativePartWrapper negativePartTriangleCosts(triangleCosts);

        return getMinimalSeparationCost<T>(
                graph,
                negativePartEdgeCosts,
                negativePartTriangleCosts,
                {u},
                {v, w}
        );
    }

    /// This function searches for triangles that fulfill Proposition 18.
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \return A pair whose first value indicates whether a 3-clique has been found that fulfills Proposition 18,
    /// and whose second value is the corresponding index of the 3-clique.
    template<class T>
    inline
    std::pair<bool, size_t>
    triangleJoinNext(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts
    ) {
        T positiveCostsSum = computeSumOfPositiveCosts(graph, edgeCosts, triangleCosts);

        for (size_t triangleIndex = 0; triangleIndex < graph.numberOfTriangles(); ++triangleIndex) {
            for (size_t j = 0; j < 3; ++j) {
                size_t u = graph.vertexOfTriangle(triangleIndex, j);
                size_t v = graph.vertexOfTriangle(triangleIndex, (j + 1) % 3);
                size_t w = graph.vertexOfTriangle(triangleIndex, (j + 2) % 3);

                T lhs = computeLHS(
                        graph,
                        edgeCosts,
                        triangleCosts,
                        triangleIndex,
                        j,
                        positiveCostsSum
                );

                T rhs = computeRHSTriangleJoin(graph, edgeCosts, triangleCosts, u, v, w);

                if (lhs >= rhs)
                    return {true, triangleIndex};
            }
        }

        return {false, 0};
    }

    /// This function applies a condition that joins elements of single 3-cliques (Proposition 18).
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    template<class T>
    inline
    void
    triangleJoin(
            andres::graph::TriangleGraph<> &graph,
            std::vector<T> &edgeCosts,
            std::vector<T> &triangleCosts,
            std::set<size_t> & /*unused*/,
            std::set<size_t> & /*unused*/) {

        std::pair<bool, size_t> next;

        while ((next = triangleJoinNext(graph, edgeCosts, triangleCosts)).first) {
            size_t const triangleIndex = next.second;

            size_t const u = graph.vertexOfTriangle(triangleIndex, 0);
            size_t const v = graph.vertexOfTriangle(triangleIndex, 1);
            size_t const w = graph.vertexOfTriangle(triangleIndex, 2);

            mergeVertices(graph, edgeCosts, triangleCosts, {u, v, w});
        }
    }
}


#endif //PARTIAL_TRIANGLE_JOIN_HXX
