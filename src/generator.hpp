#pragma once
#include "limits_hotel.hpp"
#include "hotel.hpp"

struct Parameters {
    int count, minCapacity, maxCapacity, minPrice, maxPrice;
    unsigned int seed;
};
Rooms Generate(const Parameters& p);