#include "filesystem"
#include "string"
#include "dscc/experiment-result.hxx"
#include "dscc/latex-helpers.hxx"
#include "andres/partial/types.hxx"
#include "dscc/geometric/helpers.hxx"
#include "argparse/argparse.hxx"
#include "dscc/functor-map.hxx"

using namespace partial;
namespace {
    void experimentSigmaVariation(
            applyPersistency<long> apply,
            std::string const &subdirectory,
            size_t numberOfPoints,
            size_t kn,
            size_t kf
    ) {
        size_t const startSeed = 4242;
        size_t const numberOfSeeds = 20;

        std::vector<size_t> seeds(numberOfSeeds);
        std::iota(seeds.begin(), seeds.end(), startSeed);

        size_t const numSigmas = 120;
        double const sigmaStep = 0.0025;
        std::vector<double> sigmas(numSigmas);
        std::iota(sigmas.begin(), sigmas.end(), 1);
        std::transform(sigmas.begin(), sigmas.end(), sigmas.begin(), [sigmaStep](double x) { return x * sigmaStep; });

        double const scale = 1000;

        std::filesystem::path const directory =
                std::filesystem::path("../results/geometric/") / subdirectory / "sigmas/";

        if (!std::filesystem::is_directory(directory))
            std::filesystem::create_directories(directory);

        std::string const seedsFilename =
                "n" + std::to_string(numberOfPoints) + "_kn" + std::to_string(kn) + "_kf" + std::to_string(kf) + ".csv";
        std::filesystem::path const seedsPath = directory / seedsFilename;
        std::ofstream outSeeds;
        outSeeds.open(seedsPath);

        std::string const statsFilename =
                "n" + std::to_string(numberOfPoints) + "_kn" + std::to_string(kn) + "_kf" + std::to_string(kf) +
                "_stats.csv";
        std::filesystem::path const statsPath = directory / statsFilename;
        std::ofstream outStats;
        outStats.open(statsPath);

        std::stringstream statsLatexStream;
        statsLatexStream
                << "n" + std::to_string(numberOfPoints) + "_kn" + std::to_string(kn) + "_kf" + std::to_string(kf) +
                   ".tex";
        std::string const statsLatexFilename = statsLatexStream.str();

        dscc::latex::writeLatex(statsFilename, directory / statsLatexFilename, "$\\sigma$", "sigma", false, false);

        dscc::geometric::runGeometricSigmaVariation(apply, numberOfPoints, seeds, sigmas, kn, kf, scale, outSeeds,
                                                    outStats);
        outSeeds.close();
        outStats.close();
    }
}

int main(int argc, char *argv[]) {
    try {
        argparse::ArgumentParser program("Partition Alphas");
        program.add_argument("--condition")
                .help("Which condition to do the experiments for")
                .default_value("all")
                .choices("all", "edge-cut", "edge-join", "edge-subgraph", "triangle-subgraph", "triangle-edge-join",
                         "subset-join", "triangle-cut", "independent-subproblems", "triangle-join");

        try {
            program.parse_args(argc, argv);
        } catch (const std::exception &err) {
            std::cerr << err.what() << '\n';
            std::cerr << program << '\n';
            std::exit(1);
        }

        auto condition = program.get("condition");
        auto functor = dscc::CONDITION2FUNCTOR.at(condition);

        size_t const kmax = 500;

        experimentSigmaVariation(functor, condition, 99, 5, 5);
        experimentSigmaVariation(functor, condition, 90, 10, 10);
        experimentSigmaVariation(functor, condition, 81, 15, 15);
        experimentSigmaVariation(functor, condition, 63, kmax, kmax);

        return 0;
    } catch (const std::exception &err) {
        std::cerr << err.what() << '\n';
        return 1;
    }
}
