#pragma once
#ifndef PARTIAL_EDGE_SUBGRAPH_HXX
#define PARTIAL_EDGE_SUBGRAPH_HXX

#include "andres/graph/triangle-graph.hxx"
#include "helpers.hxx"

namespace partial {
    /// This function computes the left-hand side for a condition that joins a single edge and for a specific edge
    /// (Corollary 22).
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param edgeIndex The index of the edge for which to compute the left-hand side of Corollary 22.
    /// \return The value of the left-hand side of Corollary 22
    template<class T>
    inline
    T
    computeLHSEdgeSubgraph(
            andres::graph::TriangleGraph<> const & /*unused*/,
            std::vector<T> const &edgeCosts,
            std::vector<T> const & /*unused*/,
            size_t const &edgeIndex
    ) {
        return edgeCosts[edgeIndex];
    }

    /// This function computes the right-hand side for a condition that joins a single edge and for a specific edge
    /// (Corollary 22).
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param edgeIndex The index of the edge for which to compute the right-hand side of Corollary 22.
    /// \return The value of the right-hand side of Corollary 22
    template<class T>
    inline
    T
    computeRHSEdgeSubgraph(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts,
            size_t const &edgeIndex
    ) {
        size_t u = graph.vertexOfEdge(edgeIndex, 0);
        size_t v = graph.vertexOfEdge(edgeIndex, 1);

        OnlyNegativeCostsWrapper negativeEdgeCosts(edgeCosts);
        OnlyNegativeCostsWrapper negativeTriangleCosts(triangleCosts);

        T rhs = computeDeltaSubsetEdgeTriangleSum<T>(graph, negativeEdgeCosts, negativeTriangleCosts, {u, v});

        return rhs;
    }

    /// This function tests a condition that joins a single edge and for a specific edge (Corollary 22).
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param edgeIndex The index of the edge to test Corollary 22 for.
    /// \return true if this edge fulfills Corollary 22, and otherwise false
    template<class T>
    inline
    bool
    edgeSubgraph(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts,
            size_t edgeIndex
    ) {
        if (edgeCosts[edgeIndex] > 0)
            return false;

        T lhs = computeLHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex);
        T rhs = computeRHSEdgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex);

        return static_cast<bool>(lhs <= rhs);
    }

    /// This function iterates over all edges and tests whether a condition that joins a single edge is fulfilled
    /// (Corollary 22).
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \return A pair whose first element is a boolean indicating whether an edge has been found and whose second
    /// element is the corresponding edgeIndex of the edge to be joined.
    template<class T>
    inline
    std::pair<bool, size_t>
    edgeSubgraphNext(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts
    ) {
        for (size_t edgeIndex = 0; edgeIndex < graph.numberOfEdges(); ++edgeIndex) {
            if (edgeSubgraph(graph, edgeCosts, triangleCosts, edgeIndex))
                return {true, edgeIndex};
        }
        return {false, 0};
    }

    /// This function applies a condition that joins single edges (Corollary 22).
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param cutEdges Set of cut edge indices.
    /// \param cutTriangles Set of cut triangle indices.
    template<class T>
    inline
    void
    edgeSubgraph(
            andres::graph::TriangleGraph<> &graph,
            std::vector<T> &edgeCosts,
            std::vector<T> &triangleCosts,
            std::set<size_t> & /*cutEdges*/,
            std::set<size_t> & /*cutTriangles*/
    ) {

        std::pair<bool, size_t> foundEdge;

        // check for every edge
        while ((foundEdge = edgeSubgraphNext(graph, edgeCosts, triangleCosts)).first) {
            size_t const edgeIndex = foundEdge.second;
            size_t const u = graph.vertexOfEdge(edgeIndex, 0);
            size_t const v = graph.vertexOfEdge(edgeIndex, 1);

            mergeEdge(graph, edgeCosts, triangleCosts, u, v);
        }
    }
}

#endif //PARTIAL_EDGE_SUBGRAPH_HXX
