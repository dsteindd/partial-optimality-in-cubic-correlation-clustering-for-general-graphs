#pragma once
#ifndef DSCC_GEOMETRIC_PROBLEM_HXX
#define DSCC_GEOMETRIC_PROBLEM_HXX

#include <cmath>
#include <random>
#include <vector>

#include "dscc/math.hxx"

namespace dscc::geometric {

    /// Problem of clustering points drawn from an equilateral triangles in 2D space.
    template<class R = double>
    class ProblemEquilateralTriangles {
    public:
        using Rational = R;
        using Point2 = Point<Rational, 2>;
        using PointContainer = std::vector<Point2>;

        struct Triangle {
            Triangle() = default;

            explicit Triangle(const Point2 midPoint, const Rational radius = 0.5, const Rational angleOffset = 0.2)
                    : point1_(toPoint(midPoint, radius, angleOffset)),
                      point2_(toPoint(midPoint, radius, angleOffset + 2 * M_PI / 3)),
                      point3_(toPoint(midPoint, radius, angleOffset + 2 * 2 * M_PI / 3)) {}

            Triangle(const Point2 p1, const Point2 p2, const Point2 p3)
                    : point1_(p1), point3_(p3), point2_(p2) {}

            std::vector<Point2> points() const {
                return {point1_, point2_, point3_};
            };

            Point2 point1_; // NOLINT(*-non-private-member-variables-in-classes)
            Point2 point2_; // NOLINT(*-non-private-member-variables-in-classes)
            Point2 point3_; // NOLINT(*-non-private-member-variables-in-classes)
        };

        using TriangleContainer = std::vector<Triangle>;
        using Label = size_t;
        using LabelContainer = std::vector<Label>;

        // generate the problem, given midpoints of triangles, radii and angle offsets
        ProblemEquilateralTriangles(
                std::vector<Point2> const & midpoints,
                std::vector<Rational> const & radii,
                std::vector<Rational> const & angleOffsets,
                std::vector<std::vector<size_t>> const & pointsAtTriangleNodes,
                Rational sigma,
                size_t const & seed= 4242);

        PointContainer const &points() const;

        TriangleContainer const &triangles() const;

        [[nodiscard]] LabelContainer const &labels() const;

    private:
        Rational sigma_;
        TriangleContainer triangles_;
        PointContainer points_;
        LabelContainer labels_;

        Point2 drawRandomDisplacementVector(std::default_random_engine & randomEngine);

        static Point2 toPoint(Point2 midPoint, Rational radius, Rational angleOffset);

    };

/// Define problem with fixed midpoints, radii and angleOffsets
    template<class C>
    inline
    ProblemEquilateralTriangles<C>::ProblemEquilateralTriangles(
            std::vector<Point2> const &midpoints,
            std::vector<Rational> const &radii,
            std::vector<Rational> const &angleOffsets,
            std::vector<std::vector<size_t>> const &pointsAtTriangleNodes,
            Rational const sigma,
            size_t const &seed
    )
            :   sigma_(sigma),
                triangles_(midpoints.size()) {
        // assert size correctness
        assert(midpoints.size() == radii.size() && radii.size() == angleOffsets.size());

        for (const Rational radius: radii) assert(radius > 0);

        assert(pointsAtTriangleNodes.size() == midpoints.size());
        // calculate the number of points
        size_t numOfPoints = 0;
        for (auto const &trianglePoints: pointsAtTriangleNodes) {
            assert(trianglePoints.size() == 3);
            for (auto const &pointsAtNode: trianglePoints) {
                numOfPoints += pointsAtNode;
            }
        }

        points_ = std::vector<Point2>(numOfPoints);
        labels_ = std::vector<size_t>(numOfPoints);

        std::default_random_engine randomEngine(seed);

        size_t totalDrawnPoints = 0;

        for (size_t tIndex = 0; tIndex < midpoints.size(); ++tIndex) {
            Triangle triangle(midpoints[tIndex], radii[tIndex], angleOffsets[tIndex]);
            triangles_[tIndex] = triangle;

            for (size_t nodeIndex = 0; nodeIndex < 3; ++nodeIndex) {
                size_t const pointsToBeDrawn = pointsAtTriangleNodes[tIndex][nodeIndex];


                for (size_t pIndex = totalDrawnPoints; pIndex < totalDrawnPoints + pointsToBeDrawn; ++pIndex) {
                    Point2 p = triangle.points()[nodeIndex] + drawRandomDisplacementVector(randomEngine);
                    points_[pIndex] = p;
                    labels_[pIndex] = tIndex;
                }

                totalDrawnPoints += pointsAtTriangleNodes[tIndex][nodeIndex];
            }
        }

    }

    template<class C>
    inline
    typename ProblemEquilateralTriangles<C>::PointContainer const &
    ProblemEquilateralTriangles<C>::points() const {
        return points_;
    }

    template<class C>
    inline
    typename ProblemEquilateralTriangles<C>::LabelContainer const &
    ProblemEquilateralTriangles<C>::labels() const {
        return labels_;
    }

    template<class C>
    inline
    typename ProblemEquilateralTriangles<C>::Point2
    ProblemEquilateralTriangles<C>::drawRandomDisplacementVector(std::default_random_engine &randomEngine) {

        std::normal_distribution<Rational> displacementDistribution(0.0, sigma_);

        const Rational dx = displacementDistribution(randomEngine);
        const Rational dy = displacementDistribution(randomEngine);

        return Point2({dx, dy});
    }

    template<class C>
    inline
    typename ProblemEquilateralTriangles<C>::TriangleContainer const &
    ProblemEquilateralTriangles<C>::triangles() const {
        return triangles_;
    }

    template<class C>
    inline
    typename ProblemEquilateralTriangles<C>::Point2
    ProblemEquilateralTriangles<C>::toPoint(const Point2 midPoint, const Rational radius, const Rational angleOffset) {
        const Point2 d({cos(angleOffset), sin(angleOffset)});
        const Point2 p = midPoint + radius * d;

        return p;
    }

} // namespace dssc


#endif //DSCC_GEOMETRIC_PROBLEM_HXX
