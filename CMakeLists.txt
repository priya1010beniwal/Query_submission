cmake_minimum_required(VERSION 3.10)
project(tpch_query5 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Add compiler flags for C++11
if(MSVC)
    add_compile_options(/std:c++11)
else()
    add_compile_options(-std=c++11 -pthread)
endif()

# Add executable target
add_executable(tpch_query5 src/main.cpp src/query5.cpp)

# Include directories
target_include_directories(tpch_query5 PRIVATE include)

# Enable C++11 features
target_compile_features(tpch_query5 PRIVATE cxx_std_11)

# Link libraries (threading is handled internally, no external library needed for this implementation)
# find_package(Threads REQUIRED)
# target_link_libraries(tpch_query5 PRIVATE Threads::Threads)

# Install target (optional)
# install(TARGETS tpch_query5 DESTINATION bin) 