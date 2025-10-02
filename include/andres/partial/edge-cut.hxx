#pragma once
#ifndef PARTIAL_EDGE_CUT_HXX
#define PARTIAL_EDGE_CUT_HXX

#include "helpers.hxx"

namespace partial {
    /// This function computes the left-hand side of a condition that cuts a single edge (Proposition 14, Eq. (6)).
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param edgeIndex The index of the edge to be tested
    /// \return The left-hand side value of Eq. (6)
    template<class T>
    inline
    T
    computeLHSEdgeCut(
            andres::graph::TriangleGraph<> const & /*unused*/,
            std::vector<T> const &edgeCosts,
            std::vector<T> const & /*unused*/,
            size_t edgeIndex
    ) {
        return positivePart(edgeCosts[edgeIndex]);
    }


    /// This function computes the right-hand side of a condition that cuts a single edge (Proposition 14, Eq. (6)).
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param edgeIndex The index of the edge to be tested
    /// \return The right-hand side value of Eq. (6)
    template<class T>
    inline
    T
    computeRHSEdgeCut(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts,
            size_t edgeIndex
    ) {
        NegativePartWrapper negativePartEdgeCost(edgeCosts);
        NegativePartWrapper negativePartTriangleCost(triangleCosts);

        size_t u = graph.vertexOfEdge(edgeIndex, 0);
        size_t v = graph.vertexOfEdge(edgeIndex, 1);

        return getMinimalSeparationCost<T>(
                graph,
                negativePartEdgeCost,
                negativePartTriangleCost,
                {u},
                {v}
        );
    }

    /// This function tests a condition that cuts a single edge (Proposition 14).
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param edgeIndex The index of the edge to be tested
    /// \return true if edge 'edgeIndex' fulfills the condition, false otherwise
    template<class T>
    inline
    bool
    edgeCut(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts,
            size_t edgeIndex
    ) {
        T lhs = computeLHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex);
        T rhs = computeRHSEdgeCut(graph, edgeCosts, triangleCosts, edgeIndex);

        return lhs >= rhs;
    }

    /// This function applies a condition that cuts single edges (Proposition 14).
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param cutEdges Set of cut edge indices.
    /// \param cutTriangles Set of cut triangle indices.
    template<class T>
    inline
    void
    edgeCut(
            andres::graph::TriangleGraph<> &graph,
            std::vector<T> &edgeCosts,
            std::vector<T> &triangleCosts,
            std::set<size_t> &cutEdges,
            std::set<size_t> & /*unused*/
    ) {
        // check for every edge
        for (size_t edgeIndex = 0; edgeIndex < graph.numberOfEdges(); ++edgeIndex) {
            if (edgeCut(graph, edgeCosts, triangleCosts, edgeIndex)) {
                cutEdges.insert(edgeIndex);
            }
        }
    }
}

#endif //PARTIAL_EDGE_CUT_HXX
