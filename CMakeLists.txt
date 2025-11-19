cmake_minimum_required(VERSION 3.16)
project(simulator LANGUAGES CXX)

# ———————— C++ settings —————————
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# Allow Release/Debug selection
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING
      "Choose the type of build." FORCE)
endif()

# Parallel builds use all cores
include(ProcessorCount)
ProcessorCount(N)
if(N GREATER 1)
  set(CMAKE_BUILD_PARALLEL_LEVEL ${N})
endif()

# ———————— Locate LibTorch —————————
set(CMAKE_PREFIX_PATH "${PROJECT_SOURCE_DIR}/../Downloads/libtorch")
find_package(Torch REQUIRED)

if(Torch_FOUND)
  message(STATUS "Found LibTorch: ${TORCH_LIBRARIES}")
else()
  message(FATAL_ERROR "LibTorch not found")
endif()

if(Torch_FOUND)
  message(STATUS "Found LibTorch, enabling ML features")
else()
  message(STATUS "LibTorch not found, building without ML features")
endif()

# ———————— Library: lob —————————
file(GLOB_RECURSE LOB_SOURCES
     "${PROJECT_SOURCE_DIR}/src/*.cpp")

add_library(lob STATIC ${LOB_SOURCES})
target_include_directories(lob PUBLIC
    "${PROJECT_SOURCE_DIR}/include"
)

# Link LibTorch into lob if available
target_link_libraries(lob PUBLIC ${TORCH_LIBRARIES})
target_include_directories(lob PUBLIC ${TORCH_INCLUDE_DIRS})

# ———————— Executables —————————
add_executable(demo    app/main.cpp)
add_executable(backtest app/backtest.cpp)

# Both need lob (and thereby Torch)
target_link_libraries(demo    PRIVATE lob)
target_link_libraries(backtest PRIVATE lob)

# ——— Optional: sanitizer flags for Debug ———
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
  foreach(tgt lob demo backtest)
    target_compile_options(${tgt} PRIVATE -fsanitize=address,undefined)
    target_link_options   (${tgt} PRIVATE -fsanitize=address,undefined)
  endforeach()
endif()
