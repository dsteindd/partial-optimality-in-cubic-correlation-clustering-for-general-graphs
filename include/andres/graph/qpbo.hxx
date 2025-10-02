#pragma once
#ifndef QPBO_HXX
#define QPBO_HXX

#include <set>
#include <vector>

#include "andres/graph/qpbo-problem.hxx"
#include "digraph.hxx"
#include "max-flow.hxx"


namespace andres::graph::qpbo {

    template<class T>
    inline
    void transformQPBOToMaxFlowProblem(
            QPBOProblem<T> problem,
            Digraph<> &digraph,
            std::vector<T> &edgeWeights,
            size_t &sourceVertexIndex,
            size_t &sinkVertexIndex,
            T &constant
    ) {
        edgeWeights.resize(problem.numberOfVertices() + (problem.numberOfVertices() - 1) * problem.numberOfVertices() / 2);

        // all variables of qpbo plus sink and source
        const size_t numberOfVertices = problem.numberOfVertices() + 2;

        using Rational = T;

        constant = problem.constant();

        // define graph
        digraph.insertVertices(numberOfVertices);

        // define source and sink vertex
        sourceVertexIndex = 0;
        sinkVertexIndex = numberOfVertices - 1;

        // prevVertex to prevVertex costs
        for (size_t p = 1; p < numberOfVertices - 1; ++p) {
            for (size_t q = p + 1; q < numberOfVertices - 1; ++q) {
                Rational edgeCost = -problem.edgeCost(q - 1, p - 1);
                assert(edgeCost >= 0);

                if (edgeCost > 0) {
                    digraph.insertEdge(p, q);
                    edgeWeights[digraph.numberOfEdges() - 1] = edgeCost;
                }
            }
        }

        for (size_t p = 1; p < numberOfVertices - 1; ++p) {
            Rational adjustedCost = problem.vertexCost(p - 1);
            for (size_t q = p + 1; q < numberOfVertices - 1; ++q) {
                adjustedCost += problem.edgeCost(q - 1, p - 1);
            }

            if (adjustedCost < 0) {
                // source connection
                digraph.insertEdge(sourceVertexIndex, p);
                edgeWeights[digraph.numberOfEdges() - 1] = -adjustedCost;
                constant += adjustedCost;

            } else if (adjustedCost > 0) {
                // sink connection
                digraph.insertEdge(p, sinkVertexIndex);
                edgeWeights[digraph.numberOfEdges() - 1] = adjustedCost;
            }
        }

        edgeWeights.resize(digraph.numberOfEdges());
    }


    template<class T, class MaxFlowSolver = andres::graph::MaxFlowPushRelabel<andres::graph::Digraph<>, T>>
    inline
    T solveSubmodularQPBO(
            QPBOProblem<T> &problem
    ) {
        andres::graph::Digraph digraph;
        std::vector<T> edgeWeights;
        size_t sourceVertexIndex = 0;
        size_t sinkVertexIndex = 0;
        T constant;

        transformQPBOToMaxFlowProblem(
                problem,
                digraph,
                edgeWeights,
                sourceVertexIndex,
                sinkVertexIndex,
                constant
        );

        MaxFlowSolver maxFlowSolver(
                digraph,
                edgeWeights.begin(),
                sourceVertexIndex,
                sinkVertexIndex
                );

        const T maxFlow = maxFlowSolver.maxFlow();

        return constant + maxFlow;
    }
}


#endif // #ifndef QPBO_HXX
