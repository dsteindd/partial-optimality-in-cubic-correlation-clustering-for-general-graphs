#pragma once
#ifndef EDGE_TRIANGLE_ADJACENCY_HXX
#define EDGE_TRIANGLE_ADJACENCY_HXX


namespace andres::graph {
/// The adjacency of a edge consists of a vertex and a connecting vertex.
    template<class T = std::size_t>
    class EdgeTriangleAdjacency {
    public:
        using Value = T;

        explicit EdgeTriangleAdjacency(Value vertex = T(), Value triangle = T());

        Value vertex() const;

        Value &vertex();

        Value triangle() const;

        Value &triangle();

        bool operator<(const EdgeTriangleAdjacency<Value> &in) const;

        bool operator<=(const EdgeTriangleAdjacency<Value> &in) const;

        bool operator>(const EdgeTriangleAdjacency<Value> &in) const;

        bool operator>=(const EdgeTriangleAdjacency<Value> &in) const;

        bool operator==(const EdgeTriangleAdjacency<Value> &in) const;

        bool operator!=(const EdgeTriangleAdjacency<Value> &in) const;

    private:
        Value vertex_;
        Value triangle_;
    };

/// Construct an adjacency.
///
/// \param vertex vertex.
/// \param edge Edge.
///
    template<class T>
    inline
    EdgeTriangleAdjacency<T>::EdgeTriangleAdjacency(
            const Value vertex,
            const Value triangle
    )
            :   vertex_(vertex),
                triangle_(triangle) {}

/// Access the vertex.
///
    template<class T>
    inline typename EdgeTriangleAdjacency<T>::Value
    EdgeTriangleAdjacency<T>::vertex() const {
        return vertex_;
    }

/// Access the vertex.
///
    template<class T>
    inline typename EdgeTriangleAdjacency<T>::Value &
    EdgeTriangleAdjacency<T>::vertex() {
        return vertex_;
    }

/// Access the vertex.
///
    template<class T>
    inline typename EdgeTriangleAdjacency<T>::Value
    EdgeTriangleAdjacency<T>::triangle() const {
        return triangle_;
    }

/// Access the vertex.
///
    template<class T>
    inline typename EdgeTriangleAdjacency<T>::Value &
    EdgeTriangleAdjacency<T>::triangle() {
        return triangle_;
    }

/// Adjacencies are ordered first wrt the vertex, then wrt the triangle.
///
    template<class T>
    inline bool
    EdgeTriangleAdjacency<T>::operator<(
            const EdgeTriangleAdjacency<T> &in
    ) const {
        if (vertex_ < in.vertex_) {
            return true;
        }
        if (vertex_ == in.vertex_) {
            return triangle_ < in.triangle_;
        }
        return false;
    }

/// Adjacencies are ordered first wrt the vertex, then wrt the triangle.
///
    template<class T>
    inline bool
    EdgeTriangleAdjacency<T>::operator<=(
            const EdgeTriangleAdjacency<T> &in
    ) const {
        if (vertex_ < in.vertex_) {
            return true;
        }
        if (vertex_ == in.vertex_) {
            return triangle_ <= in.triangle_;
        }
        return false;
    }

/// Adjacencies are ordered first wrt the vertex, then wrt the triangle.
///
    template<class T>
    inline bool
    EdgeTriangleAdjacency<T>::operator>(
            const EdgeTriangleAdjacency<T> &in
    ) const {
        if (vertex_ > in.vertex_) {
            return true;
        }
        if (vertex_ == in.vertex_) {
            return triangle_ > in.triangle_;
        }
        return false;
    }

/// Adjacencies are ordered first wrt the vertex, then wrt the triangle.
///
    template<class T>
    inline bool
    EdgeTriangleAdjacency<T>::operator>=(
            const EdgeTriangleAdjacency<T> &in
    ) const {
        if (vertex_ > in.vertex_) {
            return true;
        }
        if (vertex_ == in.vertex_) {
            return triangle_ >= in.triangle_;
        }
        return false;
    }

/// Adjacencies are equal if both the vertex and the triangle are equal.
///
    template<class T>
    inline bool
    EdgeTriangleAdjacency<T>::operator==(
            const EdgeTriangleAdjacency<T> &in
    ) const {
        return vertex_ == in.vertex_ && triangle_ == in.triangle_;
    }

/// Adjacencies are unequal if either the vertex or the triangle are unqual.
///
    template<class T>
    inline bool
    EdgeTriangleAdjacency<T>::operator!=(
            const EdgeTriangleAdjacency<T> &in
    ) const {
        return !(*this == in); // NOLINT
    }

} // namespace andres::graph



#endif //EDGE_TRIANGLE_ADJACENCY_HXX
