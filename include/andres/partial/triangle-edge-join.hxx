#pragma once
#ifndef PARTIAL_TRIANGLE_EDGE_JOIN_HXX
#define PARTIAL_TRIANGLE_EDGE_JOIN_HXX

#include "andres/graph/triangle-graph.hxx"
#include "helpers.hxx"

namespace partial {

    /// This function computes the left-hand sides of Proposition 19, Eqs. (10) and (11).
    /// \tparam T Cost type.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param firstEdgeIndex First edge index.
    /// \param secondEdgeIndex Second edge index.
    /// \return Left-hand sides of Proposition 19, Eqs. (10) and (11).
    template<class T>
    inline
    T
    computeLHS12(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts,
            size_t firstEdgeIndex,
            size_t secondEdgeIndex
    ) {
        T lhs = 0;
        lhs += 2 * negativePart(edgeCosts[firstEdgeIndex]) + 2 * negativePart(edgeCosts[secondEdgeIndex]);

        for (size_t j = 0; j < graph.numberOfEdgeTriangles(firstEdgeIndex); ++j) {
            lhs += negativePart(triangleCosts[graph.triangleOfEdge(firstEdgeIndex, j)]);
        }
        for (size_t j = 0; j < graph.numberOfEdgeTriangles(secondEdgeIndex); ++j) {
            lhs += negativePart(triangleCosts[graph.triangleOfEdge(secondEdgeIndex, j)]);
        }

        return lhs;
    }


    /// This function computes the left-hand side of Proposition 19, Eqs. (12).
    /// \tparam T Cost type.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param triangleIndex Index of triangle {u, v, w}
    /// \param uvEdgeIndex Edge index of edge uv.
    /// \param uwEdgeIndex Edge index of edge uw.
    /// \param vwEdgeIndex Edge index of edge vw.
    /// \return Left-hand side of Proposition 19, Eqs. (12).
    template<class T>
    inline
    T
    computeLastLHS(
            andres::graph::TriangleGraph<> const & /*unused*/,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts,
            size_t const &triangleIndex,
            size_t const &uvEdgeIndex,
            size_t const &uwEdgeIndex,
            size_t const &vwEdgeIndex
    ) {
        return triangleCosts[triangleIndex] + edgeCosts[uvEdgeIndex] + edgeCosts[uwEdgeIndex] + edgeCosts[vwEdgeIndex];
    }

    /// This function computes the first and second right-hand sides of Proposition 19, Eqs. (12), i.e.,
    /// minimum cuts with respect to negative-part costs.
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param triangleIndex Index of triangle {u, v, w}
    /// \param u First vertex of triangle.
    /// \param v Second vertex of triangle.
    /// \param w Third vertex of triangle.
    /// \param uvEdgeIndex Edge index of edge uv.
    /// \param uwEdgeIndex Edge index of edge uw.
    /// \param vwEdgeIndex Edge index of edge vw.
    /// \return Right-hand side of Proposition 19, Eqs. (12).
    template<class T>
    inline
    T
    computeLastRHS(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts,
            size_t triangleIndex,
            size_t const &u,
            size_t const &v,
            size_t const &w,
            size_t const &uvEdgeIndex,
            size_t const &uwEdgeIndex,
            size_t const &vwEdgeIndex
    ) {
        NegativePartWrapper negativePartEdgeCosts(edgeCosts);
        NegativePartWrapper negativePartTriangleCosts(triangleCosts);

        T rhsLast = -computeDeltaSubsetEdgeTriangleSum<T>(
                graph,
                negativePartEdgeCosts,
                negativePartTriangleCosts,
                {u, v, w}
        );

        rhsLast += computeEdgeTriangleSum<T>(
                graph,
                negativePartTriangleCosts,
                uvEdgeIndex
        );
        rhsLast += computeEdgeTriangleSum<T>(
                graph,
                negativePartTriangleCosts,
                vwEdgeIndex
        );
        rhsLast += computeEdgeTriangleSum<T>(
                graph,
                negativePartTriangleCosts,
                uwEdgeIndex
        );

        // correct for triangle uvw
        rhsLast -= 3 * negativePartTriangleCosts[triangleIndex];

        return rhsLast;
    }


    /// This function computes the first and second right-hand sides of Proposition 19, Eqs. (10) and (11), i.e.,
    /// minimum cuts with respect to absolute costs.
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param u First vertex of triangle.
    /// \param v Second vertex of triangle.
    /// \param w Third vertex of triangle.
    /// \return First and second right-hand sides of Proposition 19, Eqs. (10) and (11).
    template<class T>
    inline
    T
    computeFirstAndSecondRHS(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts,
            size_t u,
            size_t v,
            size_t w
    ) {
        AbsoluteValueWrapper absoluteEdgeCosts(edgeCosts);
        AbsoluteValueWrapper absoluteTriangleCosts(triangleCosts);

        T rhs = getMinimalSeparationCost<T>(
                graph,
                absoluteEdgeCosts,
                absoluteTriangleCosts,
                {u},
                {v, w}
        );

        return rhs;
    }


    /// This function searches for a triangle and edge thereof that fulfills Proposition 19.
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \return A pair whose first value indicates whether a triangle and edge thereof has been found that satisfies the
    /// conditions of Proposition 19, and whose second value is the edge index to be joined.
    template<class T>
    inline
    std::pair<bool, size_t>
    triangleEdgeJoinNext(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts
    ) {
        for (size_t triangleIndex = 0; triangleIndex < graph.numberOfTriangles(); ++triangleIndex) {
            // test edge uw
            size_t u = graph.vertexOfTriangle(triangleIndex, 0);
            size_t v = graph.vertexOfTriangle(triangleIndex, 1);
            size_t w = graph.vertexOfTriangle(triangleIndex, 2);

            auto uvEdge = graph.findEdge(u, v);
            auto uwEdge = graph.findEdge(u, w);
            auto vwEdge = graph.findEdge(v, w);

            if (!uvEdge.first || !uwEdge.first || !vwEdge.first)
                throw std::logic_error("Edge not found in 'triangle-edge-join'.");

            T lhsLast = computeLastLHS(graph, edgeCosts, triangleCosts, triangleIndex, uvEdge.second, uwEdge.second,
                                       vwEdge.second);

            T rhsLast = computeLastRHS(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    triangleIndex,
                    u,
                    v,
                    w,
                    uvEdge.second,
                    uwEdge.second,
                    vwEdge.second
            );

            if (lhsLast > rhsLast)
                continue;

            // u
            T lhs1 = computeLHS12(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    uvEdge.second,
                    uwEdge.second
            );

            T rhs1 = computeFirstAndSecondRHS<T>(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    u,
                    v,
                    w
            );

            // w
            T lhs2 = computeLHS12(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    vwEdge.second,
                    uwEdge.second
            );

            T rhs2 = computeFirstAndSecondRHS<T>(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    w,
                    u,
                    v
            );

            if ((lhs1 >= rhs1) && (lhs2 >= rhs2)) {
                return std::make_pair(true, uwEdge.second);
            }
            if ((lhs1 < rhs1) && (lhs2 >= rhs2)) {
                // v
                T lhs3 = computeLHS12(
                        graph,
                        edgeCosts,
                        triangleCosts,
                        vwEdge.second,
                        uvEdge.second
                );

                T rhs3 = computeFirstAndSecondRHS<T>(
                        graph,
                        edgeCosts,
                        triangleCosts,
                        v,
                        u,
                        w

                );

                if (lhs3 >= rhs3)
                    return std::make_pair(true, vwEdge.second);
            } else if ((lhs1 >= rhs1) && (lhs2 < rhs2)) {
                T lhs3 = computeLHS12(
                        graph,
                        edgeCosts,
                        triangleCosts,
                        vwEdge.second,
                        uvEdge.second
                );

                T rhs3 = computeFirstAndSecondRHS<T>(
                        graph,
                        edgeCosts,
                        triangleCosts,
                        v,
                        u,
                        w
                );


                if (lhs3 >= rhs3)
                    return std::make_pair(true, uvEdge.second);
            }
        }

        return std::make_pair(false, 0);
    }

    /// This function applies a condition that joins single edges (Proposition 19).
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    template<class T>
    inline
    void
    triangleEdgeJoin(
            andres::graph::TriangleGraph<> &graph,
            std::vector<T> &edgeCosts,
            std::vector<T> &triangleCosts,
            std::set<size_t> & /*unused*/,
            std::set<size_t> & /*unused*/) {
        std::pair<bool, size_t> foundEdge;

        while ((foundEdge = triangleEdgeJoinNext(graph, edgeCosts, triangleCosts)).first) {
            size_t const edgeIndex = foundEdge.second;
            size_t const u = graph.vertexOfEdge(edgeIndex, 0);
            size_t const v = graph.vertexOfEdge(edgeIndex, 1);

            mergeEdge(graph, edgeCosts, triangleCosts, u, v);
        }
    }
}

#endif //PARTIAL_TRIANGLE_EDGE_JOIN_HXX