cmake_minimum_required(VERSION 3.16)
project(mldsa-native C)

# Default parameter set; user may override with -DMLD_CONFIG_PARAMETER_SET=87
set(MLD_CONFIG_PARAMETER_SET "87" CACHE STRING "ML-DSA parameter set (44/65/87)")

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Collect library sources from mldsa/src and fips202
file(GLOB MLDSA_SRC
  "${CMAKE_SOURCE_DIR}/mldsa/src/*.c"
  "${CMAKE_SOURCE_DIR}/mldsa/src/fips202/*.c"
)

add_library(mldsa STATIC ${MLDSA_SRC})

# If test-provided deterministic RNG is available, compile it into the
# library so tests and library symbols resolve.
if(EXISTS "${CMAKE_SOURCE_DIR}/test/notrandombytes/notrandombytes.c")
  target_sources(mldsa PRIVATE "${CMAKE_SOURCE_DIR}/test/notrandombytes/notrandombytes.c")
endif()

target_include_directories(mldsa
  PUBLIC
    ${CMAKE_SOURCE_DIR}/mldsa/src
    ${CMAKE_SOURCE_DIR}/mldsa
)

# Pass the parameter set as a compile-time define so headers pick it up
target_compile_definitions(mldsa PUBLIC MLD_CONFIG_PARAMETER_SET=${MLD_CONFIG_PARAMETER_SET})

# Create test executable (only the main test harness)
add_executable(test_mldsa
  test/test_mldsa.c
)

target_include_directories(test_mldsa PRIVATE
  ${CMAKE_SOURCE_DIR}/mldsa/src
  ${CMAKE_SOURCE_DIR}/mldsa
  ${CMAKE_SOURCE_DIR}/test
)

target_compile_definitions(test_mldsa PRIVATE MLD_CONFIG_PARAMETER_SET=${MLD_CONFIG_PARAMETER_SET})

target_link_libraries(test_mldsa PRIVATE mldsa)

enable_testing()
add_test(NAME test_mldsa COMMAND test_mldsa)

message(STATUS "Configured mldsa-native with MLD_CONFIG_PARAMETER_SET=${MLD_CONFIG_PARAMETER_SET}")
