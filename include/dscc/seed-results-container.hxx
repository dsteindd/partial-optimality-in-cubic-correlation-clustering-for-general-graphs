#pragma once
#ifndef DSCC_SEED_RESULT_CONTAINER_HXX
#define DSCC_SEED_RESULT_CONTAINER_HXX

#include "map"
#include "string"
#include "sstream"

namespace dscc {

    class SeedResultContainer {

    public:
        void update(size_t seed, size_t initialNodes, size_t initialVariables, size_t initialTriangles,
                    size_t remainingNodes, size_t remainingVariables, size_t remainingTriangles, long duration) {
            initialNodes_[seed] = initialNodes;
            initialVariables_[seed] = initialVariables;
            initialTriangles_[seed] = initialTriangles;
            remainingNodes_[seed] = remainingNodes;
            remainingVariables_[seed] = remainingVariables;
            remainingTriangles_[seed] = remainingTriangles;
            durations_[seed] = duration;
        }

        std::string str(size_t seed) {
            std::stringstream ss;

            ss << initialNodes_[seed] << ","
               << initialVariables_[seed] << ","
               << initialTriangles_[seed] << ","
               << remainingNodes_[seed] << ","
               << remainingVariables_[seed] << ","
               << remainingTriangles_[seed] << ","
               << durations_[seed];

            return ss.str();
        }

    private:
        std::map<size_t, size_t> initialNodes_;
        std::map<size_t, size_t> initialVariables_;
        std::map<size_t, size_t> initialTriangles_;
        std::map<size_t, size_t> remainingNodes_;
        std::map<size_t, size_t> remainingVariables_;
        std::map<size_t, size_t> remainingTriangles_;
        std::map<size_t, long> durations_;
    };
}

#endif //DSCC_SEED_RESULT_CONTAINER_HXX
