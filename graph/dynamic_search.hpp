#pragma once
#include "isearch_algorithm.hpp"

template <class W> class DynamicSearch final : public ISearchAlgorithm<W> {
    struct Cell {
        bool ready = false;
        std::optional<W> cost;
        Edge<W> best;
    };

public:
    const char* GetName() const override { return "DP"; }
    Path<W> Find(const IDirectedGraph<W>& graph, size_t start, const Goal& goal) const override;
};
#include "dynamic_search.tpp"
