#pragma once
#include "hotel_solver.hpp"
#include "room_order.hpp"
#include <string>

struct Measurement {
    std::string name;
    double averageMs = 0;
};
struct Comparison {
    int rooms = 0, guests = 0, repeats = 0;
    RoomOrder order = RoomOrder::Input;
    Representation type = Representation::Implicit;
    unsigned seed = 0;
    std::optional<Money> cost;
    ArraySequence<Measurement> measurements;
};
using Report = ArraySequence<Comparison>;

Comparison Compare(const Rooms& rooms, int guests, int repeats, const Algorithms& algorithms,
                   Representation type = Representation::Implicit,
                   RoomOrder order = RoomOrder::Input, unsigned seed = 42);
std::string ToCsv(const Report& report);
