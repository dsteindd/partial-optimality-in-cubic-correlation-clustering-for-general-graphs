#pragma once
#ifndef ANDRES_GRAPH_SUBGRAPH_HXX
#define ANDRES_GRAPH_SUBGRAPH_HXX


namespace andres::graph {

/// An entire graph.
    template<class T = std::size_t>
    struct DefaultSubgraphMask {
        using Value = T;

        bool vertex(const Value /*unused*/) const { return true; }

        bool edge(const Value  /*unused*/) const { return true; }
    };

} // namespace andres::graph


#endif // #ifndef ANDRES_GRAPH_SUBGRAPH_HXX
