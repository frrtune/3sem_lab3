#pragma once
#include "hotel.hpp"
#include "directed_graph.hpp"
#include "isearch_algorithm.hpp"
#include "limits_hotel.hpp"
#include <optional>

enum class Representation { Implicit, Explicit };
struct Placement {
    std::optional<Money> cost;
    ArraySequence<Room> chosen;
    long long capacity = 0;
};

struct Algorithm {
    const ISearchAlgorithm<Money>* search = nullptr;
    int roomLimit = MaxRooms;
    const char* title = "";
};
using Algorithms = ArraySequence<Algorithm>;
Algorithms DefaultAlgorithms();

class HotelSolver {
    HotelGraph model_;
    std::optional<DirectedGraph<Money>> explicit_;
    size_t count_;

public:
    HotelSolver(const Rooms& rooms, int guests, Representation type = Representation::Implicit);
    Placement Solve(const Algorithm& algorithm) const;
};
