cmake_minimum_required(VERSION 3.23)

project(Kyuzo VERSION 0.1.0 LANGUAGES C CXX)

if(POLICY CMP0169)
  cmake_policy(SET CMP0169 OLD)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(KYUZO_ENABLE_TESTING "Build the Kyuzo test suite" ON)

include(FetchContent)
include(GNUInstallDirs)

set(VENDOR_DIR ${CMAKE_SOURCE_DIR}/vendor)
file(MAKE_DIRECTORY ${VENDOR_DIR})

# ---------------------------------------------------------------------------
# ContextMemory - header-only ANN helper
# ---------------------------------------------------------------------------
FetchContent_Declare(
  ContextMemory
  GIT_REPOSITORY git@github.com:barca7453/ContextMemory.git
  GIT_TAG main
  SOURCE_DIR ${VENDOR_DIR}/ContextMemory
)

FetchContent_GetProperties(ContextMemory)
if(NOT ContextMemory_POPULATED)
  message(STATUS "Fetching ContextMemory...")
  FetchContent_Populate(ContextMemory)
endif()

add_library(context_memory INTERFACE)
target_include_directories(
  context_memory
  INTERFACE
    ${ContextMemory_SOURCE_DIR}
    ${ContextMemory_SOURCE_DIR}/include
    ${ContextMemory_SOURCE_DIR}/third_party/hnswlib
)

# ---------------------------------------------------------------------------
# SQLite amalgamation - provided locally under vendor/sqlite
# ---------------------------------------------------------------------------
set(SQLITE3_AMALGAMATION_DIR ${VENDOR_DIR}/sqlite)
set(_sqlite3_c ${SQLITE3_AMALGAMATION_DIR}/sqlite3.c)

if(NOT EXISTS ${_sqlite3_c})
  message(
    FATAL_ERROR
    "Expected SQLite amalgamation at ${_sqlite3_c}. "
    "Drop sqlite3.c/.h into vendor/sqlite or update the path.")
endif()

add_library(sqlite3 STATIC ${_sqlite3_c})
target_include_directories(sqlite3 PUBLIC ${SQLITE3_AMALGAMATION_DIR})
target_compile_definitions(sqlite3
  PRIVATE
    SQLITE_THREADSAFE=2
    SQLITE_ENABLE_JSON1=1
    SQLITE_OMIT_LOAD_EXTENSION=1
)

# ---------------------------------------------------------------------------
# Kyuzo core library placeholder
# ---------------------------------------------------------------------------
add_library(kyuzo_core STATIC
  src/kyuzo.cpp
)

target_include_directories(kyuzo_core PUBLIC ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(kyuzo_core PUBLIC context_memory sqlite3)

# ---------------------------------------------------------------------------
# Testing
# ---------------------------------------------------------------------------
if(KYUZO_ENABLE_TESTING)
  include(CTest)

  find_package(Catch2 3.5 CONFIG QUIET)
  if(NOT Catch2_FOUND)
    FetchContent_Declare(
      Catch2
      GIT_REPOSITORY https://github.com/catchorg/Catch2.git
      GIT_TAG v3.5.3
      SOURCE_DIR ${VENDOR_DIR}/Catch2
    )
    FetchContent_MakeAvailable(Catch2)
    set(_catch_extras_dir ${Catch2_SOURCE_DIR}/extras)
  else()
    set(_catch_extras_dir "${Catch2_DIR}/../extras")
  endif()

  if(EXISTS "${_catch_extras_dir}/Catch.cmake")
    list(APPEND CMAKE_MODULE_PATH ${_catch_extras_dir})
  endif()
  include(Catch)

  add_executable(kyuzo_tests
    tests/test_core.cpp
  )
  target_link_libraries(kyuzo_tests PRIVATE kyuzo_core Catch2::Catch2WithMain)

  catch_discover_tests(kyuzo_tests)
endif()


