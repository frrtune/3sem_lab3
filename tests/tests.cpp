#include "benchmark.hpp"
#include "generator.hpp"
#include <iostream>
#include <stdexcept>

#define CHECK(condition)                                                                           \
    do {                                                                                           \
        if (!(condition))                                                                          \
            throw std::runtime_error(#condition);                                                  \
    } while (false)

template <class F> void Invalid(F operation) {
    try {
        operation();
    } catch (const std::invalid_argument&) {
        return;
    }
    throw std::runtime_error("Expected invalid_argument");
}

Rooms Example() {
    Room list[] = {{101, 1, 1500}, {102, 2, 2500}, {103, 3, 3500}, {104, 4, 5000}};
    return Rooms(list, 4);
}

void CheckSolution(const Rooms& rooms, int guests, std::optional<Money> cost) {
    auto methods = DefaultAlgorithms();
    for (auto type : {Representation::Implicit, Representation::Explicit}) {
        HotelSolver solver(rooms, guests, type);
        for (size_t j = 0; j < methods.GetLength(); ++j) {
            auto p = solver.Solve(methods.Get(j));
            CHECK(p.cost == cost);
            Money sum = 0;
            int places = 0;
            size_t next = 0;
            for (size_t i = 0; i < p.chosen.GetLength(); ++i) {
                auto r = p.chosen.Get(i);
                while (next < rooms.GetLength() && rooms.Get(next).id != r.id)
                    ++next;
                CHECK(next < rooms.GetLength());
                auto original = rooms.Get(next++);
                sum += original.price;
                places += original.capacity;
            }
            CHECK(places == p.capacity);
            if (cost) {
                CHECK(sum == *cost);
                CHECK(places >= guests);
            } else
                CHECK(p.chosen.GetLength() == 0);
        }
    }
}
void GraphTest() {
    HotelGraph g(Example(), 5);
    CHECK(g.GetStart() == 5 && g.GetVertexCount() == 30);
    auto skip = g.GetEdge(5, 0), take = g.GetEdge(5, 1);
    CHECK(skip.to == 11 && skip.cost == 0);
    CHECK(take.to == 10 && take.cost == 1500);
    CHECK(g.IsGoal(12) && g.GetEdgeCount(12) == 0);
    CHECK(!g.IsGoal(25) && g.GetEdgeCount(25) == 0);
}

void Examples() {
    CheckSolution(Example(), 5, 6000);
    CheckSolution(Example(), 11, std::nullopt);
    CheckSolution({}, 1, std::nullopt);
    Rooms rooms;
    rooms.PushBack({1, 3, 100});
    CheckSolution(rooms, 2, 100);
    CheckSolution(rooms, 4, std::nullopt);
    rooms.PushBack({2, 3, 100});
    CheckSolution(rooms, 3, 100);
    rooms.PushBack({3, 6, 150});
    CheckSolution(rooms, 6, 150);
}

void Rejections() {
    Invalid([] { HotelGraph g({}, 0); });
    Invalid([] { HotelGraph g(Generate({2, 1, 2, 3, 2, 0}), 1); });
    Invalid([] { Compare(Example(), 2, 0, DefaultAlgorithms()); });
    Rooms rooms = Example();
    rooms.PushBack({101, 2, 45});
    Invalid([&] { HotelGraph g(rooms, 1); });
    rooms.Set(4, {105, 0, 45});
    Invalid([&] { HotelGraph g(rooms, 1); });
    rooms.Set(4, {105, 2, -1});
    Invalid([&] { HotelGraph g(rooms, 1); });
}

void RandomCases() {
    for (unsigned seed = 1; seed <= 80; ++seed) {
        auto rooms = Generate({8, 1, 4, 100, 900, seed});
        int guests = 1 + int(seed % 25);
        std::optional<Money> best;
        // Независимая проверка по битовым маскам всех подмножеств.
        for (int mask = 0; mask < 256; ++mask) {
            Money cost = 0;
            int beds = 0;
            for (int i = 0; i < 8; ++i)
                if (mask & (1 << i)) {
                    auto r = rooms.Get(i);
                    cost += r.price;
                    beds += r.capacity;
                }
            if (beds >= guests && (!best || cost < *best))
                best = cost;
        }
        CheckSolution(rooms, guests, best);
    }
}

void Limits() {
    HotelSolver g(Generate({MaxRooms, 5, 5, MaxPrice, MaxPrice, 0}), MaxGuests);
    Invalid([&] { g.Solve(DefaultAlgorithms().Get(1)); });
    CHECK(g.Solve(DefaultAlgorithms().Get(0)).cost == Money(MaxPrice) * MaxRooms);
}

void Timing() {
    Report rows;
    auto methods = DefaultAlgorithms();
    for (auto order :
         {RoomOrder::Input, RoomOrder::Ascending, RoomOrder::Descending, RoomOrder::Random}) {
        auto row = Compare(Example(), 5, 2, methods, Representation::Explicit, order);
        CHECK(row.measurements.GetLength() == 2 && row.cost == 6000);
        for (size_t i = 0; i < 2; ++i)
            CHECK(row.measurements.Get(i).averageMs >= 0);
        rows.PushBack(row);
    }
    auto shuffled = Reorder(Example(), RoomOrder::Random, 87);
    auto desc = Reorder(shuffled, RoomOrder::Descending, 0);
    auto asc = Reorder(shuffled, RoomOrder::Ascending, 0);
    for (int i = 0; i < 4; ++i) {
        CHECK(desc.Get(i).capacity == 4 - i && asc.Get(i).capacity == i + 1);
        CHECK(shuffled.Get(i).id == Reorder(Example(), RoomOrder::Random, 87).Get(i).id);
    }
    auto csv = ToCsv(rows);
    CHECK(csv.find("4,5,2,explicit,ascending") != std::string::npos);
    CHECK(csv.find("DFS") != std::string::npos && csv.find("DP") != std::string::npos);
    CHECK(!Compare(Example(), 11, 1, methods).cost);
    Algorithms one;
    one.PushBack(methods.Get(0));
    CHECK(Compare(Example(), 5, 1, one).measurements.GetLength() == 1);
    Invalid([] { Compare(Example(), 5, 1, Algorithms{}); });
}
int main() {
    try {
        GraphTest();
        Examples();
        Rejections();
        RandomCases();
        Limits();
        Timing();
        std::cout << "6 test groups passed\n";
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
