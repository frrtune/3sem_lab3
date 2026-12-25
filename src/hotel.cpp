#include "hotel.hpp"
#include <stdexcept>
#include "rb_tree_dictionary.hpp"
#include <limits>

HotelGraph::HotelGraph(const Rooms& rooms, int guests) : rooms_(rooms), guests_(guests) {
    if (guests < 1 || rooms.GetLength() >= std::numeric_limits<size_t>::max() / (guests_ + 1))
        throw std::invalid_argument("Недопустимое число туристов или номеров.");
    RBTreeDictionary<int, bool> ids;
    for (size_t i = 0; i < rooms.GetLength(); ++i) {
        auto r = rooms.Get(i);
        if (r.id <= 0 || r.price <= 0 || r.capacity <= 0)
            throw std::invalid_argument("Проверьте номер, вместимость и стоимость.");
        if (ids.Contains(r.id))
            throw std::invalid_argument("Номера комнат должны быть уникальными.");
        ids.Add(r.id, true);
    }
}

size_t HotelGraph::GetStart() const {
    return guests_;
}
size_t HotelGraph::GetVertexCount() const {
    return (rooms_.GetLength() + 1) * (guests_ + 1);
}
bool HotelGraph::IsGoal(size_t v) const {
    if (v >= GetVertexCount())
        throw std::out_of_range("Unknown vertex");
    return v % (guests_ + 1) == 0;
}
size_t HotelGraph::GetEdgeCount(size_t v) const {
    return IsGoal(v) || v / (guests_ + 1) == rooms_.GetLength() ? 0 : 2;
}
Edge<Money> HotelGraph::GetEdge(size_t v, size_t index) const {
    if (index >= GetEdgeCount(v))
        throw std::out_of_range("Unknown edge");
    size_t stride = guests_ + 1, i = v / stride, k = v % stride;
    if (index == 0)
        return {v + stride, 0};
    Room r = rooms_.Get(i);
    size_t capacity = r.capacity;
    size_t left = k > capacity ? k - capacity : 0;
    return {(i + 1) * stride + left, r.price};
}

size_t HotelGraph::Remaining(size_t vertex) const {
    if (vertex >= GetVertexCount())
        throw std::out_of_range("Unknown vertex");
    return vertex % (guests_ + 1);
}
Room HotelGraph::GetRoom(size_t index) const {
    return rooms_.Get(index);
}