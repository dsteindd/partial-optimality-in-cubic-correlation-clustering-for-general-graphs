#include <cstddef>

#include "andres/partial/types.hxx"
#include "andres/partial/all-conditions.hxx"
#include "filesystem"
#include "dscc/latex-helpers.hxx"
#include "dscc/geometric/helpers.hxx"

using namespace partial;

namespace {
    void experimentNumbersOfPointsVariation(
            applyPersistency<long> apply,
            std::string const &subdirectory,
            double sigma,
            size_t kn,
            size_t kf,
            long timeLimitMilliseconds = std::numeric_limits<long>::max()
    ) {
        size_t const startSeed = 4242;
        size_t const numberOfSeeds = 20;

        std::vector<size_t> seeds(numberOfSeeds);
        std::iota(seeds.begin(), seeds.end(), startSeed);

        double const scale = 1000;

        std::filesystem::path const directory = std::filesystem::path("../results/geometric/") / subdirectory / "ns/";

        if (!std::filesystem::is_directory(directory))
            std::filesystem::create_directories(directory);

        std::stringstream stream;
        stream << "sigma" << std::fixed << std::setprecision(4) << sigma << "_kn" << kn << "_kf" << kf << ".csv";
        std::string const filename = stream.str();
        std::filesystem::path const path = directory / filename;
        std::ofstream out;
        out.open(path);

        std::stringstream statsStream;
        statsStream << "sigma" << std::fixed << std::setprecision(4) << sigma << "_kn" << kn << "_kf" << kf
                    << "_stats.csv";
        std::string const statsFilename = statsStream.str();
        std::filesystem::path const statsPath = directory / statsFilename;
        std::ofstream statsOut;
        statsOut.open(statsPath);

        std::stringstream statsLatexStream;
        statsLatexStream << "sigma" << std::fixed << std::setprecision(4) << sigma << "_kn" << kn << "_kf" << kf
                         << ".tex";
        std::string const statsLatexFilename = statsLatexStream.str();

        dscc::latex::writeLatex(statsFilename, directory / statsLatexFilename, "$n$", "numberOfPoints", true, true);

        dscc::geometric::runGeometricNumberOfPointsVariation(apply, seeds, sigma, kn, kf, scale, out, statsOut,
                                                             timeLimitMilliseconds);
        out.close();
        statsOut.close();
    }
}

int main(){
    size_t const kmax = 500;

    // UNTIL TERMINATION
    long const timeLimitMilliseconds = static_cast<const long>(60*1000);

    experimentNumbersOfPointsVariation(allPersistencyConditions, "all", 0.01, 5, 5, timeLimitMilliseconds);
    experimentNumbersOfPointsVariation(allPersistencyConditions, "all", 0.01, 10, 10, timeLimitMilliseconds);
    experimentNumbersOfPointsVariation(allPersistencyConditions, "all", 0.01, 15, 15, timeLimitMilliseconds);
    experimentNumbersOfPointsVariation(allPersistencyConditions, "all", 0.01, kmax, kmax, timeLimitMilliseconds);

    experimentNumbersOfPointsVariation(allPersistencyConditions, "all", 0.06, 5, 5, timeLimitMilliseconds);
    experimentNumbersOfPointsVariation(allPersistencyConditions, "all", 0.06, 10, 10, timeLimitMilliseconds);
    experimentNumbersOfPointsVariation(allPersistencyConditions, "all", 0.06, 15, 15, timeLimitMilliseconds);
    experimentNumbersOfPointsVariation(allPersistencyConditions, "all", 0.06, kmax, kmax, timeLimitMilliseconds);

    experimentNumbersOfPointsVariation(allPersistencyConditions, "all", 0.1, 5, 5, timeLimitMilliseconds);
    experimentNumbersOfPointsVariation(allPersistencyConditions, "all", 0.1, 10, 10, timeLimitMilliseconds);
    experimentNumbersOfPointsVariation(allPersistencyConditions, "all", 0.1, 15, 15, timeLimitMilliseconds);
    experimentNumbersOfPointsVariation(allPersistencyConditions, "all", 0.1, kmax, kmax, timeLimitMilliseconds);

    experimentNumbersOfPointsVariation(allPersistencyConditions, "all", 0.2, 5, 5, timeLimitMilliseconds);
    experimentNumbersOfPointsVariation(allPersistencyConditions, "all", 0.2, 10, 10, timeLimitMilliseconds);
    experimentNumbersOfPointsVariation(allPersistencyConditions, "all", 0.2, 15, 15, timeLimitMilliseconds);
    experimentNumbersOfPointsVariation(allPersistencyConditions, "all", 0.2, kmax, kmax, timeLimitMilliseconds);

    experimentNumbersOfPointsVariation(allPersistencyConditions, "all", 0.3, 5, 5, timeLimitMilliseconds);
    experimentNumbersOfPointsVariation(allPersistencyConditions, "all", 0.3, 10, 10, timeLimitMilliseconds);
    experimentNumbersOfPointsVariation(allPersistencyConditions, "all", 0.3, 15, 15, timeLimitMilliseconds);
    experimentNumbersOfPointsVariation(allPersistencyConditions, "all", 0.3, kmax, kmax, timeLimitMilliseconds);

    return 0;
}
