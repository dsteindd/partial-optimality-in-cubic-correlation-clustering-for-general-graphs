#include "andres/graph/detail/graph.hxx"
#include "stdexcept"

namespace {
    using Triangle = andres::graph::detail::Triangle<>;

    void test(bool condition) {
        if (!condition)
            throw std::logic_error("Error in test");
    }

    void testOrdering() {
        {
            Triangle triangle(1, 2, 3);
            test(triangle[0] == 1);
            test(triangle[1] == 2);
            test(triangle[2] == 3);
        }
        {
            Triangle triangle(2, 1, 3);
            test(triangle[0] == 1);
            test(triangle[1] == 2);
            test(triangle[2] == 3);
        }
        {
            Triangle triangle(2, 3, 1);
            test(triangle[0] == 1);
            test(triangle[1] == 2);
            test(triangle[2] == 3);
        }
        {
            Triangle triangle(1, 3, 2);
            test(triangle[0] == 1);
            test(triangle[1] == 2);
            test(triangle[2] == 3);
        }
        {
            Triangle triangle(3, 2, 1);
            test(triangle[0] == 1);
            test(triangle[1] == 2);
            test(triangle[2] == 3);
        }
        {
            Triangle triangle(3, 1, 2);
            test(triangle[0] == 1);
            test(triangle[1] == 2);
            test(triangle[2] == 3);
        }
    }

    void testEquality() {
        Triangle anchor(3, 2, 1);
        Triangle positive(2, 1, 3);

        Triangle const negative(3, 4, 1);

        test(anchor == positive);
        test(anchor != negative);
        test(positive != negative);


    }
}

int main(){ // NOLINT(*-exception-escape)
    testOrdering();
    testEquality();
    return 0;
}