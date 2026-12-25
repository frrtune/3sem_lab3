#pragma once
#include "idirected_graph.hpp"
#include "array_sequence/array_sequence.hpp"

template <class Weight> class DirectedGraph : public IDirectedGraph<Weight> {
    using List = ArraySequence<Edge<Weight>>;
    ArraySequence<List> adjacency_;
    void checkVertex(size_t vertex) const;

public:
    explicit DirectedGraph(size_t count = 0);
    size_t GetVertexCount() const override;
    size_t GetEdgeCount(size_t vertex) const override;
    Edge<Weight> GetEdge(size_t vertex, size_t index) const override;

    size_t AddVertex();
    void RemoveVertex(size_t vertex);
    void AddEdge(size_t from, size_t to, const Weight& cost);
    bool RemoveEdge(size_t from, size_t to);
};
#include "directed_graph.tpp"
