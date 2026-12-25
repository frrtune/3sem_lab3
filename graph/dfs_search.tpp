#pragma once
#include "search_common.hpp"

template <class W>
Path<W> DFSSearch<W>::Find(const IDirectedGraph<W>& graph, size_t start, const Goal& goal) const {
    search_detail::Traversal<W> traversal(graph, start);
    Path<W> best;
    ArraySequence<Edge<W>> path;
    auto dfs = [&](auto& self, size_t v, W cost) -> void {
        if (goal(v)) {
            if (!best.cost || cost < *best.cost) {
                best.cost = cost;
                best.edges = path;
            }
            return;
        }
        traversal.ForEach(v, [&](Edge<W> e) {
            path.PushBack(e);
            self(self, e.to, search_detail::Add(cost, e.cost));
            path.PopBack();
        });
    };
    dfs(dfs, start, W{});
    return best;
}
