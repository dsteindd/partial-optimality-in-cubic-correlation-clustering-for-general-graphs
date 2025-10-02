#pragma once
#ifndef DSCC_GEOMETRIC_ADAPTOR_HXX
#define DSCC_GEOMETRIC_ADAPTOR_HXX

#include <cassert>

#include "algorithm"
#include "dscc/math.hxx"
#include "problem.hxx"

namespace dscc::geometric {

    /// Adaptor that makes ProblemEquilateralTriangles look like a cubic multicut problem.
    template<class R>
    class ProblemEquilateralTrianglesAdaptor {
    public:
        using Rational = R;
        using ProblemEquilateral = ProblemEquilateralTriangles<Rational>;
        using Point2 = typename ProblemEquilateral::Point2;
        using IndexTriple = std::array<size_t, 3>;
        using IndexEdge = std::array<size_t, 2>;

        ProblemEquilateralTrianglesAdaptor(
                ProblemEquilateral const &problemEquilateral,
                Rational angleDistanceOfCostZero,
                Rational tripletCostAtAngleDistanceZero,
                Rational tripletCostAtAllPointsClose,
                Rational tripletPairwiseSideLengthThreshold
        );

        Rational costOfTriple(IndexTriple const &indexTriple) const;

        Rational costOfEdge(IndexEdge const &indexEdge) const;

    private:
        ProblemEquilateral const &problemEquilateral_; // NOLINT(*-avoid-const-or-ref-data-members)
        Rational tripletCostAtAllPointsClose_;
        Rational tripletCostAtAngleDistanceZero;
        Rational angleDistanceAtCostZero;
        Rational tripletPairwiseSideLengthThreshold;

        Rational maxPairwiseDistance(Point2 const &p1, Point2 const &p2, Point2 const &p3) const;

        Rational minPairwiseDistance(Point2 const &p1, Point2 const &p2, Point2 const &p3) const;

        Rational calculateAngleDifferenceToEquilateral(Point2 const &p1, Point2 const &p2, Point2 const &p3) const;
    };

    template<class R>
    inline
    ProblemEquilateralTrianglesAdaptor<R>::ProblemEquilateralTrianglesAdaptor(
            ProblemEquilateral const &problemEquilateral,
            Rational const angleDistanceOfCostZero,
            Rational const tripletCostAtAngleDistanceZero,
            Rational const tripletCostAtAllPointsClose,
            Rational const tripletPairwiseSideLengthThreshold
    )
            :   problemEquilateral_(problemEquilateral),
                tripletCostAtAngleDistanceZero(tripletCostAtAngleDistanceZero),
                tripletCostAtAllPointsClose_(tripletCostAtAllPointsClose),
                angleDistanceAtCostZero(angleDistanceOfCostZero),
                tripletPairwiseSideLengthThreshold(tripletPairwiseSideLengthThreshold) {
        assert(tripletCostAtAngleDistanceZero < 0);
        assert(tripletPairwiseSideLengthThreshold >= 0);
    }

    template<class R>
    inline
    R
    ProblemEquilateralTrianglesAdaptor<R>::costOfTriple(
            IndexTriple const &indexTriple
    ) const {
        Point2 const &p0 = problemEquilateral_.points()[indexTriple[0]];
        Point2 const &p1 = problemEquilateral_.points()[indexTriple[1]];
        Point2 const &p2 = problemEquilateral_.points()[indexTriple[2]];

        Rational const maxDistance = maxPairwiseDistance(p0, p1, p2);

        if (maxDistance <= tripletPairwiseSideLengthThreshold) {
            // all three points are close
            return tripletCostAtAllPointsClose_ * (1 - maxDistance / tripletPairwiseSideLengthThreshold);
        }
        Rational const minDistance = minPairwiseDistance(p0, p1, p2);

        // two points are close and one point is far away
        if (minDistance < tripletPairwiseSideLengthThreshold) {
            return 0;
        }
        Rational const angleDifference = calculateAngleDifferenceToEquilateral(p0, p1, p2);

        if (angleDifference < angleDistanceAtCostZero) {
            return tripletCostAtAngleDistanceZero * (1 - angleDifference / angleDistanceAtCostZero);
        }
        return -tripletCostAtAngleDistanceZero * (angleDifference - angleDistanceAtCostZero) /
               (4 * M_PI / 3 - angleDistanceAtCostZero);

    }

    template<class R>
    inline
    R
    ProblemEquilateralTrianglesAdaptor<R>::calculateAngleDifferenceToEquilateral(Point2 const &p1, Point2 const &p2,
                                                                                 Point2 const &p3) const {
        Rational const dphi0 = angleBetween(p2 - p1, p3 - p1) - M_PI / 3;
        Rational const dphi1 = angleBetween(p3 - p2, p1 - p2) - M_PI / 3;
        Rational const dphi2 = angleBetween(p2 - p3, p1 - p3) - M_PI / 3;

        return std::abs(dphi0) + std::abs(dphi1) + std::abs(dphi2);

    }

    // no edge costs
    template<class R>
    inline
    R
    ProblemEquilateralTrianglesAdaptor<R>::costOfEdge(const IndexEdge & /*indexEdge*/) const {
        return 0;
    }

    template<class R>
    inline
    R
    ProblemEquilateralTrianglesAdaptor<R>::maxPairwiseDistance(
            Point2 const &p1,
            Point2 const &p2,
            Point2 const &p3
    ) const {
        Rational const d12 = distance(p1, p2);
        Rational const d13 = distance(p1, p3);
        Rational const d23 = distance(p2, p3);

        return std::max({d12, d13, d23});
    }

    template<class R>
    inline
    R
    ProblemEquilateralTrianglesAdaptor<R>::minPairwiseDistance(
            const Point2 &p1,
            const Point2 &p2,
            const Point2 &p3
    ) const {
        Rational const d12 = distance(p1, p2);
        Rational const d13 = distance(p1, p3);
        Rational const d23 = distance(p2, p3);

        return std::min({d12, d13, d23});
    }
}

#endif // DSCC_GEOMETRIC_ADAPTOR_HXX
