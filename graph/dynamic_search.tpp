#pragma once
#include "search_common.hpp"

template <class W>
Path<W> DynamicSearch<W>::Find(const IDirectedGraph<W>& graph, size_t start,
                               const Goal& goal) const {
    search_detail::Traversal<W> traversal(graph, start);
    DynamicArray<Cell> memo(graph.GetVertexCount());
    auto minimum = [&](auto& self, size_t v) -> std::optional<W> {
        auto& cell = memo.GetRef(v);
        if (cell.ready)
            return cell.cost;
        if (goal(v))
            cell.cost = W{};
        else 
            traversal.ForEach(v, [&](Edge<W> e) {
                auto suffix = self(self, e.to);
                if (!suffix)
                    return;
                W cost = search_detail::Add(e.cost, *suffix);
                if (!cell.cost || cost < *cell.cost) {
                    cell.cost = cost;
                    cell.best = e;
                }
            });
        cell.ready = true;
        return cell.cost;
    };
    Path<W> path;
    path.cost = minimum(minimum, start);
    size_t v = start;
    while (path.cost && !goal(v)) {
        auto e = memo.GetRef(v).best;
        path.edges.PushBack(e);
        v = e.to;
    }
    return path;
}