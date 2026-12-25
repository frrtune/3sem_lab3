#include "room_order.hpp"
#include <random>
#include <utility>

const char* OrderName(RoomOrder order) {
    switch (order) {
    case RoomOrder::Ascending:
        return "ascending";
    case RoomOrder::Descending:
        return "descending";
    case RoomOrder::Random:
        return "random";
    default:
        return "input";
    }
}

Rooms Reorder(const Rooms& input, RoomOrder order, unsigned seed) {
    Rooms result = input;
    if (order == RoomOrder::Input)
        return result;
    if (order == RoomOrder::Random) {
        std::mt19937 rng(seed);
        for (size_t n = result.GetLength(); n > 1; --n) {
            size_t j = std::uniform_int_distribution<size_t>(0, n - 1)(rng);
            std::swap(result.GetRef(n - 1), result.GetRef(j));
        }
        return result;
    }
    for (size_t i = 1; i < result.GetLength(); ++i) {
        auto room = result.Get(i);
        size_t j = i;
        while (j > 0) {
            auto prev = result.Get(j - 1);
            if (order == RoomOrder::Ascending ? prev.capacity <= room.capacity
                                              : prev.capacity >= room.capacity)
                break;
            result.Set(j, prev);
            --j;
        }
        result.Set(j, room);
    }
    return result;
}
