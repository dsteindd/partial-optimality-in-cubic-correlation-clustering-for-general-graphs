# Partial Optimality in Cubic Correlation Clustering for General Graphs
The code is compatible with C++17.

## Building & Running Tests
```shell
mkdir build
cd build 
cmake -DCMAKE_BUILD_TYPE=RELEASE ..
make tests # (build tests target)
make test # (running tests)
```

## Experiments from the Manuscript

### Building
```shell
mkdir build
cd build
cmake -DCMAKE_BUILD_TYPE=RELEASE ..

make experiments
```

### Running
#### Partition Dataset

In the `build/` directory, run one of 
```shell
./partition-ns # (data for Figure 4)

./partition-alphas --condition all # (data for Figure 3)
./partition-alphas --condition independent-subproblems # (data for Figure 5)
./partition-alphas --condition subset-join # (data for Figure 6)
./partition-alphas --condition edge-cut # (data for Figure 7)
./partition-alphas --condition triangle-cut # (data for Figure 8)

# for completeness (no figures in paper as these do not fix any variables)
./partition-alphas --condition edge-join # (Proposition 17)
./partition-alphas --condition edge-subgraph # (Corollary 22)
./partition-alphas --condition triangle-edge-join # (Proposition 19)
./partition-alphas --condition triangle-join # (Proposition 18)
./partition-alphas --condition triangle-subgraph # (Corollary 23)
```

#### Geometric Dataset
In the `build/` directory, run one of
```shell
./geometric-ns # (data for Figure 10)

./geometric-sigmas --condition all # (data for Figure 9)
./geometric-sigmas --condition independent-subproblems # (data for Figure 11)
./geometric-sigmas --condition subset-join # (data for Figure 12)
./geometric-sigmas --condition edge-cut # (data for Figure 14)
./geometric-sigmas --condition triangle-cut # (data for Figure 15)

# for completeness (no figures in paper as these do not fix any variables)
./geometric-sigmas --condition edge-join # (Proposition 17)
./geometric-sigmas --condition edge-subgraph # (Corollary 22)
./geometric-sigmas --condition triangle-edge-join # (Proposition 19)
./geometric-sigmas --condition triangle-join # (Proposition 18)
./geometric-sigmas --condition triangle-subgraph # (Corollary 23)
```

## Arbitrary Instances
The `--condition` argument in the following must be one of
- "all"
- "edge-cut"
- "edge-join"
- "edge-subgraph"
- "triangle-subgraph"
- "triangle-edge-join"
- "subset-join"
- "triangle-cut"
- "independent-sets"
- "triangle-join"

### Partition Dataset
```shell
./partition --elements 80 --alpha 0.5 --beta 0.5 --pe 0.25 --startSeed 4242 --numberOfSeeds 20 --condition all
```

### Geometric Dataset
```shell
./geometric --elements 90 --k 5 --sigma 0.01 --startSeed 4242 --numberOfSeeds 20 --condition all
```
