add_library(hotel_ui main_window.cpp chart.cpp)
target_include_directories(hotel_ui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hotel_ui PUBLIC hotel Qt6::Widgets)
