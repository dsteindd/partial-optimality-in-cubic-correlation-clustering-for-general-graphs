#pragma once
#ifndef DSCC_PARTITION_HELPERS_HXX
#define DSCC_PARTITION_HELPERS_HXX

#include "dscc/experiment-result.hxx"
#include "instance.hxx"
#include "andres/partial/types.hxx"
#include "chrono"

namespace dscc::partition {
    ExperimentalResults runSeeds(
            partial::applyPersistency<long> apply,
            size_t numberOfPoints,
            std::vector<size_t> &seeds,
            double alpha,
            double beta,
            double sigma,
            double edgePercentage,
            double scale = 1000
    ) {
        ExperimentalResults experimentResults;

        for (auto seed: seeds) {

            auto instance = createInstance<long>(
                    numberOfPoints,
                    seed,
                    alpha,
                    beta,
                    sigma,
                    edgePercentage,
                    scale
            );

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


    void runPredefinesPartitionAlphaVariation(
            partial::applyPersistency<long> apply,
            size_t numberOfPoints,
            std::vector<size_t> &seeds,
            std::vector<double> const &alphas,
            double beta,
            std::vector<double> const &sigmas,
            double edgePercentage,
            double scale = 1000,
            std::ostream &outSeeds = std::cout,
            std::ostream &outStats = std::cout
    ) {
        assert(alphas.size() == sigmas.size());

        outSeeds
                << "seed,alpha,beta,sigma,edgePercentage,initialNodes,initialVariables,initialTriangles,remainingNodes,remainingVariables,remainingTriangles,duration\n";
        outStats << "alpha,beta,sigma,edgePercentage,numberOfPoints," << EXPERIMENTS_STATS_HEADER << '\n';

        for (size_t j = 0; j < alphas.size(); ++j) {
            auto alpha = alphas[j];
            auto sigma = sigmas[j];
            std::cout << "Run alpha=" << alpha << '\n';

            auto result = runSeeds(
                    apply,
                    numberOfPoints,
                    seeds,
                    alpha,
                    beta,
                    sigma,
                    edgePercentage,
                    scale
            );

            for (auto seed: seeds) {
                outSeeds << seed << ","
                         << alpha << ","
                         << beta << ","
                         << sigma << ","
                         << edgePercentage << ","
                         << result.seedStr(seed) << '\n';
            }

            outStats << alpha << "," << beta << "," << sigma << "," << edgePercentage << "," << numberOfPoints << ","
                     << result.statsStr() << '\n';
        }
    }

    void runPredefinedNumberOfPointsVariation(
            partial::applyPersistency<long> apply,
            std::vector<size_t> &seeds,
            double alpha,
            double beta,
            double sigma,
            double edgePercentage,
            std::ostream &outSeeds = std::cout,
            std::ostream &outStats = std::cout,
            long timeLimitMilliseconds = std::numeric_limits<long>::max(),
            double scale = 1000
    ) {
        outSeeds
                << "seed,alpha,beta,sigma,edgePercentage,initialNodes,initialVariables,initialTriangles,remainingNodes,remainingVariables,remainingTriangles,duration\n";
        outStats << "alpha,beta,sigma,edgePercentage,numberOfPoints," << EXPERIMENTS_STATS_HEADER << '\n';

        size_t numberOfPoints = 8;

        long medianDuration = 0;

        while (medianDuration < timeLimitMilliseconds) {
            std::cout << "Running n=" << numberOfPoints << '\n';

            auto result = runSeeds(
                    apply,
                    numberOfPoints,
                    seeds,
                    alpha,
                    beta,
                    sigma,
                    edgePercentage,
                    scale
            );

            for (auto seed: seeds) {
                outSeeds << seed << ","
                         << alpha << ","
                         << beta << ","
                         << sigma << ","
                         << edgePercentage << ","
                         << result.seedStr(seed) << '\n';
            }

            outStats << alpha << "," << beta << "," << sigma << "," << edgePercentage << "," << numberOfPoints << ","
                     << result.statsStr() << '\n';

            medianDuration = result.medianDuration() / 1000000;

            numberOfPoints += 8;
        }
    }
}

#endif //DSCC_PARTITION_HELPERS_HXX
