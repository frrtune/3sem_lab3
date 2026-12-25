#include "directed_graph.hpp"
#include "search.hpp"
#include <iostream>
#include <stdexcept>

void Check(bool ok, const char* message) {
    if (!ok)
        throw std::runtime_error(message);
}

template <class Exception, class F> void Throws(F operation) {
    try {
        operation();
    } catch (const Exception&) {
        return;
    }
    throw std::runtime_error("Expected exception");
}

void Editing() {
    DirectedGraph<int> graph(3);
    Check(graph.AddVertex() == 3, "New vertex index");
    graph.AddEdge(0, 1, 5);
    graph.AddEdge(0, 3, 10);
    graph.AddEdge(1, 2, 20);
    graph.AddEdge(3, 1, 3);
    graph.AddEdge(3, 0, 7);
    Throws<std::invalid_argument>([&] { graph.AddEdge(0, 1, 6); });
    Throws<std::out_of_range>([&] { graph.AddEdge(4, 0, 1); });
    Throws<std::out_of_range>([&] { graph.GetEdge(0, 2); });
    Throws<std::out_of_range>([&] { graph.RemoveVertex(4); });
    graph.RemoveVertex(1);
    Check(graph.GetVertexCount() == 3, "Vertex count");
    Check(graph.GetEdgeCount(0) == 1 && graph.GetEdge(0, 0).to == 2, "Renumber target");
    Check(graph.GetEdgeCount(2) == 1 && graph.GetEdge(2, 0).cost == 7, "Renumber source");
    Check(graph.RemoveEdge(2, 0) && !graph.RemoveEdge(2, 0), "Remove only once");
    Check(graph.GetEdgeCount(0) == 1, "Reverse direction is independent");
    while (graph.GetVertexCount())
        graph.RemoveVertex(0);
    Check(graph.AddVertex() == 0, "Reuse empty graph");
}

void Search(const ISearchAlgorithm<double>& search) {
    DirectedGraph<double> graph(4);
    graph.AddEdge(3, 0, 7.5);
    graph.AddEdge(3, 1, 2.5);
    graph.AddEdge(1, 0, 1.0);
    const IDirectedGraph<double>& view = graph;

    auto goal = [](size_t v) { return v == 0; };
    auto path = search.Find(view, 3, goal);
    Check(path.cost == 3.5 && path.edges.GetLength() == 2, "Shortest path");
    Check(path.edges.Get(0).to == 1 && path.edges.Get(1).to == 0, "Path order");
    Check(search.Find(view, 0, goal).cost == 0, "Start at goal");
    Check(!search.Find(view, 2, goal).cost, "Unreachable");
    Throws<std::out_of_range>([&] { search.Find(view, 4, goal); });
    graph.AddEdge(1, 3, 1.0);
    Throws<std::logic_error>([&] { search.Find(view, 3, goal); });
    graph.RemoveEdge(1, 3);
    graph.RemoveEdge(1, 0);
    Check(search.Find(view, 3, goal).cost == 7.5, "New search after edits");
}

void Overflow(const ISearchAlgorithm<int>& search) {
    DirectedGraph<int> graph(3);
    graph.AddEdge(0, 2, 5);
    graph.AddEdge(0, 1, std::numeric_limits<int>::max());
    graph.AddEdge(1, 2, 1);
    auto goal = [](size_t v) { return v == 2; };
    Throws<std::overflow_error>([&] { search.Find(graph, 0, goal); });
    graph.RemoveEdge(0, 1);
    graph.AddEdge(0, 1, std::numeric_limits<int>::min());
    graph.RemoveEdge(1, 2);
    graph.AddEdge(1, 2, -1);
    Throws<std::overflow_error>([&] { search.Find(graph, 0, goal); });
}
int main() {
    try {
        Editing();
        Search(DFSSearch<double>{});
        Search(DynamicSearch<double>{});
        Overflow(DFSSearch<int>{});
        Overflow(DynamicSearch<int>{});
        std::cout << "Graph tests passed\n";
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
