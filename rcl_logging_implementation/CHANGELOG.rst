^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
Changelog for package rcl_logging_implementation
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

3.5.2 (2026-12-04)
------------------
* Use std::filesystem::path overloads from rcpputils (`#153 <https://github.com/ros2/rcl_logging//issues/153>`_)
* Contributors: Michael Carroll

3.5.1 (2026-10-23)
------------------
* Switch from ament_cmake_ros to just ament_cmake (`#147 <https://github.com/ros2/rcl_logging//issues/147>`_)
* Use the SPDX identifier Apache-2.0 in package.xml license tags (`#144 <https://github.com/ros2/rcl_logging//issues/144>`_)
* Including missing dependencies (`#143 <https://github.com/ros2/rcl_logging//issues/143>`_)
* Include what you use (`#142 <https://github.com/ros2/rcl_logging//issues/142>`_)
* use C++ 20 in default. (`#141 <https://github.com/ros2/rcl_logging//issues/141>`_)
* Contributors: Alejandro Hernández Cordero, Christophe Bedard, Michael Carroll, Tomoya Fujita

3.5.0 (2026-05-06)
------------------

3.4.1 (2026-03-07)
------------------

3.4.0 (2026-01-28)
------------------
* update rcl_logging_implementation architecture diagram. (`#137 <https://github.com/ros2/rcl_logging/issues/137>`_)
* rcl logging implementation (`#135 <https://github.com/ros2/rcl_logging/issues/135>`_)
  * 1st draft bring-up for rcl_logging_implementation package.
  * add test_logging_implementation to check dynamic loading.
  * address Copilot review comments.
  * fix: correct visibility macro for DLL export in CMakeLists.txt
  * add visibility control with RCL_LOGGING_IMPLEMENTATION_DEFAULT_VISIBILITY.
  * load the all symbols at the initialization.
  * Use goto pattern to eliminate the cleanup duplication.
  * Add basic design doc of rmw_logging_implementation.
  * use RCPPUTILS_SCOPE_EXIT instead of goto statement.
  * logging visibility macro was incorrect.
  * logging symbols stay until the peocess actually exits.
  ---------
  Co-authored-by: Barry Xu <barry.xu@sony.com>
* Contributors: Tomoya Fujita
