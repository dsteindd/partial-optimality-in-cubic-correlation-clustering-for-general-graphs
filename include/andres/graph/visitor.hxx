#pragma once
#ifndef ANDRES_GRAPH_VISITOR_HXX
#define ANDRES_GRAPH_VISITOR_HXX

#include <cstddef>
#include <iostream>


namespace andres::graph {

/// Visitors can be used to follow the indices of vertices and edges.
///
/// These indices change due to the insetion and removal of vertices and edges.
///
    template<class S = std::size_t>
    struct IdleGraphVisitor {
        typedef S size_type;

        IdleGraphVisitor() = default;

        void insertVertex(const size_type) const {}

        void insertVertices(const size_type, const size_type) const {}

        void eraseVertex(const size_type) const {}

        void relabelVertex(const size_type, const size_type) const {}

        void insertEdge(const size_type) const {}

        void eraseEdge(const size_type) const {}

        void relabelEdge(const size_type, const size_type) const {}
    };

/// Visitors can be used to follow the indices of vertices and edges.
///
/// These indices change due to the insertion and removal of vertices and edges.
///
    template<class S = std::size_t>
    struct VerboseGraphVisitor {
        typedef S size_type;

        VerboseGraphVisitor() = default;

        void insertVertex(const size_type a) const { std::cout << "inserting vertex " << a << std::endl; }

        void insertVertices(const size_type a, const size_type n) const {
            std::cout << "inserting " << n << " vertices, starting from index " << a << std::endl;
        }

        void eraseVertex(const size_type a) const { std::cout << "removing vertex " << a << std::endl; }

        void relabelVertex(const size_type a, const size_type b) const {
            std::cout << "relabeling vertex " << a << ". new label is " << b << std::endl;
        }

        void insertEdge(const size_type a) const { std::cout << "inserting vertex " << a << std::endl; }

        void eraseEdge(const size_type a) const { std::cout << "removing vertex " << a << std::endl; }

        void relabelEdge(const size_type a, const size_type b) const {
            std::cout << "relabeling vertex " << a << ". new label is " << b << std::endl;
        }
    };

} // namespace andres::graph


#endif // #ifndef ANDRES_GRAPH_VISITOR_HXX
