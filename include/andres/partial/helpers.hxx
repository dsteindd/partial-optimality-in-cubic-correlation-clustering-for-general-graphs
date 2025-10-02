#pragma once
#ifndef PARTIAL_HELPERS_HXX
#define PARTIAL_HELPERS_HXX

#include "andres/graph/triangle-graph.hxx"
#include "andres/graph/qpbo-problem.hxx"
#include "andres/graph/qpbo.hxx"
#include "andres/partition.hxx"

namespace partial {
    /// Function that computes the negative part.
    /// \tparam T Value type.
    /// \param value value to compute the negative part of
    /// \return max(0, -value)
    template<class T>
    inline
    T negativePart(T const value) {
        if (value < 0) {
            return -value;
        }
        return 0;
    }

    /// Function that computes the positive part.
    /// \tparam T Value type.
    /// \param value value to compute the positive part of
    /// \return max(0, value)
    template<class T>
    inline
    T positivePart(T const value) {
        if (value > 0) {
            return value;
        }
        return 0;
    }

    /// Function that computes a min-ST-Cut where both S and T are sets of vertices that are on the source/sink side of
    /// the cut.
    /// \tparam T Return value type. Must be the same as ECA::value_type and TCA::value_type.
    /// \tparam ECA Edge cost accessor, usually std::vector<T>.
    /// \tparam TCA Triangle cost accessor, usually std::vector<T>.
    /// \param graph Graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param oneVertices Set of vertices on the source side.
    /// \param zeroVertices Set of vertices on the sink side.
    /// \return The minimal cut value of a cut that separate oneVertices from zeroVertices.
    template<class T, class ECA, class TCA>
    inline
    T
    getMinimalSeparationCost(
            andres::graph::TriangleGraph<> const &graph,
            ECA const &edgeCosts,
            TCA const &triangleCosts,
            std::vector<size_t> const &oneVertices,
            std::vector<size_t> const &zeroVertices
    ) {
        // updatedEdgeCosts
        std::vector<T> updatedEdgeCosts(graph.numberOfEdges());

        for (size_t edgeIndex = 0; edgeIndex < graph.numberOfEdges(); ++edgeIndex) {

            for (size_t j = 0; j < graph.numberOfEdgeTriangles(edgeIndex); ++j) {
                size_t triangleIndex = graph.triangleOfEdge(edgeIndex, j);

                updatedEdgeCosts[edgeIndex] += triangleCosts[triangleIndex];
            }

            updatedEdgeCosts[edgeIndex] += 2 * edgeCosts[edgeIndex];
        }

        andres::graph::QPBOProblem<T> problem(
                graph,
                updatedEdgeCosts,
                oneVertices,
                zeroVertices
        );

        return andres::graph::qpbo::solveSubmodularQPBO(
                problem
        ) / 2;
    }

    template<class BASE_ITERATOR>
    class NegativePartWrapper {
        using T = typename BASE_ITERATOR::value_type;

    public:
        explicit NegativePartWrapper(
                BASE_ITERATOR const &adaptee
        ) : adaptee_(adaptee) {};

        T operator[](size_t j) const {
            return adaptee_[j] < 0 ? -adaptee_[j] : 0;
        }

    private:
        BASE_ITERATOR const &adaptee_; // NOLINT(*-avoid-const-or-ref-data-members)
    };

    template<class BASE_ITERATOR>
    class AbsoluteValueWrapper {
        using T = typename BASE_ITERATOR::value_type;

    public:
        explicit AbsoluteValueWrapper(
                BASE_ITERATOR const &adaptee
        ) : adaptee_(adaptee) {};

        T operator[](size_t j) const {
            return std::abs(adaptee_[j]);
        }

    private:
        BASE_ITERATOR const &adaptee_; // NOLINT(*-avoid-const-or-ref-data-members)
    };

    template<class BASE_ITERATOR>
    class OnlyNegativeCostsWrapper {
        using T = typename BASE_ITERATOR::value_type;

    public:
        explicit OnlyNegativeCostsWrapper(
                BASE_ITERATOR const &adaptee
        ) : adaptee_(adaptee) {};

        T operator[](size_t j) const {
            return adaptee_[j] < 0 ? adaptee_[j] : 0;
        }

    private:
        BASE_ITERATOR const &adaptee_; // NOLINT(*-avoid-const-or-ref-data-members)
    };

    template<class T, class ECA>
    inline
    T
    computeDeltaSubsetEdgeSum(
            andres::graph::TriangleGraph<> const &graph,
            ECA const &edgeCosts,
            std::vector<size_t> const &vertices
    ) {

        T sum = 0;

        for (size_t const &vertex: vertices) {
            for (size_t j = 0; j < graph.numberOfEdgesFromVertex(vertex); ++j) {
                auto adjacency = graph.adjacencyFromVertex(vertex, j);

                if (std::find(vertices.begin(), vertices.end(), adjacency.vertex()) == vertices.end()) {
                    sum += edgeCosts[adjacency.edge()];
                }
            }
        }

        return sum;
    }

    template<class T, class TCA>
    inline
    T
    computeDeltaSubsetTriangleSum(
            andres::graph::TriangleGraph<> const &graph,
            TCA const &triangleCosts,
            std::vector<size_t> const &vertices
    ) {
        // compute twice the actual sum to avoid loss of precision for triangle costs
        T sum = 0;

        for (size_t const &vertex: vertices) {
            for (size_t j = 0; j < graph.numberOfEdgesFromVertex(vertex); ++j) {
                auto adjacency = graph.adjacencyFromVertex(vertex, j);

                if (std::find(vertices.begin(), vertices.end(), adjacency.vertex()) == vertices.end()) {

                    for (size_t k = 0; k < graph.numberOfEdgeTriangles(adjacency.edge()); ++k) {
                        auto triangleAdjacency = graph.triangleOfEdge(adjacency.edge(), k);

                        sum += triangleCosts[triangleAdjacency];
                    }
                }
            }
        }

        // correction for double counting of triangles
        return sum / 2;
    }

    template<class T, class ECA, class TCA>
    inline
    T
    computeDeltaSubsetEdgeTriangleSum(
            andres::graph::TriangleGraph<> const &graph,
            ECA const &edgeCosts,
            TCA const &triangleCosts,
            std::vector<size_t> const &vertices
    ) {
        return computeDeltaSubsetEdgeSum<T, ECA>(graph, edgeCosts, vertices) +
               computeDeltaSubsetTriangleSum<T, TCA>(graph, triangleCosts, vertices);
    }

    template<class T, class TCA>
    inline
    T
    computeEdgeTriangleSum(
            andres::graph::TriangleGraph<> const &graph,
            TCA const &triangleCosts,
            size_t const &edgeIndex
    ) {
        T sum = 0;

        for (size_t j = 0; j < graph.numberOfEdgeTriangles(edgeIndex); ++j) {
            size_t tIndex = graph.triangleOfEdge(edgeIndex, j);
            sum += triangleCosts[tIndex];
        }

        return sum;
    }

    /// This function merges two vertices vertex0 and vertex1 of a graph
    /// where without loss of generality vertex0 < vertex1 by
    /// (1) swapping vertex1 with the last vertex index and
    /// (2) considering vertex0 as the merge vertex.
    /// This function also adjusts the corresponding edge costs and triangle costs.
    /// \tparam R Cost Type
    /// \param graph Graph with triangle access
    /// \param edgeCosts Edge costs
    /// \param triangleCosts Triangle costs
    /// \param vertex0 First vertex of edge to be merged
    /// \param vertex1 Second vertex of edge to be merged
    template<class R>
    inline
    void
    mergeEdge( // NOLINT(*-function-cognitive-complexity)
            andres::graph::TriangleGraph<> &graph,
            std::vector<R> &edgeCosts,
            std::vector<R> &triangleCosts,
            size_t vertex0,
            size_t vertex1
    ) {
        if (vertex0 > vertex1)
            std::swap(vertex0, vertex1);

        andres::graph::TriangleGraph<> newGraph = graph;

        newGraph.mergeVertices(vertex0, vertex1);
        // vertex0 is the merge vertex
        // at vertex1 there is the last element
        size_t const lastVertex = graph.numberOfVertices() - 1;

        std::vector<R> newEdgeCosts(newGraph.numberOfEdges(), 0);
        std::vector<R> newTriangleCosts(newGraph.numberOfTriangles(), 0);

        for (size_t edgeIndex = 0; edgeIndex < newGraph.numberOfEdges(); ++edgeIndex) {
            size_t u = newGraph.vertexOfEdge(edgeIndex, 0);
            size_t v = newGraph.vertexOfEdge(edgeIndex, 1);

            if (v == vertex0)
                std::swap(u, v);

            if (u == vertex0) {
                // merge node edge cost
                v = (v == vertex1) ? lastVertex : v;

                // c_pi + c_pj + c_pij
                auto piEdge = graph.findEdge(vertex0, v);
                auto pjEdge = graph.findEdge(vertex1, v);
                auto pijTriangle = graph.findTriangle(vertex0, vertex1, v);

                if (piEdge.first) {
                    newEdgeCosts[edgeIndex] += edgeCosts[piEdge.second];
                }
                if (pjEdge.first) {
                    newEdgeCosts[edgeIndex] += edgeCosts[pjEdge.second];
                }
                if (pijTriangle.first) {
                    newEdgeCosts[edgeIndex] += triangleCosts[pijTriangle.second];
                }
            } else {
                u = (u == vertex1) ? lastVertex : u;
                v = (v == vertex1) ? lastVertex : v;

                auto oldEdge = graph.findEdge(u, v);
                assert(oldEdge.first);
                newEdgeCosts[edgeIndex] = edgeCosts[oldEdge.second];
            }
        }

        for (size_t triangleIndex = 0; triangleIndex < newGraph.numberOfTriangles(); ++triangleIndex) {
            size_t u = newGraph.vertexOfTriangle(triangleIndex, 0);
            size_t v = newGraph.vertexOfTriangle(triangleIndex, 1);
            size_t w = newGraph.vertexOfTriangle(triangleIndex, 2);

            if (v == vertex0)
                std::swap(u, v);

            if (w == vertex0)
                std::swap(u, w);

            if (u == vertex0) {
                // merge node
                v = v == vertex1 ? lastVertex : v;
                w = w == vertex1 ? lastVertex : w;

                auto pqiTriangle = graph.findTriangle(v, w, vertex0);
                auto pqjTriangle = graph.findTriangle(v, w, vertex1);

                if (pqiTriangle.first) {
                    newTriangleCosts[triangleIndex] += triangleCosts[pqiTriangle.second];
                }
                if (pqjTriangle.first) {
                    newTriangleCosts[triangleIndex] += triangleCosts[pqjTriangle.second];
                }
            } else {
                u = u == vertex1 ? lastVertex : u;
                v = v == vertex1 ? lastVertex : v;
                w = w == vertex1 ? lastVertex : w;

                auto oldTriangle = graph.findTriangle(u, v, w);

                if (oldTriangle.first) {
                    newTriangleCosts[triangleIndex] += triangleCosts[oldTriangle.second];
                }
            }
        }

        graph = newGraph;
        edgeCosts = newEdgeCosts;
        triangleCosts = newTriangleCosts;
    }

    /// This function merges a vector of vertices by repeatedly calling mergeEdge.
    /// This function also adjusts the corresponding edge costs and triangle costs.
    /// \tparam R Cost Type
    /// \param graph Graph with triangle access
    /// \param edgeCosts Edge costs
    /// \param triangleCosts Triangle costs
    /// \param vertex0 First vertex of edge to be merged
    /// \param vertex1 Second vertex of edge to be merged
    template<class R>
    inline
    void
    mergeVertices(
            andres::graph::TriangleGraph<> &graph,
            std::vector<R> &edgeCosts,
            std::vector<R> &triangleCosts,
            std::vector<size_t> vertices
    ) {
        // sort vertices in descending order
        std::sort(vertices.begin(), vertices.end(), std::greater<>());

        // smallest vertex is the merge vertex
        size_t mergeVertex = vertices[vertices.size() - 1];

        for (size_t j = 0; j < vertices.size() - 1; ++j) {
            mergeEdge(
                    graph,
                    edgeCosts,
                    triangleCosts,
                    mergeVertex,
                    vertices[j]
            );
        }
    }

    /// This function removes all edges {u, v} such that u and v are not connected in 'components'.
    /// \tparam T Cost type.
    /// \tparam COMPONENTS Algorithm that computes the connected components of a graph.
    /// \param graph The graph allowing access to 3-cliques.
    /// \param edgeCosts Vector of edge costs.
    /// \param triangleCosts Vector of triangle costs.
    /// \param components Instance of CC algorithm that has already been initialized; implements .areConnected(u, v)
    template<class T, class COMPONENTS>
    void
    deleteEdgesBetweenConnectedComponentsOfMask(
            andres::graph::TriangleGraph<> &graph,
            std::vector<T> &edgeCosts,
            std::vector<T> &triangleCosts,
            COMPONENTS const &components
    ) {
        andres::graph::TriangleGraph<> newGraph(graph.numberOfVertices());

        for (size_t edgeIndex = 0; edgeIndex < graph.numberOfEdges(); ++edgeIndex) {
            size_t u = graph.vertexOfEdge(edgeIndex, 0);
            size_t v = graph.vertexOfEdge(edgeIndex, 1);

            if (components.areConnected(u, v)) {
                newGraph.insertEdge(u, v);
            }
        }

        std::vector<T> newEdgeCosts(newGraph.numberOfEdges());
        std::vector<T> newTriangleCosts(newGraph.numberOfTriangles());

        for (size_t edgeIndex = 0; edgeIndex < newGraph.numberOfEdges(); ++edgeIndex) {
            size_t const u = newGraph.vertexOfEdge(edgeIndex, 0);
            size_t const v = newGraph.vertexOfEdge(edgeIndex, 1);

            auto oldEdge = graph.findEdge(u, v);

            assert(oldEdge.first);

            newEdgeCosts[edgeIndex] = edgeCosts[oldEdge.second];
        }

        for (size_t triangleIndex = 0; triangleIndex < newGraph.numberOfTriangles(); ++triangleIndex) {
            size_t const u = newGraph.vertexOfTriangle(triangleIndex, 0);
            size_t const v = newGraph.vertexOfTriangle(triangleIndex, 1);
            size_t const w = newGraph.vertexOfTriangle(triangleIndex, 2);

            auto oldTriangle = graph.findTriangle(u, v, w);

            assert(oldTriangle.first);

            newTriangleCosts[triangleIndex] = triangleCosts[oldTriangle.second];
        }

        graph = newGraph;
        edgeCosts = newEdgeCosts;
        triangleCosts = newTriangleCosts;
    }
}


#endif //PARTIAL_HELPERS_HXX