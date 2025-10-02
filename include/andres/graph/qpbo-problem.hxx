#pragma once
#ifndef QPBO_PROBLEM_HXX
#define QPBO_PROBLEM_HXX


#include "andres/graph/triangle-graph.hxx"

namespace andres::graph {

    template<class T = double>
    class QPBOProblem {
    public:
        using Rational = T;

        template<class GRAPH>
        QPBOProblem(
                GRAPH const &graph,
                std::vector<Rational> const &edgeCosts,
                std::vector<size_t> oneVertices,
                std::vector<size_t> zeroVertices
        );

        Rational vertexCost(size_t const &u) const;

        Rational edgeCost(size_t const &u, size_t const &v) const;

        Rational constant() const;

        [[nodiscard]] size_t numberOfVertices() const;

    private:
        size_t numberOfVertices_;
        std::vector<Rational> edgeCosts_;
        std::vector<Rational> vertexCosts_;
        Rational constant_;

        [[nodiscard]] size_t indexOfEdge(size_t const &u, size_t const &v) const;

        void moveToEnd(size_t u);
    };

    template<class T>
    template<class GRAPH>
    inline
    QPBOProblem<T>::QPBOProblem(
            GRAPH const &graph,
            std::vector<T> const &edgeCosts,
            std::vector<size_t> oneVertices,
            std::vector<size_t> zeroVertices
    )
            :
            numberOfVertices_(graph.numberOfVertices()),
            edgeCosts_(graph.numberOfVertices() * (graph.numberOfVertices() - 1) / 2, 0),
            vertexCosts_(graph.numberOfVertices(), 0),
            constant_() {

        std::sort(oneVertices.begin(), oneVertices.end(), std::greater<>());
        std::sort(zeroVertices.begin(), zeroVertices.end(), std::greater<>());

        // edge costs
        for (size_t edgeIndex = 0; edgeIndex < graph.numberOfEdges(); ++edgeIndex) {
            auto vertex0 = graph.vertexOfEdge(edgeIndex, 0);
            auto vertex1 = graph.vertexOfEdge(edgeIndex, 1);

            edgeCosts_[indexOfEdge(vertex0, vertex1)] = -2 * edgeCosts[edgeIndex];
        }

        for (size_t vertex = 0; vertex < graph.numberOfVertices(); ++vertex) {
            for (size_t j = 0; j < graph.numberOfEdgesFromVertex(vertex); ++j) {
                size_t edgeIndex = graph.edgeFromVertex(vertex, j);

                vertexCosts_[vertex] += edgeCosts[edgeIndex];
            }
        }

        while (!zeroVertices.empty() || !oneVertices.empty()) {
            bool persistOne = false;

            if (zeroVertices.empty())
                persistOne = true;
            else if (oneVertices.empty())
                persistOne = false;
            else
                persistOne = oneVertices[0] > zeroVertices[0];

            if (persistOne) {
                size_t u = oneVertices[0];
                moveToEnd(u);

                size_t last = numberOfVertices_ - 1;
                constant_ += vertexCosts_[last];

                // all other non-adjacent edge costs are zero
                for (size_t i = 0; i < last; ++i) {
                    vertexCosts_[i] += edgeCosts_[indexOfEdge(last, i)];
                }

                numberOfVertices_--;
                vertexCosts_.resize(numberOfVertices_);
                edgeCosts_.resize(numberOfVertices_ * (numberOfVertices_ - 1) / 2);
                oneVertices.erase(oneVertices.begin());
            } else {
                size_t u = zeroVertices[0];
                moveToEnd(u);
                numberOfVertices_--;
                vertexCosts_.resize(numberOfVertices_);
                edgeCosts_.resize(numberOfVertices_ * (numberOfVertices_ - 1) / 2);
                zeroVertices.erase(zeroVertices.begin());
            }
        }
    }


    template<class T>
    inline
    typename QPBOProblem<T>::Rational
    QPBOProblem<T>::vertexCost(const size_t &u) const {
        return vertexCosts_[u];
    }

    template<class T>
    inline
    typename QPBOProblem<T>::Rational
    QPBOProblem<T>::edgeCost(const size_t &u, const size_t &v) const {
        return edgeCosts_[indexOfEdge(u, v)];
    }

    template<class T>
    inline
    typename QPBOProblem<T>::Rational
    QPBOProblem<T>::constant() const {
        return constant_;
    }

    template<class T>
    size_t QPBOProblem<T>::indexOfEdge(const size_t &u, const size_t &v) const {
        assert(u != v);
        if (u < v) {
            return v * (v - 1) / 2 + u;
        }
        return u * (u - 1) / 2 + v;

    }

    template<class T>
    size_t QPBOProblem<T>::numberOfVertices() const {
        return numberOfVertices_;
    }

    template<class T>
    void QPBOProblem<T>::moveToEnd(size_t const u) {
        const size_t last = numberOfVertices_ - 1;
        if (u == last)
            return;

        // adjust costs
        std::swap(vertexCosts_[u], vertexCosts_[last]);

        // c[u, v] = c[last, v] for all v = 0... n - 2
        for (size_t v = 0; v < u; ++v) {
            if (u != v) {
                std::swap(edgeCosts_[indexOfEdge(u, v)], edgeCosts_[indexOfEdge(last, v)]);
            }
        }
        for (size_t v = u + 1; v < numberOfVertices_ - 1; ++v) {
            if (u != v) {
                std::swap(edgeCosts_[indexOfEdge(v, u)], edgeCosts_[indexOfEdge(v, last)]);
            }
        }
    }
}


#endif//#ifndef QPBO_PROBLEM_HXX
