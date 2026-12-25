#include "generator.hpp"
#include <random>
#include <stdexcept>

Rooms Generate(const Parameters& p) {
    if (p.count < 1 || p.count > MaxRooms || p.minCapacity < 1 || p.minCapacity > p.maxCapacity ||
        p.maxCapacity > MaxGuests || p.minPrice < 1 || p.minPrice > p.maxPrice ||
        p.maxPrice > MaxPrice)
        throw std::invalid_argument("Проверьте количество номеров и границы диапазонов.");
    std::mt19937 engine(p.seed);
    std::uniform_int_distribution<int> beds(p.minCapacity, p.maxCapacity),
        price(p.minPrice, p.maxPrice);
    Rooms rooms;
    for (int i = 0; i < p.count; ++i)
        rooms.PushBack({101 + i, beds(engine), price(engine)});
    return rooms;
}