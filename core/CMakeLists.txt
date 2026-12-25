add_library(dvp_core STATIC
        src/command_freshness.cpp
        include/dvp/motor_command.hpp
        src/motor_command.cpp
)

target_include_directories(dvp_core PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(dvp_core PUBLIC cxx_std_20)

target_compile_options(dvp_core PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)
