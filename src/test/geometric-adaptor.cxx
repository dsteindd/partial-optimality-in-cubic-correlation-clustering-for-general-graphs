#include "stdexcept"
#include "dscc/geometric/instance.hxx"

namespace {
    inline
    void
    test(bool value) {
        if (!value)
            throw std::logic_error("Error occurred in test.");
    }

    inline
    void
    testGeometricAdaptor() {
        size_t const seed = 4242;
        size_t const numberOfPoints = 99;
        size_t const kn = 5;
        size_t const kf = 5;
        double const sigma = 0.01;
        double const scale = 1000;

        auto instance = dscc::geometric::createInstance<long>(seed, numberOfPoints, kn, kf, sigma, scale);

        auto graph = instance.graph;
        auto edgeCosts = instance.edgeCosts;
        auto triangleCosts = instance.triangleCosts;

        for (size_t triangleIndex = 0; triangleIndex < graph.numberOfTriangles(); ++triangleIndex) {
            auto cost = triangleCosts[triangleIndex];

            test(static_cast<double>(cost) >= -scale);
            test(static_cast<double>(cost) <= scale);
        }

        for (size_t edgeIndex = 0; edgeIndex < graph.numberOfEdges(); ++edgeIndex) {
            auto cost = edgeCosts[edgeIndex];

            test(static_cast<double>(cost) >= -scale);
            test(static_cast<double>(cost) <= scale);
        }
    }
}

int main(){ // NOLINT(*-exception-escape)
    testGeometricAdaptor();

    return 0;
}