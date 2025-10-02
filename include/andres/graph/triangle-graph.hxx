#pragma once
#ifndef TRIANGLE_GRAPH_HXX
#define TRIANGLE_GRAPH_HXX

#include <cassert>
#include <cstddef>
#include <iterator> // std::random_access_iterator
#include <vector>
#include <set>
#include <utility> // std::pair
#include <algorithm> // std::fill

#include "adjacency.hxx"
#include "edge-triangle-adjacency.hxx"
#include "visitor.hxx"
#include "detail/graph.hxx"


namespace andres::graph {

    template<typename VISITOR = IdleGraphVisitor<std::size_t> >
    class TriangleGraph {
    public:
        using Visitor = VISITOR;
        using VertexIterator = detail::VertexIterator;
        using EdgeIterator = detail::EdgeIterator;
        using EdgeTriangleIterator = detail::EdgeTriangleIterator;
        using AdjacencyIterator = detail::Adjacencies::const_iterator;
        using AdjacencyType = typename AdjacencyIterator::value_type;

        using EdgeTriangleAdjacencyIterator = detail::EdgeTriangleAdjacencies::const_iterator;
        using EdgeTriangleAdjacencyType = typename EdgeTriangleAdjacencyIterator::value_type;

        // construction
        explicit TriangleGraph(const Visitor &visitor = Visitor());

        explicit TriangleGraph(std::size_t numberOfVertices, const Visitor &visitor = Visitor());

        void assign(const Visitor &visitor = Visitor());

        void assign(std::size_t numberOfVertices, const Visitor &visitor = Visitor());

        void reserveVertices(std::size_t numberOfVertices);

        void reserveEdges(std::size_t numberOfEdges);

        // iterator access (compatible with Digraph)
        [[nodiscard]] VertexIterator verticesFromVertexBegin(std::size_t vertex) const;

        [[nodiscard]] VertexIterator verticesFromVertexEnd(std::size_t vertex) const;

        [[nodiscard]] VertexIterator verticesToVertexBegin(std::size_t vertex) const;

        [[nodiscard]] VertexIterator verticesToVertexEnd(std::size_t vertex) const;

        [[nodiscard]] EdgeTriangleIterator triangleVerticesFromEdgeBegin(size_t edge) const;

        [[nodiscard]] EdgeTriangleIterator triangleVerticesFromEdgeEnd(size_t edge) const;

        [[nodiscard]] EdgeIterator edgesFromVertexBegin(std::size_t vertex) const;

        [[nodiscard]] EdgeIterator edgesFromVertexEnd(std::size_t vertex) const;

        [[nodiscard]] EdgeIterator edgesToVertexBegin(std::size_t vertex) const;

        [[nodiscard]] EdgeIterator edgesToVertexEnd(std::size_t vertex) const;

        [[nodiscard]] AdjacencyIterator adjacenciesFromVertexBegin(std::size_t vertex) const;

        [[nodiscard]] AdjacencyIterator adjacenciesFromVertexEnd(std::size_t vertex) const;

        [[nodiscard]] AdjacencyIterator adjacenciesToVertexBegin(std::size_t vertex) const;

        [[nodiscard]] AdjacencyIterator adjacenciesToVertexEnd(std::size_t vertex) const;

        // access (compatible with Digraph)
        [[nodiscard]] std::size_t numberOfVertices() const;

        [[nodiscard]] std::size_t numberOfEdges() const;

        [[nodiscard]] std::size_t numberOfEdgesFromVertex(std::size_t vertex) const;

        [[nodiscard]] std::size_t numberOfEdgesToVertex(std::size_t vertex) const;

        [[nodiscard]] std::size_t vertexOfEdge(std::size_t edge, std::size_t j) const;

        [[nodiscard]] std::size_t edgeFromVertex(std::size_t vertex, std::size_t j) const;

        [[nodiscard]] std::size_t edgeToVertex(std::size_t vertex, std::size_t j) const;

        [[nodiscard]] std::size_t vertexFromVertex(std::size_t vertex, std::size_t j) const;

        [[nodiscard]] std::size_t vertexToVertex(std::size_t vertex, std::size_t j) const;

        [[nodiscard]] const AdjacencyType &adjacencyFromVertex(std::size_t vertex, std::size_t j) const;

        [[nodiscard]] const AdjacencyType &adjacencyToVertex(std::size_t vertex, std::size_t j) const;

        [[nodiscard]] std::pair<bool, std::size_t> findEdge(std::size_t, std::size_t) const;

        [[nodiscard]] bool multipleEdgesEnabled() const;

        [[nodiscard]] std::size_t numberOfTriangles() const;

        [[nodiscard]] std::pair<bool, std::size_t>
        findTriangle(std::size_t vertex0, std::size_t vertex1, std::size_t vertex2) const;

        [[nodiscard]] std::size_t numberOfEdgeTriangles(std::size_t edgeIndex) const;

        [[nodiscard]] std::size_t triangleOfEdge(std::size_t edgeIndex, std::size_t j) const;

        [[nodiscard]] std::size_t triangleVertexOfEdge(std::size_t edgeIndex, std::size_t j) const;

        [[nodiscard]] const EdgeTriangleAdjacencyType &triangleAdjacencyOfEdge(std::size_t edgeIndex, std::size_t j) const;

        [[nodiscard]] std::size_t vertexOfTriangle(size_t triangleIndex, size_t j) const;

        // manipulation
        std::size_t insertVertex();

        std::size_t insertVertices(std::size_t number);

        std::size_t insertEdge(std::size_t vertexIndex0, std::size_t vertexIndex1);

        void eraseVertex(std::size_t vertexIndex);

        void eraseEdge(std::size_t edgeIndex);

        bool &multipleEdgesEnabled();

        void mergeVertices(size_t vertex0, size_t vertex1);

    private:
        using Vertex = detail::Adjacencies;
        using Edge = detail::Edge<false>;
        using Triangle = detail::Triangle<>;
        using EdgeTriangles = detail::EdgeTriangleAdjacencies;

        void insertAdjacenciesForEdge(std::size_t edgeIndex);

        void eraseAdjacenciesForEdge(std::size_t edgeIndex);

        void insertTriangleAdjacenciesForEdge(std::size_t edgeIndex);

        void eraseTriangleAdjacenciesForEdge(std::size_t edgeIndex);

        void eraseTriangleAdjacenciesForTriangle(std::size_t triangleIndex);

        std::vector<Vertex> vertices_;
        std::vector<Edge> edges_;
        std::vector<Triangle> triangles_;
        std::vector<EdgeTriangles> edgeTriangles_;

        bool multipleEdgesEnabled_;
        Visitor visitor_;
    };

    template<typename VISITOR>
    void TriangleGraph<VISITOR>::mergeVertices(size_t vertex0, size_t vertex1) {
        if (vertex0 > vertex1)
            std::swap(vertex0, vertex1);

        // add all adjacencies of j to adjacencies of i
        for (size_t j = 0; j < numberOfEdgesFromVertex(vertex1); ++j) {
            size_t vertex2 = vertexFromVertex(vertex1, j);
            if (vertex0 != vertex2)
                insertEdge(vertex0, vertex2);
        }

        eraseVertex(vertex1);
    }

    template<typename VISITOR>
    size_t TriangleGraph<VISITOR>::vertexOfTriangle(const size_t triangleIndex, const size_t j) const {
        return triangles_[triangleIndex][j];
    }

    template<typename VISITOR>
    void TriangleGraph<VISITOR>::insertTriangleAdjacenciesForEdge(const std::size_t edgeIndex) {
        auto edge = edges_[edgeIndex];
        size_t vertexIndex0 = edge[0];
        size_t vertexIndex1 = edge[1];

        if (edgeIndex == edgeTriangles_.size()) {
            edgeTriangles_.emplace_back();
        }
        for (size_t j = 0; j < numberOfEdgesFromVertex(vertexIndex0); ++j) {
            auto adjacency1 = adjacencyFromVertex(vertexIndex0, j);

            for (size_t k = 0; k < numberOfEdgesFromVertex(vertexIndex1); ++k) {
                auto adjacency2 = adjacencyFromVertex(vertexIndex1, k);

                if (adjacency2.vertex() == vertexIndex0) {
                    continue;
                }

                if (adjacency1.vertex() == adjacency2.vertex()) {

                    triangles_.push_back({vertexIndex0, vertexIndex1, adjacency1.vertex()});
                    std::size_t triangleIndex = triangles_.size() - 1;

                    edgeTriangles_[edgeIndex].insert(
                            EdgeTriangleAdjacencyType(adjacency1.vertex(), triangleIndex)
                    );

                    edgeTriangles_[adjacency1.edge()].insert(
                            EdgeTriangleAdjacencyType(vertexIndex1, triangleIndex)
                    );

                    edgeTriangles_[adjacency2.edge()].insert(
                            EdgeTriangleAdjacencyType(vertexIndex0, triangleIndex)
                    );
                }
            }
        }
    }

    template<typename VISITOR>
    inline typename TriangleGraph<VISITOR>::EdgeTriangleAdjacencyType const &
    TriangleGraph<VISITOR>::triangleAdjacencyOfEdge(const std::size_t edgeIndex, const std::size_t j) const {
        return edgeTriangles_[edgeIndex][j];
    }

    template<typename VISITOR>
    std::size_t TriangleGraph<VISITOR>::triangleOfEdge(const std::size_t edgeIndex, const std::size_t j) const {
        assert(j < numberOfEdgeTriangles(edgeIndex));
        return edgeTriangles_[edgeIndex][j].triangle();
    }

    template<typename VISITOR>
    std::size_t TriangleGraph<VISITOR>::triangleVertexOfEdge(const std::size_t edgeIndex, const std::size_t j) const {
        assert(j < numberOfEdgeTriangles(edgeIndex));
        return edgeTriangles_[edgeIndex][j].vertex();
    }

    template<typename VISITOR>
    std::size_t TriangleGraph<VISITOR>::numberOfEdgeTriangles(const std::size_t edgeIndex) const {
        return edgeTriangles_[edgeIndex].size();
    }

    template<typename VISITOR>
    std::pair<bool, std::size_t>
    TriangleGraph<VISITOR>::findTriangle(
            const std::size_t vertex0,
            const std::size_t vertex1,
            const std::size_t vertex2
    ) const {
        assert(vertex0 < numberOfVertices());
        assert(vertex1 < numberOfVertices());
        assert(vertex2 < numberOfVertices());

        auto edge0 = findEdge(vertex0, vertex1);
        if (!edge0.first)
            return {false, 0};
        auto edge1 = findEdge(vertex1, vertex2);
        if (!edge1.first)
            return {false, 0};
        auto edge2 = findEdge(vertex0, vertex2);
        if (!edge2.first)
            return {false, 0};

        size_t edgeIndex0 = edge0.second;
        size_t edgeIndex1 = edge1.second;
        size_t edgeIndex2 = edge2.second;

        if (numberOfEdgeTriangles(edgeIndex1) < numberOfEdgeTriangles(edgeIndex0)) {
            std::swap(edgeIndex0, edgeIndex1);
            std::swap(edge0, edge1);
        }
        // at this point e0 < e1;
        if (numberOfEdgeTriangles(edgeIndex2) < numberOfEdgeTriangles(edgeIndex0)) {
            std::swap(edgeIndex2, edgeIndex0);
            std::swap(edge2, edge0);
        }

        size_t v0 = vertexOfEdge(edge0.second, 0);
        size_t v1 = vertexOfEdge(edge0.second, 1);
        size_t v2 = 0;
        for (size_t const vertex: {vertex0, vertex1, vertex2}) {
            if ((vertex != v0) && (vertex != v1)) {
                v2 = vertex;
                break;
            }
        }

        EdgeTriangleIterator it = std::lower_bound(
                triangleVerticesFromEdgeBegin(edgeIndex0),
                triangleVerticesFromEdgeEnd(edgeIndex0),
                v2
        ); // binary search
        if (it != triangleVerticesFromEdgeEnd(edgeIndex0) && *it == v2) {
            // access the corresponding vertex in constant time
            const std::size_t j = std::distance(triangleVerticesFromEdgeBegin(edgeIndex0), it);
            return std::make_pair(true, triangleOfEdge(edgeIndex0, j));
        }
        return std::make_pair(false, 0);
    }

    template<typename VISITOR>
    std::size_t TriangleGraph<VISITOR>::numberOfTriangles() const {
        return triangles_.size();
    }

/// Construct an undirected graph.
///
/// \param visitor Visitor to follow changes of integer indices of vertices and edges.
///
    template<typename VISITOR>
    inline
    TriangleGraph<VISITOR>::TriangleGraph(
            const Visitor &visitor
    )
            : multipleEdgesEnabled_(false),
              visitor_(visitor) {}

/// Construct an undirected graph with an initial number of vertices.
///
/// \param numberOfVertices Number of vertices.
/// \param visitor Visitor to follow changes of integer indices of vertices and edges.
///
    template<typename VISITOR>
    inline
    TriangleGraph<VISITOR>::TriangleGraph(
            const std::size_t numberOfVertices,
            const Visitor &visitor
    )
            :   vertices_(numberOfVertices),
                multipleEdgesEnabled_(false),
                visitor_(visitor) {
        visitor_.insertVertices(0, numberOfVertices);
    }

/// Clear an undirected graph.
///
/// \param visitor Visitor to follow changes of integer indices of vertices and edges.
///
    template<typename VISITOR>
    inline void
    TriangleGraph<VISITOR>::assign(
            const Visitor &visitor
    ) {
        vertices_.clear();
        edges_.clear();
        multipleEdgesEnabled_ = false;
        visitor_ = visitor;
    }

/// Clear an undirected graph with an initial number of vertices.
///
/// \param numberOfVertices Number of vertices.
/// \param visitor Visitor to follow changes of integer indices of vertices and edges.
///
    template<typename VISITOR>
    inline void
    TriangleGraph<VISITOR>::assign(
            const std::size_t numberOfVertices,
            const Visitor &visitor
    ) {
        vertices_.resize(numberOfVertices);
        std::fill(vertices_.begin(), vertices_.end(), Vertex());
        edges_.clear();
        multipleEdgesEnabled_ = false;
        visitor_ = visitor;
        visitor_.insertVertices(0, numberOfVertices);
    }

/// Get the number of vertices.
///
    template<typename VISITOR>
    inline std::size_t
    TriangleGraph<VISITOR>::numberOfVertices() const {
        return vertices_.size();
    }

/// Get the number of edges.
///
    template<typename VISITOR>
    inline std::size_t
    TriangleGraph<VISITOR>::numberOfEdges() const {
        return edges_.size();
    }

/// Get the number of edges that originate from a given vertex.
///
/// \param vertex Integer index of a vertex.
///
/// \sa edgeFromVertex()
///
    template<typename VISITOR>
    inline std::size_t
    TriangleGraph<VISITOR>::numberOfEdgesFromVertex(
            const std::size_t vertex
    ) const {
        return vertices_[vertex].size();
    }

/// Get the number of edges that are incident to a given vertex.
///
/// \param vertex Integer index of a vertex.
///
/// \sa edgeToVertex()
///
    template<typename VISITOR>
    inline std::size_t
    TriangleGraph<VISITOR>::numberOfEdgesToVertex(
            const std::size_t vertex
    ) const {
        return vertices_[vertex].size();
    }

/// Get the integer index of a vertex of an vertex.
///
/// \param edge Integer index of an vertex.
/// \param j Number of the vertex in the vertex; either 0 or 1.
///
    template<typename VISITOR>
    inline std::size_t
    TriangleGraph<VISITOR>::vertexOfEdge(
            const std::size_t edge,
            const std::size_t j
    ) const {
        assert(j < 2);

        return edges_[edge][j];
    }

/// Get the integer index of an vertex that originates from a given vertex.
///
/// \param vertex Integer index of a vertex.
/// \param j Number of the vertex; between 0 and numberOfEdgesFromVertex(vertex) - 1.
///
/// \sa numberOfEdgesFromVertex()
///
    template<typename VISITOR>
    inline std::size_t
    TriangleGraph<VISITOR>::edgeFromVertex(
            const std::size_t vertex,
            const std::size_t j
    ) const {
        return vertices_[vertex][j].edge();
    }

/// Get the integer index of an vertex that is incident to a given vertex.
///
/// \param vertex Integer index of a vertex.
/// \param j Number of the vertex; between 0 and numberOfEdgesFromVertex(vertex) - 1.
///
/// \sa numberOfEdgesToVertex()
///
    template<typename VISITOR>
    inline std::size_t
    TriangleGraph<VISITOR>::edgeToVertex(
            const std::size_t vertex,
            const std::size_t j
    ) const {
        return vertices_[vertex][j].edge();
    }

/// Get the integer index of a vertex reachable from a given vertex via a single vertex.
///
/// \param vertex Integer index of a vertex.
/// \param j Number of the vertex; between 0 and numberOfEdgesFromVertex(vertex) - 1.
///
/// \sa numberOfEdgesFromVertex() 
///
    template<typename VISITOR>
    inline std::size_t
    TriangleGraph<VISITOR>::vertexFromVertex(
            const std::size_t vertex,
            const std::size_t j
    ) const {
        return vertices_[vertex][j].vertex();
    }

/// Get the integer index of a vertex from which a given vertex is reachable via a single vertex.
///
/// \param vertex Integer index of a vertex.
/// \param j Number of the vertex; between 0 and numberOfEdgesFromVertex(vertex) - 1.
///
/// \sa numberOfEdgesFromVertex() 
///
    template<typename VISITOR>
    inline std::size_t
    TriangleGraph<VISITOR>::vertexToVertex(
            const std::size_t vertex,
            const std::size_t j
    ) const {
        return vertices_[vertex][j].vertex();
    }

/// Insert an additional vertex.
///
/// \return Integer index of the newly inserted vertex.
///
/// \sa insertVertices()
///
    template<typename VISITOR>
    inline std::size_t
    TriangleGraph<VISITOR>::insertVertex() {
        vertices_.emplace_back();
        visitor_.insertVertex(vertices_.size() - 1);
        return vertices_.size() - 1;
    }

/// Insert additional vertices.
///
/// \param number Number of new vertices to be inserted.
/// \return Integer index of the first newly inserted vertex.
///
/// \sa insertVertex()
///
    template<typename VISITOR>
    inline std::size_t
    TriangleGraph<VISITOR>::insertVertices(
            const std::size_t number
    ) {
        std::size_t position = vertices_.size();
        vertices_.insert(vertices_.end(), number, Vertex());
        visitor_.insertVertices(position, number);
        return position;
    }

/// Insert an additional vertex.
///
/// \param vertexIndex0 Integer index of the first vertex in the vertex.
/// \param vertexIndex1 Integer index of the second vertex in the vertex.
/// \return Integer index of the newly inserted vertex.
/// 
    template<typename VISITOR>
    inline std::size_t
    TriangleGraph<VISITOR>::insertEdge(
            const std::size_t vertexIndex0,
            const std::size_t vertexIndex1
    ) {
        assert(vertexIndex0 < numberOfVertices());
        assert(vertexIndex1 < numberOfVertices());
        assert(vertexIndex0 != vertexIndex1);

        if (multipleEdgesEnabled()) {
            insertEdgeMark:
            edges_.emplace_back(vertexIndex0, vertexIndex1);
            std::size_t edgeIndex = edges_.size() - 1;
            insertAdjacenciesForEdge(edgeIndex);
            insertTriangleAdjacenciesForEdge(edgeIndex);
            visitor_.insertEdge(edgeIndex);

            return edgeIndex;
        }
        std::pair<bool, std::size_t> p = findEdge(vertexIndex0, vertexIndex1);
        if (p.first) { // vertex already exists
            return p.second;
        }
        goto insertEdgeMark;         // NOLINT(*-avoid-goto)
    }

/// Erase a vertex and all edges connecting this vertex.
///
/// \param vertexIndex Integer index of the vertex to be erased.
/// 
    template<typename VISITOR>
    void
    TriangleGraph<VISITOR>::eraseVertex(
            const std::size_t vertexIndex
    ) {
        assert(vertexIndex < numberOfVertices());

        // erase all edges connected to the vertex
        while (!vertices_[vertexIndex].empty()) {
            eraseEdge(vertices_[vertexIndex].begin()->edge());
        }

        if (vertexIndex == numberOfVertices() - 1) { // if the last vertex is to be erased
            vertices_.pop_back(); // erase vertex
            visitor_.eraseVertex(vertexIndex);
        } else {
            // collect indices of edges affected by the move
            std::size_t movingVertexIndex = numberOfVertices() - 1;
            std::set<std::size_t> affectedEdgeIndices;
            for (auto &adjacency: vertices_[movingVertexIndex]) {
                affectedEdgeIndices.insert(adjacency.edge());
            }

            for (unsigned long affectedEdgeIndex: affectedEdgeIndices) {
                // remove adjacencies
                eraseTriangleAdjacenciesForEdge(affectedEdgeIndex);
                eraseAdjacenciesForEdge(affectedEdgeIndex);

                // adapt vertex labels
                for (std::size_t j = 0; j < 2; ++j) {
                    if (edges_[affectedEdgeIndex][j] == movingVertexIndex) {
                        edges_[affectedEdgeIndex][j] = vertexIndex;
                    }
                }
                if (edges_[affectedEdgeIndex][0] > edges_[affectedEdgeIndex][1]) {
                    std::swap(edges_[affectedEdgeIndex][0], edges_[affectedEdgeIndex][1]);
                }
            }

            // move vertex
            vertices_[vertexIndex] = vertices_[movingVertexIndex]; // copy
            vertices_.pop_back(); // erase

            // insert adjacencies for edges of moved vertex
            for (unsigned long affectedEdgeIndex: affectedEdgeIndices) {
                insertAdjacenciesForEdge(affectedEdgeIndex);
                insertTriangleAdjacenciesForEdge(affectedEdgeIndex);
            }

            visitor_.eraseVertex(vertexIndex);
            visitor_.relabelVertex(movingVertexIndex, vertexIndex);
        }
    }

/// Erase an vertex.
///
/// \param edgeIndex Integer index of the vertex to be erased.
/// 
    template<typename VISITOR>
    inline void
    TriangleGraph<VISITOR>::eraseEdge(
            const std::size_t edgeIndex
    ) {
        assert(edgeIndex < numberOfEdges());

        eraseTriangleAdjacenciesForEdge(edgeIndex);
        eraseAdjacenciesForEdge(edgeIndex);
        if (edgeIndex == numberOfEdges() - 1) { // if the last vertex is erased
            edges_.pop_back(); // delete
            edgeTriangles_.pop_back(); // delete adjacent triangle edges
            visitor_.eraseEdge(edgeIndex);
        } else {
            std::size_t movingEdgeIndex = numberOfEdges() - 1;
            eraseTriangleAdjacenciesForEdge(movingEdgeIndex);
            eraseAdjacenciesForEdge(movingEdgeIndex);
            edges_[edgeIndex] = edges_[movingEdgeIndex]; // copy
            edgeTriangles_[edgeIndex] = edgeTriangles_[movingEdgeIndex]; // copy also edge triangles

            edges_.pop_back(); // delete
            edgeTriangles_.pop_back();

            insertAdjacenciesForEdge(edgeIndex);
            insertTriangleAdjacenciesForEdge(edgeIndex);
            visitor_.eraseEdge(edgeIndex);
            visitor_.relabelEdge(movingEdgeIndex, edgeIndex);
        }
    }

/// Get an iterator to the beginning of the sequence of vertices reachable from a given vertex via a single vertex.
///
/// \param vertex Integer index of the vertex.
/// \return VertexIterator.
/// 
/// \sa verticesFromVertexEnd()
///
    template<typename VISITOR>
    inline typename TriangleGraph<VISITOR>::VertexIterator
    TriangleGraph<VISITOR>::verticesFromVertexBegin(
            const std::size_t vertex
    ) const {
        return vertices_[vertex].begin();
    }

/// Get an iterator to the end of the sequence of vertices reachable from a given vertex via a single vertex.
///
/// \param vertex Integer index of the vertex.
/// \return VertexIterator.
/// 
/// \sa verticesFromVertexBegin()
/// 
    template<typename VISITOR>
    inline typename TriangleGraph<VISITOR>::VertexIterator
    TriangleGraph<VISITOR>::verticesFromVertexEnd(
            const std::size_t vertex
    ) const {
        return vertices_[vertex].end();
    }

/// Get an iterator to the beginning of the sequence of vertices from which a given vertex is reachable via a single vertex.
///
/// \param vertex Integer index of the vertex.
/// \return VertexIterator.
/// 
/// \sa verticesToVertexEnd()
///
    template<typename VISITOR>
    inline typename TriangleGraph<VISITOR>::VertexIterator
    TriangleGraph<VISITOR>::verticesToVertexBegin(
            const std::size_t vertex
    ) const {
        return vertices_[vertex].begin();
    }

/// Get an iterator to the end of the sequence of vertices from which a given vertex is reachable via a single vertex.
///
/// \param vertex Integer index of the vertex.
/// \return VertexIterator.
/// 
/// \sa verticesToVertexBegin()
///
    template<typename VISITOR>
    inline typename TriangleGraph<VISITOR>::VertexIterator
    TriangleGraph<VISITOR>::verticesToVertexEnd(
            const std::size_t vertex
    ) const {
        return vertices_[vertex].end();
    }


    template<typename VISITOR>
    inline typename TriangleGraph<VISITOR>::EdgeTriangleIterator
    TriangleGraph<VISITOR>::triangleVerticesFromEdgeBegin(const size_t edgeIndex) const {
        return edgeTriangles_[edgeIndex].begin();
    }

    template<typename VISITOR>
    inline typename TriangleGraph<VISITOR>::EdgeTriangleIterator
    TriangleGraph<VISITOR>::triangleVerticesFromEdgeEnd(const size_t edgeIndex) const {
        return edgeTriangles_[edgeIndex].end();
    }

/// Get an iterator to the beginning of the sequence of edges that originate from a given vertex.
///
/// \param vertex Integer index of the vertex.
/// \return EdgeIterator.
///
/// \sa edgesFromVertexEnd()
///
    template<typename VISITOR>
    inline typename TriangleGraph<VISITOR>::EdgeIterator
    TriangleGraph<VISITOR>::edgesFromVertexBegin(
            const std::size_t vertex
    ) const {
        return vertices_[vertex].begin();
    }

/// Get an iterator to the end of the sequence of edges that originate from a given vertex.
///
/// \param vertex Integer index of the vertex.
/// \return EdgeIterator.
///
/// \sa edgesFromVertexBegin()
///
    template<typename VISITOR>
    inline typename TriangleGraph<VISITOR>::EdgeIterator
    TriangleGraph<VISITOR>::edgesFromVertexEnd(
            const std::size_t vertex
    ) const {
        return vertices_[vertex].end();
    }

/// Get an iterator to the beginning of the sequence of edges that are incident to a given vertex.
///
/// \param vertex Integer index of the vertex.
/// \return EdgeIterator.
///
/// \sa edgesToVertexEnd()
///
    template<typename VISITOR>
    inline typename TriangleGraph<VISITOR>::EdgeIterator
    TriangleGraph<VISITOR>::edgesToVertexBegin(
            const std::size_t vertex
    ) const {
        return vertices_[vertex].begin();
    }

/// Get an iterator to the end of the sequence of edges that are incident to a given vertex.
///
/// \param vertex Integer index of the vertex.
/// \return EdgeIterator.
///
/// \sa edgesToVertexBegin()
///
    template<typename VISITOR>
    inline typename TriangleGraph<VISITOR>::EdgeIterator
    TriangleGraph<VISITOR>::edgesToVertexEnd(
            const std::size_t vertex
    ) const {
        return vertices_[vertex].end();
    }

/// Get an iterator to the beginning of the sequence of adjacencies that originate from a given vertex.
///
/// \param vertex Integer index of the vertex.
/// \return AdjacencyIterator.
///
/// \sa adjacenciesFromVertexEnd()
///
    template<typename VISITOR>
    inline typename TriangleGraph<VISITOR>::AdjacencyIterator
    TriangleGraph<VISITOR>::adjacenciesFromVertexBegin(
            const std::size_t vertex
    ) const {
        return vertices_[vertex].begin();
    }

/// Get an iterator to the end of the sequence of adjacencies that originate from a given vertex.
///
/// \param vertex Integer index of the vertex.
/// \return AdjacencyIterator.
///
/// \sa adjacenciesFromVertexBegin()
///
    template<typename VISITOR>
    inline typename TriangleGraph<VISITOR>::AdjacencyIterator
    TriangleGraph<VISITOR>::adjacenciesFromVertexEnd(
            const std::size_t vertex
    ) const {
        return vertices_[vertex].end();
    }

/// Get an iterator to the beginning of the sequence of adjacencies incident to a given vertex.
///
/// \param vertex Integer index of the vertex.
/// \return AdjacencyIterator.
///
/// \sa adjacenciesToVertexEnd()
///
    template<typename VISITOR>
    inline typename TriangleGraph<VISITOR>::AdjacencyIterator
    TriangleGraph<VISITOR>::adjacenciesToVertexBegin(
            const std::size_t vertex
    ) const {
        return vertices_[vertex].begin();
    }

/// Get an iterator to the end of the sequence of adjacencies incident to a given vertex.
///
/// \param vertex Integer index of the vertex.
/// \return AdjacencyIterator.
///
/// \sa adjacenciesToVertexBegin()
///
    template<typename VISITOR>
    inline typename TriangleGraph<VISITOR>::AdjacencyIterator
    TriangleGraph<VISITOR>::adjacenciesToVertexEnd(
            const std::size_t vertex
    ) const {
        return vertices_[vertex].end();
    }

/// Reserve memory for at least the given total number of vertices.
///
/// \param number Total number of vertices.
///
    template<typename VISITOR>
    inline void
    TriangleGraph<VISITOR>::reserveVertices(
            const std::size_t number
    ) {
        vertices_.reserve(number);
    }

/// Reserve memory for at least the given total number of edges.
///
/// \param number Total number of edges.
///
    template<typename VISITOR>
    inline void
    TriangleGraph<VISITOR>::reserveEdges(
            const std::size_t number
    ) {
        edges_.reserve(number);
    }

/// Get the j-th adjacency from a vertex.
///
/// \param vertex Vertex.
/// \param j Number of the adjacency.
///
    template<typename VISITOR>
    inline const typename TriangleGraph<VISITOR>::AdjacencyType &
    TriangleGraph<VISITOR>::adjacencyFromVertex(
            const std::size_t vertex,
            const std::size_t j
    ) const {
        return vertices_[vertex][j];
    }

/// Get the j-th adjacency to a vertex.
///
/// \param vertex Vertex.
/// \param j Number of the adjacency.
///
    template<typename VISITOR>
    inline const typename TriangleGraph<VISITOR>::AdjacencyType &
    TriangleGraph<VISITOR>::adjacencyToVertex(
            const std::size_t vertex,
            const std::size_t j
    ) const {
        return vertices_[vertex][j];
    }

/// Search for an vertex (in logarithmic time).
///
/// \param vertex0 first vertex of the vertex.
/// \param vertex1 second vertex of the vertex.
/// \return if an vertex from vertex0 to vertex1 exists, pair.first is true
///     and pair.second is the index of such an vertex. if no vertex from vertex0
///     to vertex1 exists, pair.first is false and pair.second is undefined.
///
    template<typename VISITOR>
    inline std::pair<bool, std::size_t>
    TriangleGraph<VISITOR>::findEdge(
            const std::size_t vertex0,
            const std::size_t vertex1
    ) const {
        assert(vertex0 < numberOfVertices());
        assert(vertex1 < numberOfVertices());

        std::size_t v0 = vertex0;
        std::size_t v1 = vertex1;
        if (numberOfEdgesFromVertex(vertex1) < numberOfEdgesFromVertex(vertex0)) {
            v0 = vertex1;
            v1 = vertex0;
        }
        VertexIterator it = std::lower_bound(
                verticesFromVertexBegin(v0),
                verticesFromVertexEnd(v0),
                v1
        ); // binary search
        if (it != verticesFromVertexEnd(v0) && *it == v1) {
            // access the corresponding vertex in constant time
            const std::size_t j = std::distance(verticesFromVertexBegin(v0), it);
            return std::make_pair(true, edgeFromVertex(v0, j));
        }
        return std::make_pair(false, 0);
    }

/// Indicate if multiple edges are enabled.
///
/// \return true if multiple edges are enabled, false otherwise.
///
    template<typename VISITOR>
    inline bool
    TriangleGraph<VISITOR>::multipleEdgesEnabled() const {
        return multipleEdgesEnabled_;
    }

/// Indicate if multiple edges are enabled.
///
/// Enable multiple edges like this: TriangleGraph.multipleEdgesEnabled() = true;
///
/// \return reference the a Boolean flag.
///
    template<typename VISITOR>
    inline bool &
    TriangleGraph<VISITOR>::multipleEdgesEnabled() {
        return multipleEdgesEnabled_;
    }

    template<typename VISITOR>
    inline void
    TriangleGraph<VISITOR>::insertAdjacenciesForEdge(
            const std::size_t edgeIndex
    ) {
        const Edge &edge = edges_[edgeIndex];
        const std::size_t vertexIndex0 = edge[0];
        const std::size_t vertexIndex1 = edge[1];
        vertices_[vertexIndex0].insert(
                AdjacencyType(vertexIndex1, edgeIndex)
        );
        if (vertexIndex1 != vertexIndex0) {
            vertices_[vertexIndex1].insert(
                    AdjacencyType(vertexIndex0, edgeIndex)
            );
        }
    }

    template<typename VISITOR>
    inline void
    TriangleGraph<VISITOR>::eraseAdjacenciesForEdge(
            const std::size_t edgeIndex
    ) {
        const Edge &edge = edges_[edgeIndex];
        const std::size_t vertexIndex0 = edge[0];
        const std::size_t vertexIndex1 = edge[1];
        Vertex &vertex0 = vertices_[vertexIndex0];
        Vertex &vertex1 = vertices_[vertexIndex1];

        AdjacencyType adj(vertexIndex1, edgeIndex);
        auto it = vertex0.find(adj);
        assert(it != vertex0.end());
        if (it != vertex0.end())
            vertex0.erase(it);

        if (vertexIndex1 != vertexIndex0) { // if not a self-vertex
            adj.vertex() = vertexIndex0;
            it = vertex1.find(adj);
            assert(it != vertex1.end());
            if (it != vertex1.end())
                vertex1.erase(it);
        }
    }

    template<typename VISITOR>
    void TriangleGraph<VISITOR>::eraseTriangleAdjacenciesForEdge(const std::size_t edgeIndex) {
        while (!edgeTriangles_[edgeIndex].empty()) {
            eraseTriangleAdjacenciesForTriangle(edgeTriangles_[edgeIndex].begin()->triangle());
        }
    }

    template<typename VISITOR>
    void TriangleGraph<VISITOR>::eraseTriangleAdjacenciesForTriangle(const size_t triangleIndex) {
        auto triangle = triangles_[triangleIndex];

        for (size_t j = 0; j <= 2; ++j) {
            size_t const vertex = triangle[j];
            size_t vertexIndex1 = triangle[(j + 1) % 3];
            size_t vertexIndex2 = triangle[(j + 2) % 3];

            auto edgeFound = findEdge(vertexIndex1, vertexIndex2);
            assert(edgeFound.first);
            size_t edgeIndex = edgeFound.second;

            auto &edge = edgeTriangles_[edgeIndex];

            EdgeTriangleAdjacencyType const adj(vertex, triangleIndex);

            auto it = edge.find(adj);
            assert(it != edge.end());
            if (it != edge.end()) {
                edge.erase(it);
            }
        }

        if (triangleIndex == numberOfTriangles() - 1) {
            triangles_.pop_back();
        } else {
            size_t movingTriangleIndex = numberOfTriangles() - 1;

            auto movingTriangle = triangles_[movingTriangleIndex];
            for (size_t j = 0; j <= 2; ++j) {
                size_t const u = movingTriangle[j];
                size_t const v = movingTriangle[(j + 1) % 3];
                size_t const w = movingTriangle[(j + 2) % 3];

                size_t vwEdgeIndex = findEdge(v, w).second;

                auto &vwEdge = edgeTriangles_[vwEdgeIndex];

                EdgeTriangleAdjacencyType const adj(u, movingTriangleIndex);

                auto it = vwEdge.find(adj);
                assert(it != vwEdge.end());
                if (it != vwEdge.end()) {
                    it->triangle() = triangleIndex;
                }
            }

            triangles_[triangleIndex] = triangles_[movingTriangleIndex];
            triangles_.pop_back();
        }
    }
} // namespace andres::graph


#endif // #ifndef TRIANGLE_GRAPH_HXX