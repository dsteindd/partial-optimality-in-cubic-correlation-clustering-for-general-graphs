#include <stdexcept>
#include <vector>

#include "andres/graph/max-flow.hxx"
#include "andres/graph/digraph.hxx"

namespace {
    inline void test(const bool &pred) {
        if (!pred) throw std::runtime_error("Test failed.");
    }

    struct SubgraphMask1 {
        [[nodiscard]] static bool vertex(const size_t /*unused*/) { return true; }

        [[nodiscard]] static bool edge(const size_t e) { return e != 2; }
    };

    struct SubgraphMask2 {
        [[nodiscard]] static bool vertex(const size_t /*unused*/) { return true; }

        [[nodiscard]] static bool edge(const size_t e) { return e != 3; }
    };

    struct SubgraphMask3 {
        [[nodiscard]] static bool vertex(const size_t v) { return v != 1 && v != 3; }

        [[nodiscard]] static bool edge(const size_t e) { return e != 0 && e != 2 && e != 4 && e != 5; }
    };

// "incomplete" mask
    struct SubgraphMask4 {
        [[nodiscard]] static bool vertex(const size_t v) { return v != 3; }

        [[nodiscard]] static bool edge(const size_t /*unused*/) { return true; }
    };

    void testPushRelabel() {
        using Digraph = andres::graph::Digraph<>;
        using Flow = double;
        using MaxFlowPushRelabel = andres::graph::MaxFlowPushRelabel<Digraph, Flow>;

        // define graph
        Digraph digraph;
        digraph.insertVertices(6);
        digraph.insertEdge(0, 1);
        digraph.insertEdge(0, 2);
        digraph.insertEdge(1, 3);
        digraph.insertEdge(2, 4);
        digraph.insertEdge(3, 4);
        digraph.insertEdge(3, 5);
        digraph.insertEdge(4, 5);

        // define edge weights
        std::vector<double> edgeWeights(digraph.numberOfEdges());
        edgeWeights[0] = 20;
        edgeWeights[1] = 15;
        edgeWeights[2] = 10;
        edgeWeights[3] = 5;
        edgeWeights[4] = 5;
        edgeWeights[5] = 8;
        edgeWeights[6] = 10;

        // define source and sink vertex
        size_t const sourceVertexIndex = 0;
        size_t const sinkVertexIndex = 5;

        MaxFlowPushRelabel maxFlowPushRelabel(
                digraph,
                edgeWeights.begin(),
                sourceVertexIndex,
                sinkVertexIndex
        );

        test(maxFlowPushRelabel.flow(0) == 10);
        test(maxFlowPushRelabel.flow(1) == 5);
        test(maxFlowPushRelabel.flow(2) == 10);
        test(maxFlowPushRelabel.flow(3) == 5);
        test(maxFlowPushRelabel.flow(4) == 5);
        test(maxFlowPushRelabel.flow(5) == 5);
        test(maxFlowPushRelabel.flow(6) == 10);
        test(maxFlowPushRelabel.maxFlow() == 15);

        // with subgraph masks

        maxFlowPushRelabel(
                digraph,
                SubgraphMask1(),
                edgeWeights.begin(),
                sourceVertexIndex,
                sinkVertexIndex
        );

        test(maxFlowPushRelabel.flow(0) == 0);
        test(maxFlowPushRelabel.flow(1) == 5);
        test(maxFlowPushRelabel.flow(2) == 0);
        test(maxFlowPushRelabel.flow(3) == 5);
        test(maxFlowPushRelabel.flow(4) == 0);
        test(maxFlowPushRelabel.flow(5) == 0);
        test(maxFlowPushRelabel.flow(6) == 5);
        test(maxFlowPushRelabel.maxFlow() == 5);

        maxFlowPushRelabel(
                digraph,
                SubgraphMask2(),
                edgeWeights.begin(),
                sourceVertexIndex,
                sinkVertexIndex
        );

        test(maxFlowPushRelabel.flow(0) == 10);
        test(maxFlowPushRelabel.flow(1) == 0);
        test(maxFlowPushRelabel.flow(2) == 10);
        test(maxFlowPushRelabel.flow(3) == 0);
        test(maxFlowPushRelabel.flow(4) == 5);
        test(maxFlowPushRelabel.flow(5) == 5);
        test(maxFlowPushRelabel.flow(6) == 5);
        test(maxFlowPushRelabel.maxFlow() == 10);

        maxFlowPushRelabel(
                digraph,
                SubgraphMask3(),
                edgeWeights.begin(),
                sourceVertexIndex,
                sinkVertexIndex
        );

        test(maxFlowPushRelabel.flow(0) == 0);
        test(maxFlowPushRelabel.flow(1) == 5);
        test(maxFlowPushRelabel.flow(2) == 0);
        test(maxFlowPushRelabel.flow(3) == 5);
        test(maxFlowPushRelabel.flow(4) == 0);
        test(maxFlowPushRelabel.flow(5) == 0);
        test(maxFlowPushRelabel.flow(6) == 5);
        test(maxFlowPushRelabel.maxFlow() == 5);

        maxFlowPushRelabel.clear();

        maxFlowPushRelabel(
                digraph,
                SubgraphMask4(),
                edgeWeights.begin(),
                sourceVertexIndex,
                sinkVertexIndex
        );

        test(maxFlowPushRelabel.flow(0) == 0);
        test(maxFlowPushRelabel.flow(1) == 5);
        test(maxFlowPushRelabel.flow(2) == 0);
        test(maxFlowPushRelabel.flow(3) == 5);
        test(maxFlowPushRelabel.flow(4) == 0);
        test(maxFlowPushRelabel.flow(5) == 0);
        test(maxFlowPushRelabel.flow(6) == 5);
        test(maxFlowPushRelabel.maxFlow() == 5);

        maxFlowPushRelabel.clear();

    }

    void testPushRelabelSimpleGraphs() {
        using Digraph = andres::graph::Digraph<>;
        using Flow = double;
        using MaxFlowPushRelabel = andres::graph::MaxFlowPushRelabel<Digraph, Flow>;

        {
            // define graph
            Digraph digraph;
            digraph.insertVertices(5);
            digraph.insertEdge(0, 1);
            digraph.insertEdge(0, 2);
            digraph.insertEdge(3, 4);

            // define edge weights
            std::vector<double> edgeWeights(digraph.numberOfEdges());
            edgeWeights[0] = 20;
            edgeWeights[1] = 15;
            edgeWeights[2] = 10;

            // define source and sink vertex
            size_t const sourceVertexIndex = 0;
            size_t const sinkVertexIndex = 4;

            MaxFlowPushRelabel const maxFlowPushRelabel(
                    digraph,
                    edgeWeights.begin(),
                    sourceVertexIndex,
                    sinkVertexIndex
            );

            test(maxFlowPushRelabel.flow(0) == 0);
            test(maxFlowPushRelabel.flow(1) == 0);
            test(maxFlowPushRelabel.flow(2) == 0);
            test(maxFlowPushRelabel.maxFlow() == 0);
        }

        {
            // define graph
            Digraph digraph;
            digraph.insertVertices(5);
            digraph.insertEdge(0, 1);
            digraph.insertEdge(0, 2);
            digraph.insertEdge(3, 4);
            digraph.insertEdge(2, 3);

            // define edge weights
            std::vector<double> edgeWeights(digraph.numberOfEdges());
            edgeWeights[0] = 20;
            edgeWeights[1] = 15;
            edgeWeights[2] = 10;
            edgeWeights[3] = 5;

            // define source and sink vertex
            size_t const sourceVertexIndex = 0;
            size_t const sinkVertexIndex = 4;

            MaxFlowPushRelabel const maxFlowPushRelabel(
                    digraph,
                    edgeWeights.begin(),
                    sourceVertexIndex,
                    sinkVertexIndex
            );

            test(maxFlowPushRelabel.flow(0) == 0);
            test(maxFlowPushRelabel.flow(1) == 5);
            test(maxFlowPushRelabel.flow(2) == 5);
            test(maxFlowPushRelabel.flow(3) == 5);
            test(maxFlowPushRelabel.maxFlow() == 5);
        }

    }
}

int main() { // NOLINT(*-exception-escape)
    testPushRelabel();
    testPushRelabelSimpleGraphs();

    return 0;
}