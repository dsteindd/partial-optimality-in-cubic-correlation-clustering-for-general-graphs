#include <vector>
#include <stdexcept>

#include "andres/graph/qpbo-problem.hxx"

namespace {
    inline void test(const bool condition) {
        if (!condition) throw std::logic_error("test failed.");
    }

    void testCostSettingForProblemWithoutPersistency(size_t numberOfVariables) {
        using Problem = andres::graph::QPBOProblem<long>;
        using Graph = andres::graph::TriangleGraph<>;

        std::vector<long> edgeCosts(numberOfVariables * (numberOfVariables - 1) / 2);

        Graph graph(numberOfVariables);

        for (size_t u = 0; u < numberOfVariables; ++u) {
            for (size_t v = 0; v < u; ++v) {
                graph.insertEdge(u, v);

                auto edge = graph.findEdge(u, v);
                edgeCosts[edge.second] = 10 * static_cast<long>(u) + static_cast<long>(v) + 2;
            }
        }

        Problem const problem(graph, edgeCosts, {}, {});

        test(problem.numberOfVertices() == numberOfVariables);
        test(problem.constant() == 0);

        for (size_t v = 0; v < numberOfVariables; ++v) {
            long cost = 0;

            for (size_t j = 0; j < graph.numberOfEdgesFromVertex(v); ++j) {
                auto edgeIndex = graph.edgeFromVertex(v, j);

                cost += edgeCosts[edgeIndex];
            }

            test(problem.vertexCost(v) == cost);
        }

        for (size_t u = 0; u < numberOfVariables; ++u) {
            for (size_t v = 0; v < u; ++v) {
                auto edge = graph.findEdge(u, v);

                test(problem.edgeCost(u, v) == -2 * edgeCosts[edge.second]);
            }
        }
    }
}

int main() { // NOLINT(*-exception-escape)
    testCostSettingForProblemWithoutPersistency(10);

    return 0;
}