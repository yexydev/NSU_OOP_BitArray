add_library(bit_array STATIC
    BitArray.cpp
    BitArray.h
)

target_include_directories(bit_array PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
