#pragma once
#include "isearch_algorithm.hpp"
#include <cmath>
#include <limits>
#include <stdexcept>
#include <type_traits>

namespace search_detail {
template <class W> W Add(W a, W b) {
    using Limits = std::numeric_limits<W>;
    if constexpr (std::is_integral_v<W>) {
        if ((b > 0 && a > Limits::max() - b) || (b < 0 && a < Limits::lowest() - b))
            throw std::overflow_error("Стоимость пути выходит за диапазон типа веса.");
    }
    W sum = a + b;
    if constexpr (std::is_floating_point_v<W>) {
        if (!std::isfinite(sum))
            throw std::overflow_error("Неконечный вес пути.");
    }
    return sum;
}

template <class W> class Traversal {
    const IDirectedGraph<W>& graph_;
    DynamicArray<bool> active_;

public:
    Traversal(const IDirectedGraph<W>& graph, size_t start)
        : graph_(graph), active_(graph.GetVertexCount()) {
        if (start >= active_.GetLength())
            throw std::out_of_range("Invalid start");
        for (size_t i = 0; i < active_.GetLength(); ++i)
            active_.Set(i, false);
    }
    template <class Visit> void ForEach(size_t v, Visit visit) {
        active_.Set(v, true);
        for (size_t i = 0; i < graph_.GetEdgeCount(v); ++i) {
            auto e = graph_.GetEdge(v, i);
            if (e.to >= active_.GetLength())
                throw std::logic_error("Invalid edge");
            if (active_.Get(e.to))
                throw std::logic_error("Cycle found during DAG search");
            visit(e);
        }
        active_.Set(v, false);
    }
};
}
