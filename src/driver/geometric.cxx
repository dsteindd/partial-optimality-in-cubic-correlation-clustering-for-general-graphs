#include "argparse/argparse.hxx"
#include "dscc/geometric/helpers.hxx"
#include "iostream"
#include "fstream"
#include "dscc/functor-map.hxx"

int main(int argc, char *argv[]) {
    try {
        argparse::ArgumentParser parser("Geometric Instance");
        parser.add_argument("--elements")
                .default_value(90)
                .help("How many elements to consider for this instance.")
                .scan<'i', int>();
        parser.add_argument("--k")
                .default_value(10)
                .help("Number of nearest and farthest neighbors.")
                .scan<'i', int>();
        parser.add_argument("--sigma")
                .default_value(0.01)
                .help("Noise to displace elements with")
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

        size_t const k = parser.get<int>("k");
        size_t const numberOfPoints = parser.get<int>("elements");
        size_t const startSeed = parser.get<int>("startSeed");
        size_t const numberOfSeeds = parser.get<int>("numberOfSeeds");
        auto sigma = parser.get<double>("sigma");
        auto condition = parser.get("condition");
        auto functor = dscc::CONDITION2FUNCTOR.at(condition);

        std::cout << "Running geometric instance with n=" << numberOfPoints << ", k=" << k << " and sigma=" << sigma
                  << '\n';

        std::vector<size_t> seeds(numberOfSeeds);
        std::iota(seeds.begin(), seeds.end(), startSeed);

        auto stats = dscc::geometric::runSeeds(
                functor,
                numberOfPoints,
                seeds,
                sigma,
                k,
                k,
                1000
        );

        std::filesystem::path const directory = std::filesystem::path("../results/geometric/driver/") / condition;

        if (!std::filesystem::is_directory(directory))
            std::filesystem::create_directories(directory);

        std::string const seedsFilename = "n" + std::to_string(numberOfPoints) + "_k" + std::to_string(k) + ".csv";
        std::filesystem::path const seedsPath = directory / seedsFilename;
        std::ofstream out;
        out.open(seedsPath);

        std::string const statsFilename =
                "n" + std::to_string(numberOfPoints) + "_k" + std::to_string(k) + "_stats.csv";
        std::filesystem::path const statsPath = directory / statsFilename;
        std::ofstream statsOut;
        statsOut.open(statsPath);

        out
                << "seed,sigma,kn,kf,initialNodes,initialVariables,initialTriangles,remainingNodes,remainingVariables,remainingTriangles,duration\n";
        statsOut << "sigma,kn,kf,numberOfPoints," << dscc::EXPERIMENTS_STATS_HEADER << '\n';

        for (auto seed: seeds) {
            out << seed << ","
                << sigma << ","
                << k << ","
                << k << ","
                << stats.seedStr(seed) << '\n';
        }

        statsOut << sigma << "," << k << "," << k << "," << numberOfPoints << "," << stats.statsStr() << '\n';
        return 0;
    } catch (std::exception &e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}