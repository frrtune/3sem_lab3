#pragma once
#include "hotel.hpp"

enum class RoomOrder { Input, Random, Ascending, Descending };
Rooms Reorder(const Rooms& input, RoomOrder order, unsigned seed);
const char* OrderName(RoomOrder order);
