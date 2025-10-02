#pragma once
#ifndef PARTIAL_TYPES_HXX
#define PARTIAL_TYPES_HXX

#include "andres/graph/triangle-graph.hxx"

namespace  partial {
    template<typename T>
    using applyPersistency =
            void (*)(
                    andres::graph::TriangleGraph<> &,
                    std::vector<T> &,
                    std::vector<T> &,
                    std::set<size_t> &,
                    std::set<size_t> &
            );
}
#endif //PARTIAL_TYPES_HXX
