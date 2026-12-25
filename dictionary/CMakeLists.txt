add_library(dictionary INTERFACE)
target_include_directories(dictionary INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(dictionary INTERFACE containers)
