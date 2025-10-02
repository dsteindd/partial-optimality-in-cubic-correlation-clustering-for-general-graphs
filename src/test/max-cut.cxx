#include "stdexcept"
#include "andres/graph/max-cut.hxx"

namespace {
    void test(bool condition) {
        if (!condition)
            throw std::logic_error("Error in 'min-cut' tests.");
    }

    template<class T = double>
    inline
    void
    testSimpleGraphContiguousIndices() {
        using Graph = andres::graph::TriangleGraph<>;

        Graph graph(3);
        graph.insertEdge(0, 1);
        graph.insertEdge(1, 2);
        graph.insertEdge(0, 2);

        std::vector<T> const edgeCosts{
                -2, -3, -4
        };
        std::vector<T> const triangleCosts{
                -1
        };

        std::set<size_t> const subset{0, 1, 2};

        T maxCutValue = computeMaxCut(
                graph,
                edgeCosts,
                triangleCosts,
                subset
        );

        test(maxCutValue == -6);
    }

    template<class T = double>
    inline
    void
    testSimpleGraph() {
        using Graph = andres::graph::TriangleGraph<>;

        Graph graph(5);
        graph.insertEdge(0, 1);
        graph.insertEdge(1, 2);
        graph.insertEdge(2, 3);
        graph.insertEdge(3, 1);
        graph.insertEdge(3, 4);

        std::vector<T> const edgeCosts{
                -1, -2, -3, -4, -5
        };
        std::vector<T> const triangleCosts{
                -1
        };
        std::set<size_t> const subset{1, 2, 3};

        T maxCutValue = computeMaxCut(
                graph,
                edgeCosts,
                triangleCosts,
                subset
        );

        test(maxCutValue == -6);
    }
}

int main(){ // NOLINT(*-exception-escape)
    testSimpleGraphContiguousIndices();
    testSimpleGraph();


    return 0;
}