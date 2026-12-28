cmake_minimum_required(VERSION 3.20)
project(modern_cpp_exercises LANGUAGES CXX)

option(EXERCISES_SOLUTIONS "Also build the tests against the reference solutions" OFF)
option(EXERCISES_SANITIZE "Build with AddressSanitizer and UndefinedBehaviorSanitizer (GCC/Clang)" OFF)

set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug)
endif()

if(EXERCISES_SANITIZE)
  add_compile_options(-fsanitize=address,undefined -fno-sanitize-recover=all)
  add_link_options(-fsanitize=address,undefined)
endif()

# Catch2 itself is built as C++17 so that it can print std::string_view and
# friends in the C++17 and later exercises.
if(POLICY CMP0135)
  cmake_policy(SET CMP0135 NEW)
endif()
include(FetchContent)
FetchContent_Declare(Catch2
  URL https://github.com/catchorg/Catch2/archive/refs/tags/v3.16.1.tar.gz
  URL_HASH SHA256=d16bd1b8b2364918bd472cb216394acb93bde6784890df0d91bccfb3f28d777d)
set(CMAKE_CXX_STANDARD 17)
FetchContent_MakeAvailable(Catch2)
unset(CMAKE_CXX_STANDARD)

find_package(Threads REQUIRED)
enable_testing()

# The tests include the exercise header with <>, because "" would always find the
# starter next to test.cpp, even when testing a solution.
function(add_exercise_test target test_name header_dir test_file standard)
  add_executable(${target} ${test_file})
  target_include_directories(${target} PRIVATE ${header_dir})
  target_link_libraries(${target} PRIVATE Catch2::Catch2WithMain Threads::Threads)
  set_target_properties(${target} PROPERTIES CXX_STANDARD ${standard})
  if(MSVC)
    target_compile_options(${target} PRIVATE /W4 /wd4100)
  else()
    # Starters have unused parameters until you fill them in.
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wno-unused-parameter)
  endif()
  add_test(NAME ${test_name} COMMAND ${target})
  set_tests_properties(${test_name} PROPERTIES TIMEOUT 30)
endfunction()

# add_exercise(<11|14|17|20|23> <directory> <header name without .hpp>)
function(add_exercise standard name header)
  set(dir cpp${standard}/${name})
  set(target cpp${standard}_${name})

  # Catch2 v3 needs C++14, so the C++11 tests are compiled as C++14.
  # The header is also compiled alone as C++11, to catch newer features.
  set(test_standard ${standard})
  if(standard EQUAL 11)
    set(test_standard 14)
  endif()

  set(variants "${target}|cpp${standard}.${name}|${dir}")
  if(EXERCISES_SOLUTIONS)
    list(APPEND variants "solution_${target}|solution.cpp${standard}.${name}|solutions/${dir}")
  endif()

  foreach(variant IN LISTS variants)
    string(REPLACE "|" ";" parts "${variant}")
    list(GET parts 0 variant_target)
    list(GET parts 1 test_name)
    list(GET parts 2 header_dir)
    add_exercise_test(${variant_target} ${test_name}
      ${CMAKE_CURRENT_SOURCE_DIR}/${header_dir} ${dir}/test.cpp ${test_standard})

    if(standard EQUAL 11)
      set(check ${CMAKE_CURRENT_BINARY_DIR}/${variant_target}_cxx11.cpp)
      file(WRITE ${check}.in "#include \"${header}.hpp\"\n")
      configure_file(${check}.in ${check} COPYONLY)
      add_library(${variant_target}_cxx11 OBJECT ${check})
      target_include_directories(${variant_target}_cxx11 PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/${header_dir})
      set_target_properties(${variant_target}_cxx11 PROPERTIES CXX_STANDARD 11)
      add_dependencies(${variant_target} ${variant_target}_cxx11)
    endif()
  endforeach()
endfunction()

add_exercise(11 01_move_semantics int_buffer)
add_exercise(11 02_lambdas lambdas)
add_exercise(11 03_smart_pointers tree)
add_exercise(11 04_threads queue)

add_exercise(14 01_generic_lambdas generic_lambdas)
add_exercise(14 02_make_unique shapes)
add_exercise(14 03_constexpr compile_time)

add_exercise(17 01_optional_string_view config)
add_exercise(17 02_variant payment)
add_exercise(17 03_if_constexpr to_text)

add_exercise(20 01_concepts numeric)
add_exercise(20 02_ranges people)
add_exercise(20 03_spaceship_span version)
add_exercise(20 04_coroutines generator)

# std::expected and the C++23 views are missing from older standard libraries,
# and from Clang 18 and earlier when it uses libstdc++.
include(CheckCXXSourceCompiles)
set(CMAKE_CXX_STANDARD 23)
check_cxx_source_compiles("
#include <expected>
#include <ranges>
#include <vector>
int main() {
  std::vector<int> v{1, 2};
  for (auto [a, b] : std::views::zip(v, v)) { (void)a; (void)b; }
  for (auto [a, b] : v | std::views::adjacent<2>) { (void)a; (void)b; }
  for (auto [i, a] : v | std::views::enumerate) { (void)i; (void)a; }
  std::expected<int, int> e{1};
  return e.transform([](int x) { return x; }).value();
}" EXERCISES_HAVE_CXX23_LIBRARY)
unset(CMAKE_CXX_STANDARD)

if(EXERCISES_HAVE_CXX23_LIBRARY)
  add_exercise(23 01_expected endpoint)
  add_exercise(23 02_views series)
else()
  message(WARNING "Skipping cpp23/01_expected and cpp23/02_views: this compiler "
    "and standard library do not support them. GCC 13 or later does.")
endif()
add_exercise(23 03_subscript grid)
