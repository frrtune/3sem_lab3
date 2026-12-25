#pragma once

#include "idirected_graph.hpp"
#include "array_sequence/array_sequence.hpp"

using Money = long long;

struct Room {
    int id = 0, capacity = 0;
    Money price = 0;
};

using Rooms = ArraySequence<Room>;

class HotelGraph : public IDirectedGraph<Money> {
private:
    Rooms rooms_;
    size_t guests_;

public:
    HotelGraph(const Rooms& rooms, int guests);
    size_t GetStart() const;
    size_t GetVertexCount() const override;
    bool IsGoal(size_t v) const;
    size_t GetEdgeCount(size_t v) const override;
    Edge<Money> GetEdge(size_t v, size_t index) const override;
    size_t Remaining(size_t vertex) const;
    Room GetRoom(size_t index) const;
};