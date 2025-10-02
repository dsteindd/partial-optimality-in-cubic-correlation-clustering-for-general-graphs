#pragma once
#ifndef PARTIAL_SUBSET_JOIN_HXX
#define PARTIAL_SUBSET_JOIN_HXX

#include "andres/graph/triangle-graph.hxx"
#include "helpers.hxx"
#include "andres/graph/max-cut.hxx"

namespace partial {
    /// This function tests whether a specific vertex can be added to a subset with only non-positive costs such that
    /// the costs are still all non-positive within the updated subset.
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param subset The current subset for Proposition 24, i.e., all costs are non-positive within this subset.
    /// \param vertexIndex The vertex index to be included.
    /// \return true if vertexIndex can be included, false otherwise
    template<class T>
    inline
    bool
    subsetJoinCanExtent(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts,
            std::set<size_t> const &subset,
            size_t const vertexIndex
    ) {
        // check all edge costs
        for (size_t k = 0; k < graph.numberOfEdgesFromVertex(vertexIndex); ++k) {
            size_t const edgeIndex = graph.edgeFromVertex(vertexIndex, k);
            size_t const otherVertex = graph.vertexFromVertex(vertexIndex, k);

            if (subset.find(otherVertex) == subset.end())
                continue;

            if (edgeCosts[edgeIndex] > 0)
                return false;

            // check all triangle costs
            for (size_t l = 0; l < graph.numberOfEdgeTriangles(edgeIndex); ++l) {
                size_t const triangleIndex = graph.triangleOfEdge(edgeIndex, l);
                size_t const thirdVertex = graph.triangleVertexOfEdge(edgeIndex, l);

                if (subset.find(thirdVertex) == subset.end())
                    continue;

                if (triangleCosts[triangleIndex] > 0)
                    return false;
            }
        }

        return true;
    }


    /// This function computes the for a current subset with only non-positive costs whether there is another vertex to
    /// be included such that the costs are still all non-positive within the updated subset.
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param subset The current subset for Proposition 24, i.e., all costs are non-positive within this subset.
    /// \return A pair whose first value indicates whether another vertex that can be included has been found, and whose
    /// second value is the respective vertex.
    template<class T>
    inline
    std::pair<bool, size_t>
    subsetJoinNextNode(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts,
            std::set<size_t> const &subset
    ) {
        for (size_t const vertex: subset) {
            for (size_t j = 0; j < graph.numberOfEdgesFromVertex(vertex); ++j) {
                size_t secondVertexIndex = graph.vertexFromVertex(vertex, j);

                if (subset.find(secondVertexIndex) != subset.end())
                    continue;

                if (subsetJoinCanExtent(graph, edgeCosts, triangleCosts, subset, secondVertexIndex))
                    return {true, secondVertexIndex};
            }
        }

        return {false, 0};
    }

    /// This function computes the right-hand side of Proposition 24, Eq. (29), for a specific subset.
    /// The subset is assumed to have only non-positive costs.
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param subset The subset to test Proposition 24 for.
    /// \return The right-hand side value of Proposition 24, Eq. (29), for this subset.
    template<class T>
    inline
    T
    computeRHSSubsetJoin(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts,
            std::set<size_t> const &subset
    ) {
        T value = 0;

        for (size_t const firstVertex: subset) {
            for (size_t j = 0; j < graph.numberOfEdgesFromVertex(firstVertex); ++j) {
                size_t const secondVertex = graph.vertexFromVertex(firstVertex, j);
                size_t edgeIndex = graph.edgeFromVertex(firstVertex, j);

                if ((subset.find(secondVertex) == subset.end())) {
                    if (edgeCosts[edgeIndex] < 0)
                        value += 2 * edgeCosts[edgeIndex];
                } else {
                    continue;
                }

                for (size_t k = 0; k < graph.numberOfEdgeTriangles(edgeIndex); ++k) {
                    size_t triangleIndex = graph.triangleOfEdge(edgeIndex, k);

                    if (triangleCosts[triangleIndex] < 0) {
                        value += triangleCosts[triangleIndex];
                    }
                }
            }
        }

        return value / 2;
    }

    /// This function computes the left-hand side of Proposition 24, Eq. (29), for a specific subset.
    /// The subset is assumed to have only non-positive costs.
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param subset The subset to test Proposition 24 for.
    /// \return The left-hand side value of Proposition 24, Eq. (29), for this subset.
    template<class T>
    inline
    T
    computeLHSSubsetJoin(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts,
            std::set<size_t> const &subset
    ) {
        return andres::graph::computeMaxCut(
                graph,
                edgeCosts,
                triangleCosts,
                subset
        );
    }

    /// This function tests Proposition 24 for a specific subset. The subset is assumed to have only non-positive costs.
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param subset The subset to test Proposition 24 for.
    /// \return true if the subset fulfills the condition, false otherwise.
    template<class T>
    inline
    bool
    fulfillsSubsetJoinCondition(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts,
            std::set<size_t> const &subset
    ) {
        T lhs = computeLHSSubsetJoin(
                graph,
                edgeCosts,
                triangleCosts,
                subset
        );

        T rhs = computeRHSSubsetJoin(
                graph,
                edgeCosts,
                triangleCosts,
                subset
        );

        return lhs <= rhs;
    }

    /// This function (1) computes for every non-positive-cost edge seed a maximal subset with only non-positive costs
    /// inside, and then (2) tests Proposition 24 for this subset. As soon as one is found it returns this set.
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \return A pair whose first boolean value indicates whether a subset of vertices has been found that satisfies
    /// the conditions of Proposition 24 and whose second value is the corresponding set.
    template<class T>
    inline
    std::pair<bool, std::set<size_t >>
    subsetJoinNext(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts
    ) {
        // iterate over all negative edgeCost edges
        for (size_t edgeIndex = 0; edgeIndex < graph.numberOfEdges(); ++edgeIndex) {
            if (edgeCosts[edgeIndex] > 0)
                continue;

            // get edge vertices
            size_t const u = graph.vertexOfEdge(edgeIndex, 0);
            size_t const v = graph.vertexOfEdge(edgeIndex, 1);

            // create a subset that contains vertices u and v
            std::set<size_t> subset{u, v};

            std::pair<bool, size_t> next;
            while ((next = subsetJoinNextNode(graph, edgeCosts, triangleCosts, subset)).first) {
                subset.insert(next.second);
            }

            // check condition for this subset
            if (fulfillsSubsetJoinCondition(graph, edgeCosts, triangleCosts, subset)) {
                return {true, subset};
            }
        }

        return {false, {}};
    }

    /// This function applies a condition that joins a complete subset (Proposition 24).
    /// \tparam T Cost type.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param cutEdges Set of cut edge indices.
    /// \param cutTriangles Set of cut triangle indices.
    template<class T>
    inline
    void
    subsetJoin(
            andres::graph::TriangleGraph<> &graph,
            std::vector<T> &edgeCosts,
            std::vector<T> &triangleCosts,
            std::set<size_t> &  /*cutEdges*/,
            std::set<size_t> &  /*cutTriangles*/) {

        std::pair<bool, std::set<size_t >> next;
        while ((next = subsetJoinNext(graph, edgeCosts, triangleCosts)).first) {
            auto subset = next.second;
            std::vector<size_t> subsetVector(subset.begin(), subset.end());

            // merge subset
            mergeVertices(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    subsetVector
            );
        }
    }
}

#endif //PARTIAL_SUBSET_JOIN_HXX
