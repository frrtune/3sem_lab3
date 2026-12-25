add_library(hotel hotel.cpp hotel_solver.cpp room_order.cpp generator.cpp benchmark.cpp)
target_include_directories(hotel PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hotel PUBLIC graph PRIVATE dictionary)
