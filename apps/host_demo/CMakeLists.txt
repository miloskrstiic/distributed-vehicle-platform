add_executable(dvp_host_demo
        main.cpp
)

target_compile_features(dvp_host_demo PRIVATE cxx_std_20)

target_compile_options(dvp_host_demo PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

target_link_libraries(dvp_host_demo PRIVATE dvp_core)