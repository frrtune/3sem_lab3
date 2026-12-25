#pragma once
#include "isearch_algorithm.hpp"

template <class W> class DFSSearch : public ISearchAlgorithm<W> {
public:
    const char* GetName() const override { return "DFS"; }
    Path<W> Find(const IDirectedGraph<W>& graph, size_t start, const Goal& goal) const override;
};
#include "dfs_search.tpp"