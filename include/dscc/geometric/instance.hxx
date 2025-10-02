#pragma once
#ifndef DSCC_GEOMETRIC_INSTANCE_HXX
#define DSCC_GEOMETRIC_INSTANCE_HXX

#include "dscc/geometric/problem-adaptor.hxx"
#include "dscc/instance-helpers.hxx"
#include "dscc/k-neighbor-graph.hxx"

namespace dscc::geometric {

    template<class T>
    inline
    Instance<T>
    createInstance(
            size_t seed,
            size_t numberOfPoints,
            size_t kn,
            size_t kf,
            double sigma,
            double scale
    ) {
        using Problem = ProblemEquilateralTriangles<double>;
        using Point2 = dscc::Point<double, 2>;

        double const thresholdFactor = 4;
        double const angleDistanceOfCostZero = M_PI / 6;
        double const tripletCostAtAngleDistanceZero = -1;
        double const tripletCostAtAllPointsClose = -1;
        double const tripletPairwiseSideLengthThreshold = thresholdFactor * sigma;

        std::vector<Point2> const midPoints = {
                Point2({0, 1}),
                Point2({0.5, 0.55}),
                Point2({1.5, -0.7})
        };
        std::vector<double> const radii = {
                1.1 / sqrt(3),
                0.9 / sqrt(3),
                1.0 / sqrt(3)
        };

        std::vector<double> const angleOffsets = {
                80 * M_PI / 180,
                -110 * M_PI / 180,
                4 * M_PI_2 / 6
        };

        if (numberOfPoints % 9 != 0)
            throw std::runtime_error("Geometric Instances are defined with number of elements divisible by 9.");
        size_t n = numberOfPoints / 9 - 1;

        std::vector<std::vector<size_t>> const pointsAtTriangleNodes = {
                {n,     n + 1, n + 2},
                {n + 1, n + 2, n + 1},
                {n,     n,     n + 2}
        };

        Problem const problem(
                midPoints,
                radii,
                angleOffsets,
                pointsAtTriangleNodes,
                sigma,
                seed
        );

        ProblemEquilateralTrianglesAdaptor<double> const adaptor(
                problem,
                angleDistanceOfCostZero,
                tripletCostAtAngleDistanceZero,
                tripletCostAtAllPointsClose,
                tripletPairwiseSideLengthThreshold
        );

        auto graph = buildKNearestAndFarthestNeighborGraph(
                problem.points(),
                kn,
                kf
        );

        // additionally insert all actual triangle edges
        for (size_t i = 0; i < problem.labels().size(); ++i) {
            for (size_t j = 0; j < i; ++j) {
                if (problem.labels()[i] == problem.labels()[j]) {
                    graph.insertEdge(i, j);
                }
            }
        }

        std::vector<T> edgeCosts(graph.numberOfEdges());
        std::vector<T> triangleCosts(graph.numberOfTriangles());

        for (size_t edgeIndex = 0; edgeIndex < graph.numberOfEdges(); ++edgeIndex) {
            size_t const u = graph.vertexOfEdge(edgeIndex, 0);
            size_t const v = graph.vertexOfEdge(edgeIndex, 1);

            T edgeCost = scaleValue<T>(adaptor.costOfEdge({u, v}), scale);
            edgeCosts[edgeIndex] = edgeCost;
        }

        for (size_t triangleIndex = 0; triangleIndex < graph.numberOfTriangles(); ++triangleIndex) {
            size_t const u = graph.vertexOfTriangle(triangleIndex, 0);
            size_t const v = graph.vertexOfTriangle(triangleIndex, 1);
            size_t const w = graph.vertexOfTriangle(triangleIndex, 2);

            T triangleCost = scaleValue<T>(adaptor.costOfTriple({u, v, w}), scale);

            triangleCosts[triangleIndex] = triangleCost;
        }

        Instance<T> instance;
        instance.graph = graph;
        instance.edgeCosts = edgeCosts;
        instance.triangleCosts = triangleCosts;
        return instance;
    }
}

#endif //DSCC_GEOMETRIC_INSTANCE_HXX
