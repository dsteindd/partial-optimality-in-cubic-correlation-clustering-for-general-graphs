#pragma once
#ifndef DSCC_PARTITION_INSTANCE_HXX
#define DSCC_PARTITION_INSTANCE_HXX

#include "andres/graph/triangle-graph.hxx"
#include "andres/graph/components.hxx"
#include "dscc/instance-helpers.hxx"
#include "random"

namespace dscc::partition {

    inline
    size_t
    indexOfEdge(size_t u, size_t v) {
        assert(u > v);
        return u * (u - 1) / 2 + v;
    }

    inline
    size_t
    indexOfTriangle(size_t u, size_t v, size_t w) {
        assert (u > v && v > w);

        return u * (u - 1) * (u - 2) / 6 + v * (v - 1) / 2 + w;
    }

    inline
    void
    addConnectedComponent(
            andres::graph::TriangleGraph<> &graph,
            double edgePercentage,
            size_t startIndex,
            size_t exclusiveEndIndex,
            size_t seed
    ) {

        std::default_random_engine generator(seed);
        std::uniform_real_distribution uniformRealDistribution(0.0, 1.0);

        for (size_t u = startIndex; u < exclusiveEndIndex; ++u) {
            for (size_t v = startIndex; v < u; ++v) {
                if (uniformRealDistribution(generator) < edgePercentage) {
                    graph.insertEdge(u, v);
                }
            }
        }

        andres::graph::ComponentsByPartition<andres::graph::TriangleGraph<>> componentsByPartition;
        componentsByPartition.build(graph);

        for (size_t u = startIndex; u < exclusiveEndIndex; ++u) {
            for (size_t v = startIndex; v < u; ++v) {
                if (!componentsByPartition.areConnected(u, v)) {
                    graph.insertEdge(u, v);
                    componentsByPartition.build(graph);
                }
            }
        }
    }

    template<class T>
    inline
    dscc::Instance<T>
    createInstance( // NOLINT(*-function-cognitive-complexity)
            size_t numberOfPoints,
            size_t seed,
            double alpha,
            double beta,
            double sigma,
            double edgePercentage,
            double scale
    ) {
        if (numberOfPoints % 8 != 0)
            throw std::runtime_error("Number of Points for the Partition Instance must be divisible by 8.");

        size_t const clusterSize1 = numberOfPoints / 8;
        size_t const clusterSize2 = numberOfPoints / 4;
        size_t const clusterSize3 = numberOfPoints / 4;
        size_t const clusterSize4 = 3 * numberOfPoints / 8;

        std::vector<size_t> partitionNumber(numberOfPoints);
        for (size_t i = 0; i < clusterSize1; ++i) {
            partitionNumber[i] = 0;
        }
        for (size_t i = clusterSize1; i < clusterSize1 + clusterSize2; ++i) {
            partitionNumber[i] = 1;
        }
        for (size_t i = clusterSize1 + clusterSize2; i < clusterSize1 + clusterSize2 + clusterSize3; ++i) {
            partitionNumber[i] = 2;
        }
        for (size_t i = clusterSize1 + clusterSize2 + clusterSize3; i < numberOfPoints; ++i) {
            partitionNumber[i] = 3;
        }

        std::default_random_engine generator(seed);
        std::normal_distribution<double> joinDistribution(-1 + alpha, sigma);
        std::normal_distribution<double> cutDistribution(+1 - alpha, sigma);

        std::vector<double> edgeCostsComplete(numberOfPoints * (numberOfPoints - 1) / 2);
        std::vector<double> triangleCostsComplete(numberOfPoints * (numberOfPoints - 1) * (numberOfPoints - 2) / 6);

        for (size_t u = 0; u < numberOfPoints; ++u) {
            for (size_t v = 0; v < u; ++v) {
                if (partitionNumber[u] == partitionNumber[v]) {
                    edgeCostsComplete[indexOfEdge(u, v)] = joinDistribution(generator);
                } else {
                    edgeCostsComplete[indexOfEdge(u, v)] = cutDistribution(generator);
                }

                for (size_t w = 0; w < v; ++w) {
                    if ((partitionNumber[u] == partitionNumber[v]) && (partitionNumber[v] == partitionNumber[w])) {
                        triangleCostsComplete[indexOfTriangle(u, v, w)] = joinDistribution(generator);
                    } else {
                        triangleCostsComplete[indexOfTriangle(u, v, w)] = cutDistribution(generator);
                    }
                }
            }
        }

        andres::graph::TriangleGraph<> graph(numberOfPoints);
        addConnectedComponent(graph, edgePercentage, 0, clusterSize1, seed);
        addConnectedComponent(graph, edgePercentage, clusterSize1, clusterSize1 + clusterSize2, seed);
        addConnectedComponent(graph, edgePercentage, clusterSize1 + clusterSize2,
                              clusterSize1 + clusterSize2 + clusterSize3, seed);
        addConnectedComponent(graph, edgePercentage, clusterSize1 + clusterSize2 + clusterSize3,
                              clusterSize1 + clusterSize2 + clusterSize3 + clusterSize4, seed);

        std::uniform_real_distribution uniformRealDistribution(0.0, 1.0);

        for (size_t u = 0; u < numberOfPoints; ++u) {
            for (size_t v = 0; v < u; ++v) {
                if ((partitionNumber[u] != partitionNumber[v]) &&
                    (uniformRealDistribution(generator) < edgePercentage)) {
                    graph.insertEdge(u, v);
                }
            }
        }

        std::vector<T> edgeCosts(graph.numberOfEdges());
        std::vector<T> triangleCosts(graph.numberOfTriangles());
        for (size_t edgeIndex = 0; edgeIndex < graph.numberOfEdges(); ++edgeIndex) {
            size_t u = graph.vertexOfEdge(edgeIndex, 0);
            size_t v = graph.vertexOfEdge(edgeIndex, 1);

            if (u < v)
                std::swap(u, v);

            edgeCosts[edgeIndex] = dscc::scaleValue<T>(edgeCostsComplete[indexOfEdge(u, v)] * (1 - beta), scale);
        }

        for (size_t triangleIndex = 0; triangleIndex < graph.numberOfTriangles(); ++triangleIndex) {
            size_t const u = graph.vertexOfTriangle(triangleIndex, 0);
            size_t const v = graph.vertexOfTriangle(triangleIndex, 1);
            size_t const w = graph.vertexOfTriangle(triangleIndex, 2);

            triangleCosts[triangleIndex] = dscc::scaleValue<T>(triangleCostsComplete[indexOfTriangle(w, v, u)] * beta,
                                                               scale);
        }

        Instance<T> instance;
        instance.graph = graph;
        instance.edgeCosts = edgeCosts;
        instance.triangleCosts = triangleCosts;

        return instance;

//        return dscc::Instance<T>(graph, edgeCosts, triangleCosts);
    }
}


#endif //DSCC_PARTITION_INSTANCE_HXX
