#pragma once
#ifndef PARTIAL_INDEPENDENT_SUBPROBLEMS_HXX
#define PARTIAL_INDEPENDENT_SUBPROBLEMS_HXX

#include "andres/graph/triangle-graph.hxx"
#include "andres/graph/components.hxx"
#include "andres/partial/helpers.hxx"

namespace partial {
    /// This is a SubgraphMask that includes an edge of a graph iff the edge cost is negative or the edge is part of a
    /// negative-cost triangle.
    /// \tparam R Type of edge and triangle costs.
    /// \tparam T Index Type.
    template<class R, class T = std::size_t>
    struct NegativeEdgeOrTriangleSubgraphMask {
        using Value = T;
        using Rational = R;

        NegativeEdgeOrTriangleSubgraphMask(
                andres::graph::TriangleGraph<> const &graph,
                std::vector<Rational> const &edgeCosts,
                std::vector<Rational> const &triangleCosts
        ) :
                edgeMask_(graph.numberOfEdges(), false) {

            for (size_t edgeIndex = 0; edgeIndex < graph.numberOfEdges(); ++edgeIndex) {
                if (edgeCosts[edgeIndex] < 0)
                    edgeMask_[edgeIndex] = true;

                for (size_t j = 0; j < graph.numberOfEdgeTriangles(edgeIndex); ++j) {
                    size_t triangleIndex = graph.triangleOfEdge(edgeIndex, j);
                    if (triangleCosts[triangleIndex] < 0)
                        edgeMask_[edgeIndex] = true;
                }
            }
        }

        bool vertex(const Value /*unused*/) const { return true; }

        bool edge(const Value e) const { return edgeMask_[e]; }

    private:
        std::vector<bool> edgeMask_;
    };


    /// This function applies a condition that results in independent subproblems (Proposition 13).
    /// \tparam T Cost type.
    /// \tparam COMPONENTS Algorithm to use for components search.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param cutEdges Set of cut edge indices.
    /// \param cutTriangles Set of cut triangle indices.
    template<class T, class COMPONENTS = andres::graph::ComponentsByPartition<andres::graph::TriangleGraph<>>>
    inline
    void
    findIndependentSubproblems(
            andres::graph::TriangleGraph<> &graph,
            std::vector<T> &edgeCosts,
            std::vector<T> &triangleCosts,
            std::set<size_t> &  /*cutEdges*/,
            std::set<size_t> &  /*cutTriangles*/) {
        NegativeEdgeOrTriangleSubgraphMask<T> mask(graph, edgeCosts, triangleCosts);

        COMPONENTS components;
        components.build(graph, mask);

        deleteEdgesBetweenConnectedComponentsOfMask(graph, edgeCosts, triangleCosts, components);
    }
}

#endif //PARTIAL_INDEPENDENT_SUBPROBLEMS_HXX