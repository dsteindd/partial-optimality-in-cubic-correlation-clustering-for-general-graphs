#pragma once
#ifndef ANDRES_GRAPH_DETAIL_GRAPH_HXX
#define ANDRES_GRAPH_DETAIL_GRAPH_HXX

#include <iterator>
#include "andres/random-access-set.hxx"
#include "andres/graph/adjacency.hxx"
#include "andres/graph/edge-triangle-adjacency.hxx"
#include <cassert>

// \cond SUPPRESS_DOXYGEN
namespace andres::graph::detail {

    template<bool DIRECTED, class T = std::size_t>
    class Edge {
    public:
        typedef T Value;

        Edge(Value, Value);

        Value operator[](std::size_t) const;

        Value &operator[](std::size_t);

    private:
        Value vertexIndices_[2];
    };


    template<class T = std::size_t>
    class Triangle {
    public:
        typedef T Value;

        Triangle(Value, Value, Value);

        Value operator[](std::size_t) const;

        Value &operator[](std::size_t);

        bool operator==(Triangle<T>);

        bool operator!=(Triangle<T>);

    private:
        Value vertexIndices_[3];
    };

    typedef RandomAccessSet <Adjacency<>> Adjacencies;
    typedef RandomAccessSet <EdgeTriangleAdjacency<>> EdgeTriangleAdjacencies;


    template<bool T>
    class VertexIteratorHelper
            : public Adjacencies::const_iterator {
    private:
        typedef typename Adjacencies::const_iterator Base;

    public:
        typedef typename Base::iterator_category iterator_category;
        typedef typename Base::difference_type difference_type;
        typedef const std::size_t value_type;
        typedef value_type *pointer;
        typedef value_type &reference;

        // construction and assignment
        VertexIteratorHelper();

        VertexIteratorHelper(const Base &);

        VertexIteratorHelper(const VertexIteratorHelper<T> &);

        VertexIteratorHelper operator=(const Base &);

        VertexIteratorHelper operator=(const VertexIteratorHelper<T> &);

        // increment and decrement
        VertexIteratorHelper<T> &operator+=(difference_type);

        VertexIteratorHelper<T> &operator-=(difference_type);

        VertexIteratorHelper<T> &operator++(); // prefix
        VertexIteratorHelper<T> &operator--(); // prefix
        VertexIteratorHelper<T> operator++(int); // postfix
        VertexIteratorHelper<T> operator--(int); // postfix
        VertexIteratorHelper<T> operator+(difference_type) const;

        VertexIteratorHelper<T> operator-(difference_type) const;

#ifdef _MSC_VER
        difference_type operator-(const VertexIteratorHelper<T>&) const;
#endif

        // access
        value_type operator*() const;

        value_type operator[](const std::size_t j) const;

    private:
        pointer operator->() const;
    };

    typedef VertexIteratorHelper<true> VertexIterator;
    typedef VertexIteratorHelper<false> EdgeIterator;

    template<bool T>
    class EdgeTriangleIteratorHelper
            : public EdgeTriangleAdjacencies::const_iterator {
    private:
        typedef typename EdgeTriangleAdjacencies::const_iterator Base;

    public:
        typedef typename Base::iterator_category iterator_category;
        typedef typename Base::difference_type difference_type;
        typedef const std::size_t value_type;
        typedef value_type *pointer;
        typedef value_type &reference;

        // construction and assignment
        EdgeTriangleIteratorHelper();

        EdgeTriangleIteratorHelper(const Base &);

        EdgeTriangleIteratorHelper(const EdgeTriangleIteratorHelper<T> &);

        EdgeTriangleIteratorHelper operator=(const Base &);

        EdgeTriangleIteratorHelper operator=(const EdgeTriangleIteratorHelper<T> &);

        // increment and decrement
        EdgeTriangleIteratorHelper<T> &operator+=(difference_type);

        EdgeTriangleIteratorHelper<T> &operator-=(difference_type);

        EdgeTriangleIteratorHelper<T> &operator++(); // prefix
        EdgeTriangleIteratorHelper<T> &operator--(); // prefix
        EdgeTriangleIteratorHelper<T> operator++(int); // postfix
        EdgeTriangleIteratorHelper<T> operator--(int); // postfix
        EdgeTriangleIteratorHelper<T> operator+(difference_type) const;

        EdgeTriangleIteratorHelper<T> operator-(difference_type) const;

#ifdef _MSC_VER
        difference_type operator-(const EdgeTriangleIteratorHelper<T>&) const;
#endif

        // access
        value_type operator*() const;

        value_type operator[](std::size_t j) const;

    private:
        pointer operator->() const;
    };


    typedef EdgeTriangleIteratorHelper<true> EdgeTriangleIterator;

// implementation of Edge

    template<bool DIRECTED, class T>
    inline
    Edge<DIRECTED, T>::Edge(
            const Value v0,
            const Value v1
    ) {
        if (DIRECTED) { // evaluated at compile time
            vertexIndices_[0] = v0;
            vertexIndices_[1] = v1;
        } else {
            if (v0 <= v1) {
                vertexIndices_[0] = v0;
                vertexIndices_[1] = v1;
            } else {
                vertexIndices_[0] = v1;
                vertexIndices_[1] = v0;
            }
        }
    }

    template<bool DIRECTED, class T>
    inline typename Edge<DIRECTED, T>::Value
    Edge<DIRECTED, T>::operator[]
            (
                    const std::size_t j
            ) const {
        assert(j < 2);

        return vertexIndices_[j];
    }

    template<bool DIRECTED, class T>
    inline typename Edge<DIRECTED, T>::Value &
    Edge<DIRECTED, T>::operator[](
            const std::size_t j
    ) {
        assert(j < 2);

        return vertexIndices_[j];
    }


    // implementation of Triangle
    template<class T>
    inline
    Triangle<T>::Triangle(const Value v0,
                          const Value v1,
                          const Value v2) {
        assert (v0 != v1 && v1 != v2 && v0 != v2);

        vertexIndices_[0] = v0;
        vertexIndices_[1] = v1;
        vertexIndices_[2] = v2;


        // sort ascending
        if (v0 < v1 && v0 < v2) {
            vertexIndices_[0] = v0;
            if (v1 < v2) {
                vertexIndices_[1] = v1;
                vertexIndices_[2] = v2;
            } else {
                vertexIndices_[1] = v2;
                vertexIndices_[2] = v1;
            }
        } else if (v1 < v0 && v1 < v2) {
            vertexIndices_[0] = v1;
            if (v0 < v2) {
                vertexIndices_[1] = v0;
                vertexIndices_[2] = v2;
            } else {
                vertexIndices_[1] = v2;
                vertexIndices_[2] = v0;
            }
        } else if (v2 < v0 && v2 < v1) {
            vertexIndices_[0] = v2;
            if (v0 < v1) {
                vertexIndices_[1] = v0;
                vertexIndices_[2] = v1;
            } else {
                vertexIndices_[1] = v1;
                vertexIndices_[2] = v0;
            }
        } else {
            throw std::runtime_error("Invalid ordering of vertices in Triangle.");
        }
    }

    template<class T>
    inline
    bool Triangle<T>::operator==(const Triangle<T> other) {
        return (vertexIndices_[0] == other[0]) && (vertexIndices_[1] == other[1]) && (vertexIndices_[2] == other[2]);
    }

    template<class T>
    inline
    bool Triangle<T>::operator!=(const Triangle<T> other) {
        return (vertexIndices_[0] != other[0]) || (vertexIndices_[1] != other[1]) || (vertexIndices_[2] != other[2]);
    }

    template<class T>
    inline
    typename Triangle<T>::Value &
    Triangle<T>::operator[](const std::size_t j) {
        assert (j < 3);

        return vertexIndices_[j];
    }

    template<class T>
    inline
    typename Triangle<T>::Value
    Triangle<T>::operator[](const std::size_t j) const {
        assert(j < 3);

        return vertexIndices_[j];
    }


// implementation of VertexIteratorHelper

    template<bool T>
    inline
    VertexIteratorHelper<T>::VertexIteratorHelper()
            :   Base() {}

    template<bool T>
    inline
    VertexIteratorHelper<T>::VertexIteratorHelper(
            const Base &it
    )
            :   Base(it) {}

    template<bool T>
    inline
    VertexIteratorHelper<T>::VertexIteratorHelper(
            const VertexIteratorHelper<T> &it
    )
            :   Base(it) {}

    template<bool T>
    inline VertexIteratorHelper<T>
    VertexIteratorHelper<T>::operator=(
            const Base &it
    ) {
        Base::operator=(it);
        return *this;
    }

    template<bool T>
    inline VertexIteratorHelper<T>
    VertexIteratorHelper<T>::operator=(
            const VertexIteratorHelper<T> &it
    ) {
        Base::operator=(it);
        return *this;
    }

    template<bool T>
    inline typename VertexIteratorHelper<T>::value_type
    VertexIteratorHelper<T>::operator*() const {
        if (T) { // evaluated at compile time
            return Base::operator*().vertex();
        } else {
            return Base::operator*().edge();
        }
    }

    template<bool T>
    inline typename VertexIteratorHelper<T>::value_type
    VertexIteratorHelper<T>::operator[](
            const std::size_t j
    ) const {
        if (T) { // evaluated at compile time
            return Base::operator[](j).vertex();
        } else {
            return Base::operator[](j).edge();
        }
    }

    template<bool T>
    inline VertexIteratorHelper<T> &
    VertexIteratorHelper<T>::operator+=(
            const difference_type d
    ) {
        Base::operator+=(d);
        return *this;
    }

    template<bool T>
    inline VertexIteratorHelper<T> &
    VertexIteratorHelper<T>::operator-=(
            const difference_type d
    ) {
        Base::operator-=(d);
        return *this;
    }

    template<bool T>
    inline VertexIteratorHelper<T> &
    VertexIteratorHelper<T>::operator++() { // prefix
        Base::operator++();
        return *this;
    }

    template<bool T>
    inline VertexIteratorHelper<T> &
    VertexIteratorHelper<T>::operator--() { // prefix
        Base::operator--();
        return *this;
    }

    template<bool T>
    inline VertexIteratorHelper<T>
    VertexIteratorHelper<T>::operator++(int) { // postfix
        return Base::operator++(int());
    }

    template<bool T>
    inline VertexIteratorHelper<T>
    VertexIteratorHelper<T>::operator--(int) { // postfix
        return Base::operator--(int());
    }

    template<bool T>
    inline VertexIteratorHelper<T>
    VertexIteratorHelper<T>::operator+(
            const difference_type d
    ) const {
        return Base::operator+(d);
    }

    template<bool T>
    inline VertexIteratorHelper<T>
    VertexIteratorHelper<T>::operator-(
            const difference_type d
    ) const {
        return Base::operator-(d);
    }

#ifdef _MSC_VER
    template<bool T>
inline typename VertexIteratorHelper<T>::difference_type
VertexIteratorHelper<T>::operator-(
const VertexIteratorHelper<T>& other
) const {
return Base::operator-(other);
}
#endif


// implementation of EdgeTriangleIteratorHelper

    template<bool T>
    inline
    EdgeTriangleIteratorHelper<T>::EdgeTriangleIteratorHelper()
            :   Base() {}

    template<bool T>
    inline
    EdgeTriangleIteratorHelper<T>::EdgeTriangleIteratorHelper(
            const Base &it
    )
            :   Base(it) {}

    template<bool T>
    inline
    EdgeTriangleIteratorHelper<T>::EdgeTriangleIteratorHelper(
            const EdgeTriangleIteratorHelper<T> &it
    )
            :   Base(it) {}

    template<bool T>
    inline EdgeTriangleIteratorHelper<T>
    EdgeTriangleIteratorHelper<T>::operator=(
            const Base &it
    ) {
        Base::operator=(it);
        return *this;
    }

    template<bool T>
    inline EdgeTriangleIteratorHelper<T>
    EdgeTriangleIteratorHelper<T>::operator=(
            const EdgeTriangleIteratorHelper<T> &it
    ) {
        Base::operator=(it);
        return *this;
    }

    template<bool T>
    inline typename EdgeTriangleIteratorHelper<T>::value_type
    EdgeTriangleIteratorHelper<T>::operator*() const {
        if (T) { // evaluated at compile time
            return Base::operator*().vertex();
        } else {
            return Base::operator*().triangle();
        }
    }

    template<bool T>
    inline typename EdgeTriangleIteratorHelper<T>::value_type
    EdgeTriangleIteratorHelper<T>::operator[](
            const std::size_t j
    ) const {
        if (T) { // evaluated at compile time
            return Base::operator[](j).vertex();
        } else {
            return Base::operator[](j).triangle();
        }
    }

    template<bool T>
    inline EdgeTriangleIteratorHelper<T> &
    EdgeTriangleIteratorHelper<T>::operator+=(
            const difference_type d
    ) {
        Base::operator+=(d);
        return *this;
    }

    template<bool T>
    inline EdgeTriangleIteratorHelper<T> &
    EdgeTriangleIteratorHelper<T>::operator-=(
            const difference_type d
    ) {
        Base::operator-=(d);
        return *this;
    }

    template<bool T>
    inline EdgeTriangleIteratorHelper<T> &
    EdgeTriangleIteratorHelper<T>::operator++() { // prefix
        Base::operator++();
        return *this;
    }

    template<bool T>
    inline EdgeTriangleIteratorHelper<T> &
    EdgeTriangleIteratorHelper<T>::operator--() { // prefix
        Base::operator--();
        return *this;
    }

    template<bool T>
    inline EdgeTriangleIteratorHelper<T>
    EdgeTriangleIteratorHelper<T>::operator++(int) { // postfix
        return Base::operator++(int());
    }

    template<bool T>
    inline EdgeTriangleIteratorHelper<T>
    EdgeTriangleIteratorHelper<T>::operator--(int) { // postfix
        return Base::operator--(int());
    }

    template<bool T>
    inline EdgeTriangleIteratorHelper<T>
    EdgeTriangleIteratorHelper<T>::operator+(
            const difference_type d
    ) const {
        return Base::operator+(d);
    }

    template<bool T>
    inline EdgeTriangleIteratorHelper<T>
    EdgeTriangleIteratorHelper<T>::operator-(
            const difference_type d
    ) const {
        return Base::operator-(d);
    }

#ifdef _MSC_VER
    template<bool T>
inline typename EdgeTriangleIteratorHelper<T>::difference_type
EdgeTriangleIteratorHelper<T>::operator-(
const EdgeTriangleIteratorHelper<T>& other
) const {
return Base::operator-(other);
}
#endif

} // namespace andres::graph::detail
// \endcond



#endif // #ifndef ANDRES_GRAPH_DETAIL_GRAPH_HXX
