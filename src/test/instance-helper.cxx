#include "dscc/instance-helpers.hxx"
#include "stdexcept"

namespace {
    inline
    void
    test(bool value) {
        if (!value)
            throw std::logic_error("Error occurred in test.");
    }

    void testScaling() {
        std::vector<double> const values{1.253913183913918, 0.1219319839491, -4.0914918318391, -2.219291883981};

        {
            std::vector<int> scaledValues = dscc::scaleValues(values, 1000);

            test(scaledValues[0] == 1253);
            test(scaledValues[1] == 121);
            test(scaledValues[2] == -4091);
            test(scaledValues[3] == -2219);
        }
    }
}

int main(){ // NOLINT(*-exception-escape)
    testScaling();

    return 0;
}