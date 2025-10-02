#pragma once
#ifndef PARTIAL_TRIANGLE_CUT_HXX
#define PARTIAL_TRIANGLE_CUT_HXX

#include "andres/graph/triangle-graph.hxx"
#include "helpers.hxx"

namespace partial {
    /// This function computes the left-hand side of a condition that cuts single 3-clique (Proposition 15, Eq. (7)).
    /// \tparam T Cost type.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param triangleIndex The index of the triangle to be tested.
    /// \param uvEdge First edge in triangle.
    /// \param uwEdge Second edge in triangle.
    /// \return Left-hand side value of Proposition 15, Eq. (7), is fulfilled, false otherwise
    template<class T>
    inline
    T
    computeLHSTriangleCut(
            andres::graph::TriangleGraph<> const & /*unused*/,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts,
            size_t const &triangleIndex,
            size_t const &uvEdge,
            size_t const &uwEdge
    ) {
        return positivePart(triangleCosts[triangleIndex]) + positivePart(edgeCosts[uvEdge]) +
               positivePart(edgeCosts[uwEdge]);
    }

    /// This function computes the right-hand side of a condition that cuts single 3-clique (Proposition 15, Eq. (7)).
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param u First vertex of triangle.
    /// \param v Second vertex of triangle.
    /// \param w Third vertex of triangle.
    /// \return Right-hand side value of Proposition 15, Eq. (7), is fulfilled, false otherwise
    template<class T>
    inline
    T
    computeRHSTriangleCut(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts,
            size_t const &u,
            size_t const &v,
            size_t const &w
    ) {
        NegativePartWrapper negativePartEdgeCost(edgeCosts);
        NegativePartWrapper negativePartTriangleCost(triangleCosts);

        return getMinimalSeparationCost<T>(
                graph,
                negativePartEdgeCost,
                negativePartTriangleCost,
                {u},
                {v, w}
        );
    }

    /// This function tests a condition that cuts single 3-cliques (Proposition 15).
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param triangleIndex The triangle to test whether Proposition 15 is fulfilled.
    /// \param j Number of vertex in triangle with index 'triangleIndex'
    /// \return true if Proposition 15 is fulfilled, false otherwise
    template<class T>
    inline
    bool
    triangleCut(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts,
            size_t triangleIndex,
            size_t j
    ) {
        size_t u = graph.vertexOfTriangle(triangleIndex, j);
        size_t v = graph.vertexOfTriangle(triangleIndex, (j + 1) % 3);
        size_t w = graph.vertexOfTriangle(triangleIndex, (j + 2) % 3);

        auto uvEdge = graph.findEdge(u, v);
        auto uwEdge = graph.findEdge(u, w);

        if (!uvEdge.first || !uwEdge.first)
            throw std::logic_error("Some edge has not been found in 'triangle-cut' condition.");

        T lhs = computeLHSTriangleCut(graph, edgeCosts, triangleCosts, triangleIndex, uvEdge.second, uwEdge.second);
        if (lhs < 0)
            return false;

        T rhs = computeRHSTriangleCut(graph, edgeCosts, triangleCosts, u, v, w);

        return lhs >= rhs;
    }

    /// This function tests a condition that cuts single 3-cliques (Proposition 15).
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param triangleIndex The triangle to test whether Proposition 15 is fulfilled.
    /// \return true if Proposition 15 is fulfilled, false otherwise
    template<class T>
    inline
    bool
    triangleCut(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts,
            size_t triangleIndex
    ) {
        for (size_t j = 0; j < 3; ++j) {
            if (triangleCut(graph, edgeCosts, triangleCosts, triangleIndex, j)) {
                return true;
            }
        }
        return false;
    }

    /// This function applies a condition that cuts single 3-cliques (Proposition 15).
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param cutEdges Set of cut edge indices.
    /// \param cutTriangles Set of cut triangle indices.
    template<class T>
    inline
    void
    triangleCut(
            andres::graph::TriangleGraph<> &graph,
            std::vector<T> &edgeCosts,
            std::vector<T> &triangleCosts,
            std::set<size_t> & /*cutEdges*/,
            std::set<size_t> &cutTriangles
    ) {
        // check for every edge
        for (size_t triangleIndex = 0; triangleIndex < graph.numberOfTriangles(); ++triangleIndex) {
            if (triangleCut(graph, edgeCosts, triangleCosts, triangleIndex)) {
                cutTriangles.insert(triangleIndex);
            }
        }
    }
}

#endif //PARTIAL_TRIANGLE_CUT_HXX
