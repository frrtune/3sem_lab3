#pragma once
#include "idirected_graph.hpp"
#include "array_sequence/array_sequence.hpp"
#include <functional>
#include <optional>

using Goal = std::function<bool(size_t)>;

template <class W> struct Path {
    std::optional<W> cost;
    ArraySequence<Edge<W>> edges;
};

template <class W> class ISearchAlgorithm {
public:
    virtual ~ISearchAlgorithm() = default;
    virtual const char* GetName() const = 0;
    virtual Path<W> Find(const IDirectedGraph<W>& graph, size_t start, const Goal& goal) const = 0;
};
