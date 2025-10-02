#include <fstream>
#include "andres/partial/types.hxx"
#include "filesystem"
#include "string"
#include "dscc/experiment-result.hxx"
#include "iostream"
#include "dscc/latex-helpers.hxx"
#include "dscc/partition/helpers.hxx"
#include "map"
#include "argparse/argparse.hxx"
#include "dscc/functor-map.hxx"

namespace {
    void experimentAlphasVariation(
            partial::applyPersistency<long> apply,
            std::string const &subdirectory,
            size_t numberOfPoints,
            double beta,
            double edgePercentage,
            double sigma0 = 0.1,
            double sigma1 = 0.4,
            size_t startSeed = 4242,
            size_t numberOfSeeds = 20,
            double scale = 1000
    ) {
        std::vector<size_t> seeds(numberOfSeeds);
        std::iota(seeds.begin(), seeds.end(), startSeed);

        std::vector<double> alphas{0.0, 0.025, 0.05, 0.075, 0.1,
                                   0.125, 0.15, 0.175, 0.2,
                                   0.225, 0.25, 0.275, 0.3,
                                   0.325, 0.35, 0.375, 0.4,
                                   0.425, 0.45, 0.475, 0.5,
                                   0.525, 0.55, 0.575, 0.6,
                                   0.625, 0.65, 0.675, 0.7,
                                   0.725, 0.75, 0.775, 0.8,
                                   0.825, 0.85, 0.875, 0.9,
                                   0.925, 0.95, 0.975, 1.0};

        std::vector<double> sigmas(alphas.size());
        std::transform(alphas.begin(), alphas.end(), sigmas.begin(),
                       [sigma0, sigma1](double alpha) { return sigma0 + alpha * (sigma1 - sigma0); });

        std::filesystem::path const directory = std::filesystem::path("../results/partition/") / subdirectory / "alphas";

        if (!std::filesystem::is_directory(directory))
            std::filesystem::create_directories(directory);

        std::stringstream stream;
        stream << "n" << numberOfPoints
               << "_beta" << std::fixed << std::setprecision(2) << beta
               << "_edgePercentage" << std::fixed << std::setprecision(2) << edgePercentage << ".csv";
        std::string const filename = stream.str();
        std::filesystem::path const path = directory / filename;
        std::ofstream out;
        out.open(path);

        std::stringstream statsStream;
        statsStream << "n" << numberOfPoints
                    << "_beta" << std::fixed << std::setprecision(2) << beta
                    << "_edgePercentage" << std::fixed << std::setprecision(2) << edgePercentage << "_stats.csv";
        std::string const statsFilename = statsStream.str();
        std::filesystem::path const statsPath = directory / statsFilename;
        std::ofstream statsOut;
        statsOut.open(statsPath);

        std::stringstream statsLatexStream;
        statsLatexStream << "n" << numberOfPoints
                         << "_beta" << std::fixed << std::setprecision(2) << beta
                         << "_edgePercentage" << std::fixed << std::setprecision(2) << edgePercentage << ".tex";
        std::string const statsLatexFilename = statsLatexStream.str();

        dscc::latex::writeLatex(statsFilename, directory / statsLatexFilename, "$\\alpha$", "alpha", false, false);

        dscc::partition::runPredefinesPartitionAlphaVariation(
                apply,
                numberOfPoints,
                seeds,
                alphas,
                beta,
                sigmas,
                edgePercentage,
                scale,
                out,
                statsOut
        );
        out.close();
        statsOut.close();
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

        // with 25% of all edges
        experimentAlphasVariation(functor, condition, 184, 0.00, 0.25);
        experimentAlphasVariation(functor, condition, 184, 0.01, 0.25);
        experimentAlphasVariation(functor, condition, 184, 0.50, 0.25);
        experimentAlphasVariation(functor, condition, 184, 1.00, 0.25);

        // with 50% of all edges
        experimentAlphasVariation(functor, condition, 104, 0.00, 0.50);
        experimentAlphasVariation(functor, condition, 104, 0.01, 0.50);
        experimentAlphasVariation(functor, condition, 104, 0.50, 0.50);
        experimentAlphasVariation(functor, condition, 104, 1.00, 0.50);

        // with 75% of all edges
        experimentAlphasVariation(functor, condition, 72, 0.00, 0.75);
        experimentAlphasVariation(functor, condition, 72, 0.01, 0.75);
        experimentAlphasVariation(functor, condition, 72, 0.50, 0.75);
        experimentAlphasVariation(functor, condition, 72, 1.00, 0.75);

        // with 100% of all edges
        experimentAlphasVariation(functor, condition, 56, 0.00, 1.00);
        experimentAlphasVariation(functor, condition, 56, 0.01, 1.00);
        experimentAlphasVariation(functor, condition, 56, 0.50, 1.00);
        experimentAlphasVariation(functor, condition, 56, 1.00, 1.00);
        return 0;
    } catch (const std::exception &err) {
        std::cerr << err.what() << '\n';
        return 1;
    }
}
