#pragma once
#ifndef DSCC_K_NEIGHBOR_GRAPH_HXX
#define DSCC_K_NEIGHBOR_GRAPH_HXX

#include "dscc/math.hxx"
#include "andres/graph/triangle-graph.hxx"
#include "queue"

namespace dscc {
    /// This class is used to sort all points in ascending order of distance to a specific point.
    /// \tparam R Distance type.
    /// \tparam D Dimension.
    template<class R, size_t D>
    class NearestComparator {
    public:
        NearestComparator(
                std::vector<dscc::Point<R, D>> const &points,
                size_t const &current
        ) :
                current_(current),
                points_(points) {};

        bool operator()(size_t const i, size_t const j) {
            R firstDistance = dscc::distance(points_[current_], points_[i]);
            R secondDistance = dscc::distance(points_[current_], points_[j]);

            if (firstDistance == secondDistance)
                return j < i;
            return firstDistance > secondDistance;
        }

    private:
        size_t const &current_; // NOLINT(*-avoid-const-or-ref-data-members)
        std::vector<dscc::Point<R, D>> const &points_; // NOLINT(*-avoid-const-or-ref-data-members)
    };

    /// This class is used to sort all points in descending order of distance to a specific point.
    /// \tparam R Distance type.
    /// \tparam D Dimension.
    template<class R, size_t D>
    class FarthestComparator {
    public:
        FarthestComparator(
                std::vector<dscc::Point<R, D>> const &points,
                size_t const &current
        ) :
                current_(current),
                points_(points) {};

        bool operator()(size_t const i, size_t const j) {
            R firstDistance = dscc::distance(points_[current_], points_[i]);
            R secondDistance = dscc::distance(points_[current_], points_[j]);

            if (firstDistance == secondDistance)
                return j > i;
            return firstDistance < secondDistance;
        }

    private:
        size_t const &current_; // NOLINT(*-avoid-const-or-ref-data-members)
        std::vector<dscc::Point<R, D>> const &points_; // NOLINT(*-avoid-const-or-ref-data-members)
    };

    /// This function inserts into a graph k neighbors, given by Comparator. Comparator is a class that sorts points
    /// given an anchor point 'from'.
    /// \tparam R Distance type.
    /// \tparam D Dimension.
    /// \tparam Comparator A comparator that is used to sort points according to distance to an anchor 'from'
    /// \param graph The graph to insert the neighbors into.
    /// \param points Points of a point cloud.
    /// \param k Number of neighbors to insert.
    template<class R=double, size_t D = 2, class Comparator>
    inline
    void
    insertKNeighbors(
            andres::graph::TriangleGraph<> &graph,
            std::vector<dscc::Point<R, D>> const &points,
            size_t const &k
    ) {
        for (size_t from = 0; from < graph.numberOfVertices(); ++from) {
            Comparator comparator(points, from);
            std::priority_queue<size_t, std::vector<size_t>, Comparator> queue(comparator);

            for (size_t j = 0; j < graph.numberOfVertices(); ++j) {
                if (from == j)
                    continue;

                queue.push(j);
            }

            for (size_t toIndex = 0; toIndex < k; ++toIndex) {
                size_t to = queue.top();
                queue.pop();

                graph.insertEdge(from, to);

                if (queue.empty())
                    break;
            }
        }
    }

    /// This function builds a graph that allows access to triangles and contains for each point an edge to the
    /// k farthest neighbors.
    /// \tparam R Distance type.
    /// \tparam D Dimension.
    /// \param points D-dimensional points.
    /// \param k Number of neighbors.
    /// \return A graph that allows access to triangles and for each point the k farthest neighbors.
    template<class R=double, size_t D = 2>
    inline
    andres::graph::TriangleGraph<>
    buildKFarthestNeighborGraph(
            std::vector<dscc::Point<R, D>> const &points,
            size_t const &k
    ) {
        andres::graph::TriangleGraph<> graph(points.size());
        insertKNeighbors<R, D, FarthestComparator<R, D>>(graph, points, k);
        return graph;
    }

    /// This function builds a graph that allows access to triangles and contains for each point an edge to the
    /// k nearest neighbors.
    /// \tparam R Distance type.
    /// \tparam D Dimension.
    /// \param points D-dimensional points.
    /// \param k Number of neighbors.
    /// \return A graph that allows access to triangles and for each point the k nearest neighbors.
    template<class R=double, size_t D = 2>
    inline
    andres::graph::TriangleGraph<>
    buildKNearestNeighborGraph(
            std::vector<dscc::Point<R, D>> const &points,
            size_t const &k
    ) {
        andres::graph::TriangleGraph<> graph(points.size());
        insertKNeighbors<R, D, NearestComparator<R, D>>(graph, points, k);
        return graph;
    }

    /// This function builds a graph that allows access to triangles and contains for each point an edge to the
    /// k nearest neighbors and the k farthest neighbors.
    /// \tparam R Distance type.
    /// \tparam D Dimension.
    /// \param points D-dimensional points.
    /// \param kn Number of nearest neighbors.
    /// \param kf Number of farthest neighbors.
    /// \return A graph that allows access to triangles and that contains for each point the k nearest neighbors and
    /// k farthest neighbors.
    template<class R=double, size_t D = 2>
    inline
    andres::graph::TriangleGraph<>
    buildKNearestAndFarthestNeighborGraph(
            std::vector<dscc::Point<R, D>> const &points,
            size_t const &kn,
            size_t const &kf
    ) {
        andres::graph::TriangleGraph<> graph(points.size());
        insertKNeighbors<R, D, NearestComparator<R, D>>(graph, points, kn);
        insertKNeighbors<R, D, FarthestComparator<R, D>>(graph, points, kf);
        return graph;
    }

}


#endif //DSCC_K_NEIGHBOR_GRAPH_HXX
