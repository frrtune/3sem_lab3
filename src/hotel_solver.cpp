#include "hotel_solver.hpp"
#include "search.hpp"
#include <stdexcept>

Algorithms DefaultAlgorithms() {
    static const DynamicSearch<Money> dp;
    static const DFSSearch<Money> dfs;
    Algorithm list[] = {{&dp, MaxRooms, "Динамическое программирование"},
                        {&dfs, MaxDfsRooms, "Полный перебор (DFS)"}};
    return Algorithms(list, 2);
}

namespace {
const Rooms& Validate(const Rooms& rooms, int guests) {
    if (rooms.GetLength() > MaxRooms || guests < 1 || guests > MaxGuests)
        throw std::invalid_argument("Введите от 1 до 1000 туристов и до 200 номеров.");
    for (size_t i = 0; i < rooms.GetLength(); ++i) {
        auto r = rooms.Get(i);
        if (r.price > MaxPrice || r.capacity > MaxGuests)
            throw std::invalid_argument("Превышены ограничения номера.");
    }
    return rooms;
}
}

HotelSolver::HotelSolver(const Rooms& rooms, int guests, Representation type)
    : model_(Validate(rooms, guests), guests), count_(rooms.GetLength()) {
    if (type == Representation::Explicit) {
        explicit_.emplace(model_.GetVertexCount());
        for (size_t v = 0; v < model_.GetVertexCount(); ++v) {
            for (size_t j = 0; j < model_.GetEdgeCount(v); ++j) {
                auto e = model_.GetEdge(v, j);
                explicit_->AddEdge(v, e.to, e.cost);
            }
        }
    }
}
Placement HotelSolver::Solve(const Algorithm& algorithm) const {
    if (!algorithm.search || algorithm.roomLimit < 1 || count_ > size_t(algorithm.roomLimit))
        throw std::invalid_argument("Превышен лимит алгоритма. Для DFS допустимо до 20 номеров.");
    const IDirectedGraph<Money>* graph = &model_;
    if (explicit_)
        graph = &*explicit_;
    auto path = algorithm.search->Find(*graph, model_.GetStart(),
                                       [this](size_t v) { return model_.IsGoal(v); });
    Placement result;
    result.cost = path.cost;
    size_t v = model_.GetStart();
    for (size_t i = 0; i < path.edges.GetLength(); ++i) {
        auto edge = path.edges.Get(i);
        if (model_.Remaining(edge.to) < model_.Remaining(v)) {
            Room room = model_.GetRoom(i);
            result.chosen.PushBack(room);
            result.capacity += room.capacity;
        }
        v = edge.to;
    }
    return result;
}
