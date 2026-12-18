// Copyright 2026 TriOrb, Inc.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include <dlfcn.h>

#include <gtest/gtest.h>

#include <cstdio>
#include <cstdlib>

#include "rcl_logging_interface/rcl_logging_interface.h"

#include "rcutils/allocator.h"

// The dynamic loader runs this when it finalizes this executable at process exit, after all
// exit handlers and before it finalizes the libraries that are still loaded.
// fake_logging_implementation checks the variable when it is finalized.
__attribute__((destructor))
static void
mark_final_cleanup()
{
  setenv("UNLOAD_AT_EXIT_FINAL_CLEANUP", "1", 1);
}

static void *
lookup_symbol(void * library, const char * name)
{
  void * symbol = dlsym(library, name);
  if (nullptr == symbol) {
    std::fprintf(stderr, "dlsym() failed: %s\n", dlerror());
    std::exit(3);
  }
  return symbol;
}

static void
use_logging_implementation_then_exit()
{
  unsetenv("UNLOAD_AT_EXIT_FINAL_CLEANUP");

  // rcl_logging_implementation is loaded at runtime, as by an application that loads a module
  // using ROS 2, so the destructors of its static objects run as exit handlers.
  void * library = dlopen(RCL_LOGGING_IMPLEMENTATION_LIBRARY, RTLD_NOW | RTLD_LOCAL);
  if (nullptr == library) {
    std::fprintf(stderr, "dlopen() failed: %s\n", dlerror());
    std::exit(2);
  }
  auto initialize = reinterpret_cast<decltype(rcl_logging_external_initialize) *>(
    lookup_symbol(library, "rcl_logging_external_initialize"));
  auto shutdown = reinterpret_cast<decltype(rcl_logging_external_shutdown) *>(
    lookup_symbol(library, "rcl_logging_external_shutdown"));

  // Makes rcl_logging_implementation load fake_logging_implementation, selected by
  // RCL_LOGGING_IMPLEMENTATION, then shuts it down as rcl does, which keeps it loaded.
  if (RCL_LOGGING_RET_OK != initialize(nullptr, nullptr, rcutils_get_default_allocator())) {
    std::exit(1);
  }
  if (RCL_LOGGING_RET_OK != shutdown()) {
    std::exit(1);
  }
  std::exit(0);
}

// Regression test for https://github.com/ros2/rmw_implementation/issues/301:
// when an exit handler of rcl_logging_implementation, such as an atexit() handler or the
// destructor of a static object, unloads the logging implementation library, the dynamic loader
// can also unmap rcl_logging_implementation while that handler is still running.
TEST(UnloadAtExitDeathTest, not_unloaded_by_exit_handlers) {
  EXPECT_EXIT(use_logging_implementation_then_exit(), ::testing::ExitedWithCode(0), "");
}
