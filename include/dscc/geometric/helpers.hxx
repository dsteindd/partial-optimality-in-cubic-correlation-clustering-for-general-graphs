#pragma once
#ifndef DSCC_GEOMETRIC_HELPERS_HXX
#define DSCC_GEOMETRIC_HELPERS_HXX

#include "andres/partial/types.hxx"
#include "dscc/geometric/instance.hxx"
#include "dscc/experiment-result.hxx"

namespace dscc::geometric {
    ExperimentalResults runSeeds(
            partial::applyPersistency<long> apply,
            size_t numberOfPoints,
            std::vector<size_t> &seeds,
            double sigma,
            size_t kn,
            size_t kf,
            double scale = 1000
    ) {
        ExperimentalResults experimentResults;

        for (auto seed: seeds) {
            auto instance = createInstance<long>(
                    seed,
                    numberOfPoints,
                    kn,
                    kf,
                    sigma,
                    scale);

            auto graph = instance.graph;
            auto edgeCosts = instance.edgeCosts;
            auto triangleCosts = instance.triangleCosts;

            size_t const initialNodes = graph.numberOfVertices();
            size_t const initialVariables = graph.numberOfEdges();
            size_t const initialTriangles = graph.numberOfTriangles();

            std::set<size_t> cutEdges;
            std::set<size_t> cutTriangles;

            auto start = std::chrono::high_resolution_clock::now();
            apply(graph, edgeCosts, triangleCosts, cutEdges, cutTriangles);
            auto end = std::chrono::high_resolution_clock::now();

            auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

            size_t const remainingNodes = graph.numberOfVertices();
            size_t const remainingVariables = graph.numberOfEdges() - cutEdges.size();
            size_t const remainingTriangles = graph.numberOfTriangles() - cutTriangles.size();

            experimentResults.update(
                    seed,
                    initialNodes,
                    initialVariables,
                    initialTriangles,
                    remainingNodes,
                    remainingVariables,
                    remainingTriangles,
                    duration
            );
        }

        return experimentResults;
    }


    void runGeometricSigmaVariation(
            partial::applyPersistency<long> apply,
            size_t numberOfPoints,
            std::vector<size_t> &seeds,
            std::vector<double> &sigmas,
            size_t kn,
            size_t kf,
            double scale = 1000,
            std::ostream &outSeeds = std::cout,
            std::ostream &outStats = std::cout
    ) {
        outSeeds
                << "seed,sigma,kn,kf,initialNodes,initialVariables,initialTriangles,remainingNodes,remainingVariables,remainingTriangles,duration\n";
        outStats << "sigma,kn,kf,numberOfPoints," << EXPERIMENTS_STATS_HEADER << '\n';

        for (auto sigma: sigmas) {
            std::cout << "Running sigma=" << sigma << '\n';

            auto result = runSeeds(
                    apply,
                    numberOfPoints,
                    seeds,
                    sigma,
                    kn,
                    kf,
                    scale
            );

            for (auto seed: seeds) {
                outSeeds << seed << ","
                         << sigma << ","
                         << kn << ","
                         << kf << ","
                         << result.seedStr(seed) << '\n';
            }

            outStats << sigma << "," << kn << "," << kf << "," << numberOfPoints << "," << result.statsStr() << '\n';
        }
    }


    void runGeometricNumberOfPointsVariation(
            partial::applyPersistency<long> apply,
            std::vector<size_t> &seeds,
            double sigma,
            size_t kn,
            size_t kf,
            double scale = 1000,
            std::ostream &outSeeds = std::cout,
            std::ostream &outStats = std::cout,
            long timeLimitMilliseconds = std::numeric_limits<long>::max()
    ) {
        outSeeds
                << "seed,sigma,kn,kf,initialNodes,initialVariables,initialTriangles,remainingNodes,remainingVariables,remainingTriangles,duration\n";
        outStats << "sigma,kn,kf,numberOfPoints," << EXPERIMENTS_STATS_HEADER << '\n';

        size_t numberOfPoints = 9;
        long durationMilliseconds = 0;

        while (durationMilliseconds < timeLimitMilliseconds) {
            std::cout << "Running n=" << numberOfPoints << '\n';

            auto result = runSeeds(
                    apply,
                    numberOfPoints,
                    seeds,
                    sigma,
                    kn,
                    kf,
                    scale
            );

            for (auto seed: seeds) {
                outSeeds << seed << ","
                         << sigma << ","
                         << kn << ","
                         << kf << ","
                         << result.seedStr(seed) << '\n';
            }

            outStats << sigma << "," << kn << "," << kf << "," << numberOfPoints << "," << result.statsStr() << '\n';

            durationMilliseconds = result.medianDuration() / 1000000;
            numberOfPoints += 9;
        }
    }
}

#endif //DSCC_GEOMETRIC_HELPERS_HXX
