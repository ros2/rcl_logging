cmake_minimum_required(VERSION 3.20)

project(rcl_logging_implementation)

if(NOT WIN32)
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(ament_cmake_ros_core REQUIRED)
find_package(rcl_logging_interface REQUIRED)
find_package(rcpputils REQUIRED)
find_package(rcutils REQUIRED)

# This package only provides dynamic loading capabilities.
# For static linking, rcl should link directly to the specific implementation.
message(STATUS "Building rcl_logging_implementation for dynamic loading")

# Set default logging implementation
# Priority: CMake argument (-D) > Environment variable at build time > Default
if(DEFINED ENV{DEFAULT_RCL_LOGGING_IMPLEMENTATION})
  set(DEFAULT_RCL_LOGGING_IMPLEMENTATION "$ENV{DEFAULT_RCL_LOGGING_IMPLEMENTATION}" CACHE STRING
      "Default logging implementation to load if RCL_LOGGING_IMPLEMENTATION environment variable is not set at runtime")
else()
  set(DEFAULT_RCL_LOGGING_IMPLEMENTATION "rcl_logging_spdlog" CACHE STRING
      "Default logging implementation to load if RCL_LOGGING_IMPLEMENTATION environment variable is not set at runtime")
endif()
message(STATUS "Default logging implementation: ${DEFAULT_RCL_LOGGING_IMPLEMENTATION}")

# Create the library
set(${PROJECT_NAME}_sources
  src/functions.cpp
)

add_library(${PROJECT_NAME} ${${PROJECT_NAME}_sources})

target_compile_definitions(${PROJECT_NAME} PRIVATE
  "DEFAULT_RCL_LOGGING_IMPLEMENTATION=${DEFAULT_RCL_LOGGING_IMPLEMENTATION}")

# Causes the visibility macros to use dllexport rather than dllimport,
# which is appropriate when building the dll but not consuming it.
target_compile_definitions(${PROJECT_NAME} PRIVATE
  "RCL_LOGGING_IMPLEMENTATION_BUILDING_DLL"
  "RCL_LOGGING_INTERFACE_BUILDING_DLL")

target_link_libraries(${PROJECT_NAME} PUBLIC
  rcl_logging_interface::rcl_logging_interface
  rcutils::rcutils)

target_link_libraries(${PROJECT_NAME} PRIVATE
  ament_cmake_ros_core::ament_ros_defaults
  rcpputils::rcpputils)

install(TARGETS ${PROJECT_NAME} EXPORT ${PROJECT_NAME}
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin)

# Export modern CMake targets
ament_export_targets(${PROJECT_NAME})

ament_export_dependencies(rcl_logging_interface rcutils)

if(BUILD_TESTING)
  # Causes symbols to be exposed for tests to use.
  target_compile_definitions(${PROJECT_NAME} PRIVATE
    "RCL_LOGGING_IMPLEMENTATION_DEFAULT_VISIBILITY=RCL_LOGGING_IMPLEMENTATION_PUBLIC")

  find_package(ament_lint_auto REQUIRED)
  ament_lint_auto_find_test_dependencies()

  find_package(ament_cmake_gtest REQUIRED)
  find_package(rcl_logging_noop REQUIRED)
  find_package(rcl_logging_spdlog REQUIRED)

  ament_add_gtest(test_logging_implementation test/test_logging_implementation.cpp)
  if(TARGET test_logging_implementation)
    target_link_libraries(test_logging_implementation
      ${PROJECT_NAME}
      ament_cmake_ros_core::ament_ros_defaults
      rcpputils::rcpputils
      rcutils::rcutils)
  endif()

  if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    # A logging implementation that ends the process with an error if an exit handler unloads it.
    add_library(fake_logging_implementation SHARED test/fake_logging_implementation.c)
    target_link_libraries(fake_logging_implementation PRIVATE
      ament_cmake_ros_core::ament_ros_defaults
      rcl_logging_interface::rcl_logging_interface
      rcutils::rcutils)

    # The test loads rcl_logging_implementation at runtime, so it does not link it.
    ament_add_gtest(test_unload_at_exit test/test_unload_at_exit.cpp
      APPEND_LIBRARY_DIRS "${CMAKE_CURRENT_BINARY_DIR}"
      ENV RCL_LOGGING_IMPLEMENTATION=fake_logging_implementation)
    if(TARGET test_unload_at_exit)
      add_dependencies(test_unload_at_exit ${PROJECT_NAME} fake_logging_implementation)
      target_compile_definitions(test_unload_at_exit PRIVATE
        "RCL_LOGGING_IMPLEMENTATION_LIBRARY=\"$<TARGET_FILE:${PROJECT_NAME}>\"")
      target_link_libraries(test_unload_at_exit
        ament_cmake_ros_core::ament_ros_defaults
        rcl_logging_interface::rcl_logging_interface
        rcutils::rcutils
        ${CMAKE_DL_LIBS})
    endif()
  endif()
endif()

ament_package()
