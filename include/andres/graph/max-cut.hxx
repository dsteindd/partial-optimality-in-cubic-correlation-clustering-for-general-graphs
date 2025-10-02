#pragma once
#ifndef MAX_CUT_HXX
#define MAX_CUT_HXX

#include "andres/graph/triangle-graph.hxx"

#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/graph_traits.hpp>
#include <boost/graph/one_bit_color_map.hpp>
#include <boost/graph/stoer_wagner_min_cut.hpp>
#include <boost/property_map/property_map.hpp>
#include <boost/typeof/typeof.hpp>

namespace andres::graph {
    template<class T>
    T
    computeMaxCut(
            andres::graph::TriangleGraph<> const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<T> const &triangleCosts,
            std::set<size_t> const &subset
    ) {
        std::map<size_t, size_t> vertexTranslation;
        size_t index = 0;
        for (auto element: subset) {
            vertexTranslation[element] = index;
            index++;
        }

        struct edge_t {  // NOLINT(*-identifier-naming)
            size_t first;
            size_t second;
        };

        using undirected_graph = boost::adjacency_list<boost::vecS, boost::vecS, boost::undirectedS,
                boost::no_property, boost::property<boost::edge_weight_t, T> >;
        using weight_map_type = typename boost::property_map<undirected_graph, boost::edge_weight_t>::type;
        using weight_type = typename boost::property_traits<weight_map_type>::value_type;

        std::vector<edge_t> edges;
        std::vector<weight_type> ws;

        for (size_t edgeIndex = 0; edgeIndex < graph.numberOfEdges(); ++edgeIndex) {
            size_t const u = graph.vertexOfEdge(edgeIndex, 0);
            size_t const v = graph.vertexOfEdge(edgeIndex, 1);

            if ((subset.find(u) == subset.end()) || (subset.find(v) == subset.end()))
                continue;

            weight_type edgeCost = 0;
            edgeCost += -2 * edgeCosts[edgeIndex];
            for (size_t j = 0; j < graph.numberOfEdgeTriangles(edgeIndex); ++j) {
                size_t const otherVertex = graph.triangleVertexOfEdge(edgeIndex, j);
                size_t const triangleIndex = graph.triangleOfEdge(edgeIndex, j);

                if ((subset.find(otherVertex) == subset.end()))
                    continue;

                edgeCost += -triangleCosts[triangleIndex];
            }

            ws.push_back(edgeCost);
            edges.push_back({vertexTranslation[u], vertexTranslation[v]});
        }

        undirected_graph g(edges.begin(), edges.end(), ws.begin(), subset.size(), edges.size());

        T w = boost::stoer_wagner_min_cut(g, get(boost::edge_weight, g));

        return -w / 2;
    }
}

#endif //#ifndef MAX_CUT_HXX
