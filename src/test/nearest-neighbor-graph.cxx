#include "dscc/k-neighbor-graph.hxx"
#include "dscc/math.hxx"

namespace {
    inline
    void
    test(bool value) {
        if (!value)
            throw std::logic_error("Error occurred in test.");
    }

    template<class R = double>
    inline
    std::vector<dscc::Point<R, 2>>
    pointsOnCircle(size_t n) {
        std::vector<dscc::Point<R, 2>> points(n);

        for (size_t i = 0; i < n; ++i) {
            R x = std::cos(2 * M_PI * static_cast<R>(i) / static_cast<R>(n));
            R y = std::sin(2 * M_PI * static_cast<R>(i) / static_cast<R>(n));
            points[i][0] = x;
            points[i][1] = y;
        }

        return points;
    }

    inline
    void
    testCircleNearest(int n, int k) { // NOLINT(*-function-cognitive-complexity)
        auto points = pointsOnCircle(n);
        auto graph = dscc::buildKNearestNeighborGraph(points, k);

        for (int i = 0; i < n; ++i) {
            std::set<int> verticesChecked;
            for (int j = 0; j < k; ++j) {

                if (k % 2 == 0) {
                    int offset = -k / 2 + j;
                    if (offset >= 0)
                        offset += 1;

                    int l = (i + offset) % n;
                    l = l < 0 ? l + n : l;

                    verticesChecked.insert(l);

                    test(graph.findEdge(i, l).first);
                } else {
                    int offset = -(k + 1) / 2 + j;
                    if (offset >= 0)
                        offset += 1;

                    int l = 0;
                    if (j == 0) {
                        int l1 = (i + offset) % n;
                        int l2 = (i - offset) % n;
                        l1 = l1 < 0 ? (l1 + n) : l1;
                        l2 = l2 < 0 ? (l2 + n) : l2;

                        if (dscc::distance(points[i], points[l1]) < dscc::distance(points[i], points[l2])) {
                            l = l1;
                        } else if (dscc::distance(points[i], points[l1]) > dscc::distance(points[i], points[l2])) {
                            l = l2;
                        } else {
                            l = std::min(l1, l2);
                        }
                    } else {
                        l = (i + offset) % n;
                        l = l < 0 ? (l + n) : l;
                    }

                    verticesChecked.insert(l);

                    test(graph.findEdge(i, l).first);
                }

            }

            test(verticesChecked.size() == k);
            test(verticesChecked.find(i) == verticesChecked.end());
        }
    }

}

int main(){ // NOLINT(*-exception-escape)

    std::set<int> const ns{50, 51, 100, 101};
    std::set<int> const ks{3, 4, 5, 6, 7, 8, 9};


    for (auto n : ns) {
        for (auto k: ks) {
            testCircleNearest(n, k);
        }
    }

    return 0;
}