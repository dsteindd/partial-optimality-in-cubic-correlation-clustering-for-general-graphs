#pragma once
#ifndef PARTIAL_ALL_HXX
#define PARTIAL_ALL_HXX

#include "independent-subproblems.hxx"
#include "edge-join.hxx"
#include "edge-subgraph.hxx"
#include "triangle-subgraph.hxx"
#include "triangle-edge-join.hxx"
#include "subset-join.hxx"
#include "edge-cut.hxx"
#include "triangle-cut.hxx"
#include "triangle-join.hxx"

namespace partial {

    /// This function applies all partial optimality conditions that result in smaller instances of cubic correlation
    /// clustering that can be solved independently.
    /// \tparam R Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param cutEdges Set of cut edge indices.
    /// \param cutTriangles Set of cut triangle indices.
    /// \return true if any of these conditions was successful, and false otherwise.
    template<class R>
    inline
    bool
    mergePhase(
            andres::graph::TriangleGraph<> &graph,
            std::vector<R> &edgeCosts,
            std::vector<R> &triangleCosts,
            std::set<size_t> &cutEdges,
            std::set<size_t> &cutTriangles
    ) {
        size_t const initial = graph.numberOfEdges();

        findIndependentSubproblems(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

        subsetJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

        edgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);
        triangleEdgeJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);
        edgeSubgraph(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);
        triangleSubgraph(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);
        triangleJoin(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);

        return graph.numberOfEdges() < initial;
    }

    /// This function applies the merge phase until no longer possible and then applies the remaining cut conditions.
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param cutEdges Set of cut edge indices.
    /// \param cutTriangles Set of cut triangle indices.
    template<class T>
    inline
    void allPersistencyConditions(
            andres::graph::TriangleGraph<> &graph,
            std::vector<T> &edgeCosts,
            std::vector<T> &triangleCosts,
            std::set<size_t> &cutEdges,
            std::set<size_t> &cutTriangles
    ) {
        // merge phase
        while (mergePhase(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles)) {}

        // cut phase
        edgeCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);
        triangleCut(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);
    }
}

#endif //PARTIAL_ALL_HXX
