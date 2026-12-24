#pragma once
#include <stddef.h>

// Общий интерфейс чтения графа. Вершины пронумерованы от 0 до GetVertexCount() - 1.
template <class Weight> struct Edge {
    size_t to = 0;
    Weight cost{};
};

template <class Weight> class IDirectedGraph {
public:
    virtual ~IDirectedGraph() = default;
    virtual size_t GetVertexCount() const = 0;
    virtual size_t GetEdgeCount(size_t vertex) const = 0;
    virtual Edge<Weight> GetEdge(size_t vertex, size_t index) const = 0;
};
