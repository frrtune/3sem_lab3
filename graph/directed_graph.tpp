#pragma once
#include <stdexcept>

template <class W> DirectedGraph<W>::DirectedGraph(size_t count) {
    for (size_t i = 0; i < count; ++i)
        AddVertex();
}

template <class W> void DirectedGraph<W>::checkVertex(size_t vertex) const {
    if (vertex >= GetVertexCount())
        throw std::out_of_range("Unknown vertex");
}

template <class W> size_t DirectedGraph<W>::GetVertexCount() const {
    return adjacency_.GetLength();
}

template <class W> size_t DirectedGraph<W>::GetEdgeCount(size_t vertex) const {
    checkVertex(vertex);
    return adjacency_.GetRef(vertex).GetLength();
}

template <class W> Edge<W> DirectedGraph<W>::GetEdge(size_t vertex, size_t index) const {
    if (index >= GetEdgeCount(vertex))
        throw std::out_of_range("Unknown edge");
    return adjacency_.GetRef(vertex).Get(index);
}

template <class W> size_t DirectedGraph<W>::AddVertex() {
    adjacency_.PushBack(List{});
    return GetVertexCount() - 1;
}

template <class W> void DirectedGraph<W>::AddEdge(size_t from, size_t to, const W& cost) {
    checkVertex(from);
    checkVertex(to);
    List& edges = adjacency_.GetRef(from);
    for (size_t i = 0; i < edges.GetLength(); ++i)
        if (edges.GetRef(i).to == to)
            throw std::invalid_argument("Duplicate edge");
    edges.PushBack({to, cost});
}

template <class W> bool DirectedGraph<W>::RemoveEdge(size_t from, size_t to) {
    checkVertex(from);
    checkVertex(to);
    List& edges = adjacency_.GetRef(from);
    List kept;
    for (size_t i = 0; i < edges.GetLength(); ++i)
        if (edges.GetRef(i).to != to)
            kept.PushBack(edges.GetRef(i));
    if (kept.GetLength() == edges.GetLength())
        return false;
    edges = kept;
    return true;
}

template <class W> void DirectedGraph<W>::RemoveVertex(size_t vertex) {
    checkVertex(vertex);
    ArraySequence<List> updated;
    for (size_t from = 0; from < GetVertexCount(); ++from) {
        if (from == vertex)
            continue;
        List kept;
        for (size_t j = 0; j < GetEdgeCount(from); ++j) {
            auto edge = GetEdge(from, j);
            if (edge.to == vertex)
                continue;
            if (edge.to > vertex)
                --edge.to;
            kept.PushBack(edge);
        }
        updated.PushBack(kept);
    }
    adjacency_ = updated;
}
