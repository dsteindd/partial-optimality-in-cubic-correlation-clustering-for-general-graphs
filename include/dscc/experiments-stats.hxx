#pragma once
#ifndef DSCC_EXPERIMENTS_STATS_HXX
#define DSCC_EXPERIMENTS_STATS_HXX

#include <cassert>
#include "vector"
#include "algorithm"

namespace dscc {

    static std::string const EXPERIMENTS_STATS_HEADER = "minEliminatedNodes,maxEliminatedNodes,meanEliminatedNodes,medianEliminatedNodes,q25EliminatedNodes,q75EliminatedNodes,"
                                                        "minEliminatedVariables,maxEliminatedVariables,meanEliminatedVariables,medianEliminatedVariables,q25EliminatedVariables,q75EliminatedVariables,"
                                                        "minEliminatedTriangles,maxEliminatedTriangles,meanEliminatedTriangles,medianEliminatedTriangles,q25EliminatedTriangles,q75EliminatedTriangles,"
                                                        "minDuration,maxDuration,meanDuration,medianDuration,q25Duration,q75Duration";

    template<class T>
    struct WeakNumberComparator {
        bool operator()(T const &i, T const &j) {
            if (i != j)
                return i < j;
            return &i < &j;
        }
    };

    template<class T>
    class Stats {

    public:
        explicit Stats();

        void add(T element);

        T mean() const;

        T median() const;

        T quantile(double q) const;

        T min() const;

        T max() const;

    private:
        std::vector<T> elements_;

    };

    template<class T>
    Stats<T>::Stats(): elements_() {}

    template<class T>
    T Stats<T>::max() const {
        return elements_.back();
    }

    template<class T>
    T Stats<T>::min() const {
        return elements_.front();
    }

    template<class T>
    T Stats<T>::quantile(double q) const {
        assert(0 <= q);
        assert(q <= 1);

        size_t const index = (elements_.size() - 1) * q;

        assert(index < elements_.size());

        return elements_[index];
    }

    template<class T>
    T Stats<T>::median() const {
        size_t const index = (elements_.size() - 1) / 2;

        return elements_[index];
    }

    template<class T>
    T Stats<T>::mean() const {
        T mean = 0;
        for (auto e: elements_) {
            mean += e;
        }
        return mean / static_cast<T>(elements_.size());
    }

    template<class T>
    void Stats<T>::add(T element) {
        elements_.push_back(element);
        std::sort(elements_.begin(), elements_.end(), WeakNumberComparator<T>());
    }


    class ExperimentsStats {
    public:
        explicit ExperimentsStats() = default;

        void update(
                double fractionNodes,
                double fractionVariables,
                double fractionTriangles,
                long duration);

        [[nodiscard]] std::string str() const;

        [[nodiscard]] long medianDuration() const {
            return durations_.median();
        }

    private:
        Stats<double> nodes_;
        Stats<double> variables_;
        Stats<double> triangles_;
        Stats<long> durations_;

    };

    std::string ExperimentsStats::str() const {
        std::stringstream ss;

        ss << nodes_.min() << "," << nodes_.max() << "," << nodes_.mean() << "," << nodes_.median() << ","
           << nodes_.quantile(0.25) << "," << nodes_.quantile(0.75) << ",";
        ss << variables_.min() << "," << variables_.max() << "," << variables_.mean() << "," << variables_.median()
           << "," << variables_.quantile(0.25) << "," << variables_.quantile(0.75) << ",";
        ss << triangles_.min() << "," << triangles_.max() << "," << triangles_.mean() << "," << triangles_.median()
           << "," << triangles_.quantile(0.25) << "," << triangles_.quantile(0.75) << ",";
        ss << durations_.min() << "," << durations_.max() << "," << durations_.mean() << "," << durations_.median()
           << "," << durations_.quantile(0.25) << "," << durations_.quantile(0.75);

        return ss.str();
    }

    void
    ExperimentsStats::update(double fractionNodes, double fractionVariables, double fractionTriangles, long duration) {
        nodes_.add(fractionNodes);
        variables_.add(fractionVariables);
        triangles_.add(fractionTriangles);
        durations_.add(duration);
    }
}


#endif //DSCC_EXPERIMENTS_STATS_HXX
