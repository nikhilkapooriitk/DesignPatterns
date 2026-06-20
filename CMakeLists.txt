cmake_minimum_required(VERSION 3.10)

# Project name and language
project(MyApp LANGUAGES CXX)

# Force use of g++ (optional). Remove or override if you prefer toolchain files.
if(NOT DEFINED CMAKE_CXX_COMPILER)
  set(CMAKE_CXX_COMPILER "g++" CACHE STRING "C++ compiler" FORCE)
endif()

# Use a modern C++ standard and avoid compiler-specific extensions
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Optional: put build outputs in predictable places
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Add library target from PaymentInterface.cpp (public header PaymentInterface.h)
add_library(PaymentInterfaceLib STATIC PaymentInterface.cpp)
target_include_directories(PaymentInterfaceLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Add library target from CartSystem.cpp (public header CartSystem.h)
add_library(CartSystemLib STATIC CartSystem.cpp)
target_include_directories(CartSystemLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Add executable from main.cpp
add_executable(CartSystem main.cpp)

# Link the library into the executable
target_link_libraries(CartSystem PRIVATE PaymentInterfaceLib CartSystemLib)

# Optional: show compiler warnings
if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
  target_compile_options(PaymentInterfaceLib PRIVATE -Wall -Wextra -Wpedantic)
  target_compile_options(CartSystem PRIVATE -Wall -Wextra -Wpedantic)
endif()
