#include <cstddef>
#include <fstream>
#include "andres/partial/all-conditions.hxx"
#include "andres/partial/types.hxx"
#include "filesystem"
#include "string"
#include "dscc/experiment-result.hxx"
#include "dscc/partition/instance.hxx"
#include "iostream"
#include "dscc/latex-helpers.hxx"
#include "dscc/partition/helpers.hxx"

using namespace partial;
namespace {
    void experimentNumbersOfPointsVariationUntilTimeLimit(
            applyPersistency<long> apply,
            std::string const &subdirectory,
            double alpha,
            double beta,
            double edgePercentage,
            long timeLimitMilliseconds = std::numeric_limits<long>::max(),
            double sigma0 = 0.1,
            double sigma1 = 0.4,
            size_t startSeed = 4242,
            size_t numberOfSeeds = 20,
            double scale = 1000
    ) {
        double const sigma = sigma0 + alpha * (sigma1 - sigma0);

        std::vector<size_t> seeds(numberOfSeeds);
        std::iota(seeds.begin(), seeds.end(), startSeed);

        std::filesystem::path const directory = std::filesystem::path("../results/partition/") / subdirectory / "ns/";

        if (!std::filesystem::is_directory(directory))
            std::filesystem::create_directories(directory);

        std::stringstream stream;
        stream << "alpha" << std::fixed << std::setprecision(2) << alpha
               << "_beta" << std::fixed << std::setprecision(2) << beta
               << "_edgePercentage" << std::fixed << std::setprecision(2) << edgePercentage << ".csv";
        std::string const filename = stream.str();
        std::filesystem::path const path = directory / filename;
        std::ofstream out;
        out.open(path);

        std::stringstream statsStream;
        statsStream << "alpha" << std::fixed << std::setprecision(2) << alpha
                    << "_beta" << std::fixed << std::setprecision(2) << beta
                    << "_edgePercentage" << std::fixed << std::setprecision(2) << edgePercentage << "_stats.csv";
        std::string const statsFilename = statsStream.str();
        std::filesystem::path const statsPath = directory / statsFilename;
        std::ofstream statsOut;
        statsOut.open(statsPath);

        std::stringstream statsLatexStream;
        statsLatexStream << "alpha" << std::fixed << std::setprecision(2) << alpha
                         << "_beta" << std::fixed << std::setprecision(2) << beta
                         << "_edgePercentage" << std::fixed << std::setprecision(2) << edgePercentage << ".tex";
        std::string const statsLatexFilename = statsLatexStream.str();

        dscc::latex::writeLatex(statsFilename, directory / statsLatexFilename, "$n$", "numberOfPoints", true, true);

        dscc::partition::runPredefinedNumberOfPointsVariation(apply, seeds, alpha, beta, sigma,
                                                              edgePercentage, out, statsOut, timeLimitMilliseconds,
                                                              scale);
        out.close();
        statsOut.close();
    }
}

int main() {
    long const timeLimitMilliseconds = static_cast<const long>(60 * 1000);

    // with 25% of all edges
    experimentNumbersOfPointsVariationUntilTimeLimit(allPersistencyConditions, "all", 0.00, 0.5, 0.25,
                                                     timeLimitMilliseconds);
    experimentNumbersOfPointsVariationUntilTimeLimit(allPersistencyConditions, "all", 0.40, 0.5, 0.25,
                                                     timeLimitMilliseconds);
    experimentNumbersOfPointsVariationUntilTimeLimit(allPersistencyConditions, "all", 0.50, 0.5, 0.25,
                                                     timeLimitMilliseconds);
    experimentNumbersOfPointsVariationUntilTimeLimit(allPersistencyConditions, "all", 0.65, 0.5, 0.25,
                                                     timeLimitMilliseconds);

    experimentNumbersOfPointsVariationUntilTimeLimit(allPersistencyConditions, "all", 0.00, 0.5, 0.50,
                                                     timeLimitMilliseconds);
    experimentNumbersOfPointsVariationUntilTimeLimit(allPersistencyConditions, "all", 0.40, 0.5, 0.50,
                                                     timeLimitMilliseconds);
    experimentNumbersOfPointsVariationUntilTimeLimit(allPersistencyConditions, "all", 0.50, 0.5, 0.50,
                                                     timeLimitMilliseconds);
    experimentNumbersOfPointsVariationUntilTimeLimit(allPersistencyConditions, "all", 0.65, 0.5, 0.50,
                                                     timeLimitMilliseconds);

    experimentNumbersOfPointsVariationUntilTimeLimit(allPersistencyConditions, "all", 0.00, 0.5, 0.75,
                                                     timeLimitMilliseconds);
    experimentNumbersOfPointsVariationUntilTimeLimit(allPersistencyConditions, "all", 0.40, 0.5, 0.75,
                                                     timeLimitMilliseconds);
    experimentNumbersOfPointsVariationUntilTimeLimit(allPersistencyConditions, "all", 0.50, 0.5, 0.75,
                                                     timeLimitMilliseconds);
    experimentNumbersOfPointsVariationUntilTimeLimit(allPersistencyConditions, "all", 0.65, 0.5, 0.75,
                                                     timeLimitMilliseconds);

    experimentNumbersOfPointsVariationUntilTimeLimit(allPersistencyConditions, "all", 0.00, 0.5, 1.00,
                                                     timeLimitMilliseconds);
    experimentNumbersOfPointsVariationUntilTimeLimit(allPersistencyConditions, "all", 0.40, 0.5, 1.00,
                                                     timeLimitMilliseconds);
    experimentNumbersOfPointsVariationUntilTimeLimit(allPersistencyConditions, "all", 0.50, 0.5, 1.00,
                                                     timeLimitMilliseconds);
    experimentNumbersOfPointsVariationUntilTimeLimit(allPersistencyConditions, "all", 0.65, 0.5, 1.00,
                                                     timeLimitMilliseconds);

    return 0;
}
