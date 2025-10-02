#pragma once
#ifndef DSCC_EXPERIMENT_RESULT_HXX
#define DSCC_EXPERIMENT_RESULT_HXX

#include "experiments-stats.hxx"
#include "seed-results-container.hxx"
#include "string"

namespace dscc {

    class ExperimentalResults {

    public:
        void update(size_t seed, size_t initialNodes, size_t initialVariables, size_t initialTriangles,
                    size_t remainingNodes, size_t remainingVariables, size_t remainingTriangles, long duration) {
            seedResults_.update(
                    seed,
                    initialNodes,
                    initialVariables,
                    initialTriangles,
                    remainingNodes,
                    remainingVariables,
                    remainingTriangles,
                    duration
            );

            stats_.update(
                    computeFraction(initialNodes, remainingNodes),
                    computeFraction(initialVariables, remainingVariables),
                    computeFraction(initialTriangles, remainingTriangles),
                    duration
            );
        };

        std::string statsStr() {
            return stats_.str();
        }

        std::string seedStr(size_t seed) {
            return seedResults_.str(seed);
        }

        [[nodiscard]] long medianDuration() const {
            return stats_.medianDuration();
        }

    private:
        SeedResultContainer seedResults_;
        ExperimentsStats stats_;

        static double
        computeFraction(size_t initial, size_t remaining) {
            if (initial == 0)
                return 1;

            if (initial == remaining)
                return 0;

            return static_cast<double>(initial - remaining) / static_cast<double>(initial);
        }
    };
}

#endif //DSCC_EXPERIMENT_RESULT_HXX
