#pragma once
#ifndef DSCC_FUNCTOR_MAP_HXX
#define DSCC_FUNCTOR_MAP_HXX

#include "map"
#include "andres/partial/types.hxx"
#include "andres/partial/all-conditions.hxx"


namespace dscc {

    static std::map<std::string, partial::applyPersistency<long>> const CONDITION2FUNCTOR = {
            {"all",                     partial::allPersistencyConditions<long>},
            {"edge-cut",                partial::edgeCut<long>},
            {"edge-join",               partial::edgeJoin<long>},
            {"edge-subgraph",           partial::edgeSubgraph<long>},
            {"independent-subproblems", partial::findIndependentSubproblems<long>},
            {"subset-join",             partial::subsetJoin<long>},
            {"triangle-cut",            partial::triangleCut<long>},
            {"triangle-edge-join",      partial::triangleEdgeJoin<long>},
            {"triangle-join",           partial::triangleJoin<long>},
            {"triangle-subgraph",       partial::triangleSubgraph<long>}
    };
}

#endif //DSCC_FUNCTOR_MAP_HXX
