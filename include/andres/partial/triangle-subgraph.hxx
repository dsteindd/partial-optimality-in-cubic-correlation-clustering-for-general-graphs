#pragma once
#ifndef PARTIAL_TRIANGLE_SUBGRAPH_HXX
#define PARTIAL_TRIANGLE_SUBGRAPH_HXX

#include "andres/graph/triangle-graph.hxx"
#include "helpers.hxx"

namespace partial {

    /// This function computes the left-hand sides of Corollary 23.
    /// \tparam T Cost type.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param triangleIndex Index of triangle for which to compute left-hand side of Corollary 23.
    /// \param firstEdgeIndex First edge index of triangle with index 'triangleIndex'.
    /// \param secondEdgeIndex Second edge index of triangle with index 'triangleIndex'.
    /// \return Left-hand side of Corollary 23.
    template<class T>
    inline
    T
    computeLHSTriangleSubgraph(
            andres::graph::TriangleGraph<> const & /*unused*/,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts,
            size_t const &triangleIndex,
            size_t const &firstEdgeIndex,
            size_t const &secondEdgeIndex
    ) {
        return edgeCosts[firstEdgeIndex] + edgeCosts[secondEdgeIndex] + triangleCosts[triangleIndex];
    }


    /// This function computes the right-hand sides of Corollary 23.
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param triangleIndex Index of triangle for which to compute right-hand side of Corollary 23..
    /// \return Right-hand side of Corollary 23.
    template<class T>
    inline
    T
    computeRHSTriangleSubGraph(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts,
            size_t const &triangleIndex
    ) {
        size_t u = graph.vertexOfTriangle(triangleIndex, 0);
        size_t v = graph.vertexOfTriangle(triangleIndex, 1);
        size_t w = graph.vertexOfTriangle(triangleIndex, 2);

        OnlyNegativeCostsWrapper negativeEdgeCosts(edgeCosts);
        OnlyNegativeCostsWrapper negativeTriangleCosts(triangleCosts);

        return computeDeltaSubsetEdgeTriangleSum<T>(graph, negativeEdgeCosts, negativeTriangleCosts, {u, v, w});
    }

    /// This function searches for a triangle and an edge thereof that fulfills Corollary 23.
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \return A pair whose first value indicates whether a triangle and edge thereof has been found that fulfills
    /// Corollary 23, and whose second value is the respective edge index to be joined.
    template<class T>
    inline
    std::pair<bool, size_t>
    triangleSubgraphNext(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts
    ) {
        for (size_t triangleIndex = 0; triangleIndex < graph.numberOfTriangles(); ++triangleIndex) {
            size_t const u = graph.vertexOfTriangle(triangleIndex, 0);
            size_t const v = graph.vertexOfTriangle(triangleIndex, 1);
            size_t const w = graph.vertexOfTriangle(triangleIndex, 2);

            auto uvEdge = graph.findEdge(u, v);
            auto uwEdge = graph.findEdge(u, w);
            auto vwEdge = graph.findEdge(v, w);

            if (!uvEdge.first || !uwEdge.first || !vwEdge.first)
                throw std::logic_error("Edge not found in 'triangle-subgraph-condition'.");

            size_t uvEdgeIndex = uvEdge.second;
            size_t uwEdgeIndex = uwEdge.second;
            size_t vwEdgeIndex = vwEdge.second;

            if ((edgeCosts[uvEdgeIndex] + edgeCosts[uwEdgeIndex] > 0)
                || (edgeCosts[uvEdgeIndex] + edgeCosts[vwEdgeIndex] > 0)
                || (edgeCosts[uwEdgeIndex] + edgeCosts[vwEdgeIndex] > 0)
                || (edgeCosts[uvEdgeIndex] + edgeCosts[uwEdgeIndex] + edgeCosts[vwEdgeIndex] > 0)
                || (2 * edgeCosts[uvEdgeIndex] + 2 * edgeCosts[uwEdgeIndex] + 2 * edgeCosts[vwEdgeIndex] +
                    triangleCosts[triangleIndex] > 0)
                    )
                continue;

            T rhs = computeRHSTriangleSubGraph(graph, edgeCosts, triangleCosts, triangleIndex);

            T firstLHS = computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex, uwEdgeIndex,
                                                    vwEdgeIndex);
            T secondLHS = computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex, uvEdgeIndex,
                                                     uwEdgeIndex);

            if ((firstLHS <= rhs) && (secondLHS <= rhs)) {
                return uwEdge;
            }
            if ((firstLHS <= rhs) && (secondLHS > rhs)) {
                T thirdLHS = edgeCosts[uvEdgeIndex] + edgeCosts[vwEdgeIndex] + triangleCosts[triangleIndex];

                if (thirdLHS <= rhs) {
                    return vwEdge;
                }
            } else if ((firstLHS > rhs) && (secondLHS <= rhs)) {
                T thirdLHS = computeLHSTriangleSubgraph(graph, edgeCosts, triangleCosts, triangleIndex, uvEdgeIndex,
                                                        vwEdgeIndex);

                if (thirdLHS <= rhs) {
                    return uvEdge;
                }
            }
        }

        return std::make_pair(false, 0);
    }

    /// This function applies a condition that joins single edges (Corollary 23).
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    template<class T>
    inline
    void
    triangleSubgraph(
            andres::graph::TriangleGraph<> &graph,
            std::vector<T> &edgeCosts,
            std::vector<T> &triangleCosts,
            std::set<size_t> & /*unused*/,
            std::set<size_t> & /*unused*/) {
        std::pair<bool, size_t> foundEdge;

        // check for every edge
        while ((foundEdge = triangleSubgraphNext(graph, edgeCosts, triangleCosts)).first) {
            size_t const edgeIndex = foundEdge.second;
            size_t const u = graph.vertexOfEdge(edgeIndex, 0);
            size_t const v = graph.vertexOfEdge(edgeIndex, 1);

            mergeEdge(graph, edgeCosts, triangleCosts, u, v);
        }
    }
}

#endif //PARTIAL_TRIANGLE_SUBGRAPH_HXX
