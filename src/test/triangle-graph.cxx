#include "stdexcept"
#include "andres/graph/triangle-graph.hxx"

namespace {
    using Graph = andres::graph::TriangleGraph<>;

    void test(bool condition) {
        if (!condition) {
            throw std::logic_error("Error in test.");
        }
    }

    void testVertexInsertion() {
        Graph graph(1);
        test(graph.numberOfVertices() == 1);
        test(graph.numberOfEdges() == 0);
        test(graph.numberOfTriangles() == 0);

        graph.insertVertex();
        test(graph.numberOfVertices() == 2);
        size_t edge0 = graph.insertEdge(0, 1);
        test(graph.numberOfEdges() == 1);
        test(graph.numberOfTriangles() == 0);

        graph.insertVertex();
        test(graph.numberOfVertices() == 3);
        test(graph.numberOfEdges() == 1);
        test(graph.numberOfTriangles() == 0);
        test(graph.numberOfEdgeTriangles(edge0) == 0);

        size_t edge1 = graph.insertEdge(1, 2);
        test(graph.numberOfVertices() == 3);
        test(graph.numberOfEdges() == 2);
        test(graph.numberOfTriangles() == 0);
        test(graph.numberOfEdgeTriangles(edge0) == 0);
        test(graph.numberOfEdgeTriangles(edge1) == 0);

        size_t edge2 = graph.insertEdge(0, 2);
        test(graph.numberOfVertices() == 3);
        test(graph.numberOfEdges() == 3);
        test(graph.numberOfTriangles() == 1);

        test(graph.numberOfEdgeTriangles(edge0) == 1);
        test(graph.numberOfEdgeTriangles(edge1) == 1);
        test(graph.numberOfEdgeTriangles(edge2) == 1);
    }

    void testStarGraphConstruction(size_t n) {
        test(n >= 3);

        Graph graph(n + 1);

        for (size_t i = 0; i < n; ++i) {
            graph.insertEdge(n, i);
        }

        for (size_t i = 0; i < n; ++i) {
            graph.insertEdge(i % n, (i + 1) % n);
        }

        test(graph.numberOfEdges() == 2 * n);
        test(graph.numberOfTriangles() == n);

        for (size_t i = 0; i < n; ++i) {
            auto edge = graph.findEdge(i % n, (i + 1) % n);
            test(edge.first);

            test(graph.numberOfEdgeTriangles(edge.second) == 1);
        }

        for (size_t i = 0; i < n; ++i) {
            auto edge = graph.findEdge(n, i);
            test(edge.first);

            test(graph.numberOfEdgeTriangles(edge.second) == 2);
        }
    }

    void testStarGraphEdgeRemoval(size_t n) {
        test(n >= 3);

        Graph graph(n + 1);

        for (size_t i = 0; i < n; ++i) {
            graph.insertEdge(n, i);
            graph.insertEdge(i % n, (i + 1) % n);
        }

        auto edge = graph.findEdge(0, n);

        // remove edge central node to first outer node
        graph.eraseEdge(edge.second);

        test(graph.numberOfVertices() == n + 1);
        test(graph.numberOfEdges() == 2 * n - 1);
        test(graph.numberOfTriangles() == n - 2);
    }

    void testStarGraphEdgeRemovalTwice(size_t n) {
        test(n >= 3);

        Graph graph(n + 1);

        for (size_t i = 0; i < n; ++i) {
            graph.insertEdge(n, i);
            graph.insertEdge(i % n, (i + 1) % n);
        }

        auto edge = graph.findEdge(0, n);

        // remove edge central node to first outer node
        graph.eraseEdge(edge.second);

        test(graph.numberOfVertices() == n + 1);
        test(graph.numberOfEdges() == 2 * n - 1);
        test(graph.numberOfTriangles() == n - 2);

        auto edge2 = graph.findEdge(1, n);

        graph.eraseEdge(edge2.second);

        test(graph.numberOfVertices() == n + 1);
        test(graph.numberOfEdges() == 2 * n - 2);
        test(graph.numberOfTriangles() == n - 3);

    }

    void testSimpleGraphEdgeRemoval() {
        Graph graph(3);
        size_t const edge01 = graph.insertEdge(0, 1);
        graph.insertEdge(1, 2);
        graph.insertEdge(0, 2);

        test(graph.numberOfTriangles() == 1);

        graph.eraseEdge(edge01);

        size_t const edge02 = graph.findEdge(0, 2).second;
        size_t const edge12 = graph.findEdge(1, 2).second;

        test(graph.numberOfEdgeTriangles(edge02) == 0);
        test(graph.numberOfEdgeTriangles(edge12) == 0);
        test(graph.numberOfTriangles() == 0);
    }

    void testStarGraphVertexRemoval(size_t n) {
        test(n >= 3);

        Graph graph(n + 1);

        for (size_t i = 0; i < n; ++i) {
            graph.insertEdge(n, i);
            graph.insertEdge(i % n, (i + 1) % n);
        }

        // remove central node
        graph.eraseVertex(n);

        test(graph.numberOfVertices() == n);
        test(graph.numberOfEdges() == n);
        test(graph.numberOfTriangles() == 0);
    }

    void testStarGraphMergeVerticesOuter(size_t n, size_t vertexIndex = 0) {
        test(n >= 3);
        test(vertexIndex < n);

        Graph graph(n + 1);

        for (size_t i = 0; i < n; ++i) {
            graph.insertEdge(n, i);
            graph.insertEdge(i % n, (i + 1) % n);
        }

        // merge two nodes not containing the center
        graph.mergeVertices(vertexIndex, (vertexIndex + 1) % n);

        // vertexIndex0 is mergedIndex
        // vertexIndex1 is index n, so the center node

        size_t mergeNode = vertexIndex;
        size_t centralNode = (vertexIndex + 1) % n;

        if (mergeNode > centralNode)
            std::swap(mergeNode, centralNode);

        test(graph.numberOfVertices() == n);
        test(graph.numberOfEdges() == 2 * n - 2);
        test(graph.numberOfTriangles() == n - 1);

        // test edges that contain the center node
        for (size_t i = 0; i < n; ++i) {
            if (i != centralNode)
                test(graph.findEdge(centralNode, i).first);
        }
        // test edges that are not connected to the center node
        for (size_t i = 0; i < mergeNode; ++i) {
            test(graph.findEdge(i, (i + 1) % n).first);
        }
        test(graph.findEdge(mergeNode, (mergeNode + 2) % n).first);
        for (size_t i = (mergeNode + 2) % n; i < n; ++i) {
            test(graph.findEdge(i, (i + 1) % n).first);
        }
    }

    void testStarGraphMergeVerticesInner(size_t n, size_t mergeIndex = 0) {
        test(n >= 3);
        test(mergeIndex < n);

        Graph graph(n + 1);

        for (size_t i = 0; i < n; ++i) {
            graph.insertEdge(n, i);
            graph.insertEdge(i % n, (i + 1) % n);
        }

        // merge the center node with one outer node
        graph.mergeVertices(mergeIndex, n);

        test(graph.numberOfVertices() == n);
        test(graph.numberOfEdges() == 2 * n - 3);
        test(graph.numberOfTriangles() == n - 2);

        // 0 is the merge index
        // n is the last index, so there are no interchanged indices

        // test edges
        for (size_t i = 0; i < n - 1; ++i) {
            if (i != mergeIndex)
                test(graph.findEdge(mergeIndex, i).first);
        }
        for (size_t i = 0; i < n - 2; ++i) {
            if ((i != mergeIndex) && ((i + 1) != mergeIndex))
                test(graph.findEdge(i, i + 1).first);
        }

        // test that each edge has exactly one triangle if it does not contain the merge node and two otherwise
        for (size_t edgeIndex = 0; edgeIndex < graph.numberOfEdges(); ++edgeIndex) {
            size_t const u = graph.vertexOfEdge(edgeIndex, 0);
            size_t const v = graph.vertexOfEdge(edgeIndex, 1);

            if ((u != mergeIndex) && (v != mergeIndex))
                test(graph.numberOfEdgeTriangles(edgeIndex) == 1);
            else {
                if ((u != 1) && (u != n - 1) && (v != 1) && (v != n - 1))
                    test(graph.numberOfEdgeTriangles(edgeIndex) == 2);
                else
                    test(graph.numberOfEdgeTriangles(edgeIndex) == 1);
            }
        }

        for (size_t i = 1; i < n - 1; ++i) {
            auto triangleFound = graph.findTriangle(0, i, i + 1);
            test(triangleFound.first);
        }
    }

}

int main(){ // NOLINT(*-exception-escape)
    testVertexInsertion();
    testStarGraphConstruction(10);
    testStarGraphConstruction(50);

    testSimpleGraphEdgeRemoval();

    testStarGraphEdgeRemoval(10);
    testStarGraphEdgeRemoval(50);

    testStarGraphEdgeRemovalTwice(10);
    testStarGraphEdgeRemovalTwice(50);

    testStarGraphVertexRemoval(10);
    testStarGraphVertexRemoval(50);

    testStarGraphMergeVerticesOuter(10, 0);
    testStarGraphMergeVerticesOuter(50, 0);
    testStarGraphMergeVerticesOuter(10, 5);
    testStarGraphMergeVerticesOuter(50, 5);

    testStarGraphMergeVerticesInner(10);
    testStarGraphMergeVerticesInner(50);

    return 0;
}