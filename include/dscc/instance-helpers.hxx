#pragma once
#ifndef DSCC_INSTANCE_HELPERS_HXX
#define DSCC_INSTANCE_HELPERS_HXX

#include "vector"
#include "andres/graph/triangle-graph.hxx"

namespace dscc {

    template<class T>
    struct
    Instance {
        andres::graph::TriangleGraph<> graph;
        std::vector<T> edgeCosts;
        std::vector<T> triangleCosts;
    };


    template<class T = long, class R>
    inline
    std::vector<T>
    scaleValues(
            std::vector<R> const &values,
            T const &scale = 1000
    ) {
        std::vector<T> scaledValues(values.size());

        for (size_t index = 0; index < values.size(); ++index) {
            scaledValues[index] = scale * values[index];
        }

        return scaledValues;
    }

    template<class T = long, class R>
    inline
    T
    scaleValue(
            R const &value,
            T const &scale = 1000
    ) {
        return static_cast<T>(scale * value);
    }
}

#endif //DSCC_INSTANCE_HELPERS_HXX
