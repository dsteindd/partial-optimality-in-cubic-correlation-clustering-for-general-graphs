#include "argparse/argparse.hxx"
#include "dscc/partition/helpers.hxx"
#include "iostream"
#include "fstream"
#include "dscc/functor-map.hxx"

int main(int argc, char *argv[]) {
    try {
        argparse::ArgumentParser parser("Partition Instance");
        parser.add_argument("--elements")
                .default_value(184)
                .help("How many elements to consider for this instance.")
                .scan<'i', int>();
        parser.add_argument("--alpha")
                .default_value(0.5)
                .help("Alpha parameter in instance generation.")
                .scan<'g', double>();
        parser.add_argument("--beta")
                .default_value(0.5)
                .help("Beta parameter in instance generation.")
                .scan<'g', double>();
        parser.add_argument("--pe")
                .default_value(0.25)
                .help("Edge probability.")
                .scan<'g', double>();
        parser.add_argument("--startSeed")
                .default_value(4242)
                .help("Seed to start with")
                .scan<'i', int>();
        parser.add_argument("--numberOfSeeds")
                .default_value(20)
                .help("How many seeds to run.")
                .scan<'i', int>();
        parser.add_argument("--condition")
                .help("Which condition to do the experiments for")
                .default_value("all")
                .choices("all", "edge-cut", "edge-join", "edge-subgraph", "triangle-subgraph", "triangle-edge-join",
                         "subset-join", "triangle-cut", "independent-sets", "triangle-join");

        try {
            parser.parse_args(argc, argv);
        } catch (std::exception &err) {
            std::cerr << err.what() << '\n';
            std::cerr << parser << '\n';
            std::exit(1);
        }

        auto alpha = parser.get<double>("alpha");
        auto beta = parser.get<double>("beta");
        auto edgePercentage = parser.get<double>("pe");
        size_t const numberOfPoints = parser.get<int>("elements");
        size_t const startSeed = parser.get<int>("startSeed");
        size_t const numberOfSeeds = parser.get<int>("numberOfSeeds");
        auto sigma = 0.1 + 0.3 * alpha;
        auto condition = parser.get("condition");
        auto functor = dscc::CONDITION2FUNCTOR.at(condition);

        std::cout
                << "Running partition instance with "
                << "n=" << numberOfPoints
                << ", alpha=" << alpha
                << ", beta=" << beta
                << " and pe=" << edgePercentage << '\n';

        std::vector<size_t> seeds(numberOfSeeds);
        std::iota(seeds.begin(), seeds.end(), startSeed);

        auto stats = dscc::partition::runSeeds(
                functor,
                numberOfPoints,
                seeds,
                alpha,
                beta,
                sigma,
                edgePercentage,
                1000
        );

        std::filesystem::path const directory = std::filesystem::path("../results/partition/driver/") / condition;

        if (!std::filesystem::is_directory(directory))
            std::filesystem::create_directories(directory);

        std::stringstream stream;
        stream << "n" << numberOfPoints << "_beta" << std::fixed << std::setprecision(2) << beta
               << "_edgePercentage" << std::fixed << std::setprecision(2) << edgePercentage << ".csv";
        std::string const filename = stream.str();
        std::filesystem::path const path = directory / filename;
        std::ofstream out;
        out.open(path);

        std::stringstream statsStream;
        statsStream << "n" << numberOfPoints << "_beta" << std::fixed << std::setprecision(2) << beta
                    << "_edgePercentage" << std::fixed << std::setprecision(2) << edgePercentage << "_stats.csv";
        std::string const statsFilename = statsStream.str();
        std::filesystem::path const statsPath = directory / statsFilename;
        std::ofstream statsOut;
        statsOut.open(statsPath);

        out << "seed,alpha,beta,sigma,edgePercentage,initialNodes,initialVariables,initialTriangles,remainingNodes,remainingVariables,remainingTriangles,duration\n";
        statsOut << "alpha,beta,sigma,edgePercentage,numberOfPoints," << dscc::EXPERIMENTS_STATS_HEADER << '\n';

        for (auto seed: seeds) {
            out << seed << ","
                << alpha << ","
                << beta << ","
                << sigma << ","
                << edgePercentage << ","
                << stats.seedStr(seed) << '\n';
        }

        statsOut << alpha << "," << beta << "," << sigma << "," << edgePercentage << "," << numberOfPoints << ","
                 << stats.statsStr() << '\n';
        return 0;
    } catch(std::exception &e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}