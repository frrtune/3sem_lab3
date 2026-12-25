#include "benchmark.hpp"
#include <chrono>
#include <iomanip>
#include <locale>
#include <sstream>
#include <stdexcept>

Comparison Compare(const Rooms& rooms, int guests, int repeats, const Algorithms& algorithms,
                   Representation type, RoomOrder order, unsigned seed) {
    if (repeats < 1 || repeats > 10 || rooms.GetLength() == 0 || algorithms.GetLength() == 0)
        throw std::invalid_argument("Нужны номера, алгоритмы и от 1 до 10 повторов.");
    Comparison row;
    row.rooms = int(rooms.GetLength());
    row.guests = guests;
    row.repeats = repeats;
    row.order = order;
    row.type = type;
    row.seed = seed;
    for (size_t i = 0; i < algorithms.GetLength(); ++i) {
        auto a = algorithms.Get(i);
        if (!a.search || row.rooms > a.roomLimit)
            throw std::invalid_argument("Слишком много номеров для сравнения.");
        row.measurements.PushBack({a.search->GetName(), 0});
    }
    HotelSolver solver(Reorder(rooms, order, seed), guests, type);
    using Clock = std::chrono::steady_clock;
    size_t count = algorithms.GetLength();
    for (int r = 0; r < repeats; ++r) {
        for (size_t j = 0; j < count; ++j) {
            size_t i = (j + r) % count;
            auto algorithm = algorithms.Get(i);
            auto begin = Clock::now();
            auto result = solver.Solve(algorithm);
            auto end = Clock::now();
            row.measurements.GetRef(i).averageMs +=
                std::chrono::duration<double, std::milli>(end - begin).count();
            if (r == 0 && j == 0)
                row.cost = result.cost;
            else if (row.cost != result.cost)
                throw std::logic_error("Результаты поиска расходятся.");
        }
    }
    for (size_t i = 0; i < count; ++i)
        row.measurements.GetRef(i).averageMs /= repeats;
    return row;
}

std::string ToCsv(const Report& report) {
    std::ostringstream out;
    out.imbue(std::locale::classic());
    out << "rooms,guests,repeats,graph,order,seed,algorithm,average_ms,min_cost_rub\n"
        << std::fixed << std::setprecision(7);
    for (size_t i = 0; i < report.GetLength(); ++i) {
        const auto& row = report.GetRef(i);
        for (size_t j = 0; j < row.measurements.GetLength(); ++j) {
            const auto& m = row.measurements.GetRef(j);
            out << row.rooms << ',' << row.guests << ',' << row.repeats << ','
                << (row.type == Representation::Explicit ? "explicit" : "implicit") << ','
                << OrderName(row.order) << ',' << row.seed << ',' << std::quoted(m.name, '"', '"')
                << ',' << m.averageMs << ',';
            if (row.cost)
                out << *row.cost;
            out << '\n';
        }
    }
    return out.str();
}
