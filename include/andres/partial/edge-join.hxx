#pragma once
#ifndef PARTIAL_EDGE_JOIN_HXX
#define PARTIAL_EDGE_JOIN_HXX

#include "andres/graph/triangle-graph.hxx"
#include "helpers.hxx"

namespace partial {
    /// This function computes the left-hand side for a condition that joins a single edge and for a specific edge
    /// (Proposition 17, Eq. (8)).
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param edgeIndex The index of the edge for which to compute the left-hand side of Eq. (8).
    /// \return The value of the left-hand side of Eq. (8)
    template<class T>
    inline
    T
    computeLHSEdgeJoin(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts,
            size_t const &edgeIndex
    ) {
        T lhs = 0;
        lhs += 2 * negativePart(edgeCosts[edgeIndex]);

        for (size_t j = 0; j < graph.numberOfEdgeTriangles(edgeIndex); ++j) {
            size_t triangleIndex = graph.triangleOfEdge(edgeIndex, j);

            lhs += negativePart(triangleCosts[triangleIndex]);
        }

        return lhs;
    }

    /// This function computes the right-hand side for a condition that joins a single edge and for a specific edge
    /// (Proposition 17, Eq. (8)).
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param edgeIndex The index of the edge for which to compute the right-hand side of Eq. (8).
    /// \return The value of the right-hand side of Eq. (8)
    template<class T>
    inline
    T
    computeRHSEdgeJoin(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts,
            size_t const &edgeIndex
    ) {
        auto u = graph.vertexOfEdge(edgeIndex, 0);
        auto v = graph.vertexOfEdge(edgeIndex, 1);

        AbsoluteValueWrapper absoluteEdgeCosts(edgeCosts);
        AbsoluteValueWrapper absoluteTriangleCosts(triangleCosts);

        T rhs = getMinimalSeparationCost<T>(
                graph,
                absoluteEdgeCosts,
                absoluteTriangleCosts,
                {u},
                {v}
        );

        return rhs;
    }

    /// This function tests a condition that joins a single edge and for a specific edge (Proposition 17, Eq. (8)).
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param edgeIndex The index of the edge to test Proposition 17 for.
    /// \return true if this edge fulfills Proposition 17, and otherwise false
    template<class T>
    inline
    bool
    edgeJoin(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts,
            size_t edgeIndex
    ) {
        T lhs = computeLHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex);
        T rhs = computeRHSEdgeJoin(graph, edgeCosts, triangleCosts, edgeIndex);

        return lhs >= rhs;
    }


    /// This function iterates over all edges and tests whether a condition that joins a single edge is fulfilled
    /// (Proposition 17).
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \return A pair whose first element is a boolean indicating whether an edge has been found and whose second
    /// element is the corresponding edgeIndex of the edge to be joined.
    template<class T>
    inline
    std::pair<bool, size_t>
    edgeJoinNext(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts
    ) {

        // check for every edge
        for (size_t edgeIndex = 0; edgeIndex < graph.numberOfEdges(); ++edgeIndex) {
            if (edgeJoin(graph, edgeCosts, triangleCosts, edgeIndex))
                return {true, edgeIndex};
        }
        return {false, 0};
    }

    /// This function applies a condition that joins elements of single edges (Proposition 17).
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param cutEdges Set of cut edge indices.
    /// \param cutTriangles Set of cut triangle indices.
    template<class T>
    inline
    void
    edgeJoin(
            andres::graph::TriangleGraph<> &graph,
            std::vector<T> &edgeCosts,
            std::vector<T> &triangleCosts,
            std::set<size_t> & /*cutEdges*/,
            std::set<size_t> & /*cutTriangles*/) {
        std::pair<bool, size_t > foundEdge;

        while ((foundEdge = edgeJoinNext(graph, edgeCosts, triangleCosts)).first) {
            size_t const edgeIndex = foundEdge.second;
            size_t const u = graph.vertexOfEdge(edgeIndex, 0);
            size_t const v = graph.vertexOfEdge(edgeIndex, 1);

            mergeEdge(graph, edgeCosts, triangleCosts, u, v);
        }
    }
}


#endif //PARTIAL_EDGE_JOIN_HXX
