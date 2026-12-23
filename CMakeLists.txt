cmake_minimum_required(VERSION 3.23)

project(lleng
  VERSION 0.0.1
  LANGUAGES C CXX
)
set(CMAKE_C_EXTENSIONS OFF)

# Compilation options for the library

option(BUILD_SHARED_LIBS "Build engine as a shared library (.so/.dylib/.dll)" OFF)
option(LLENG_THREADSAFE "Enables thread-safe mutex hooks in lleng_os_services" ON)
option(LLENG_ENABLE_AUTHORING "Enable additional lleng_request() types for langpack authoring" OFF)
option(BUILD_TESTING "Build C/C++ unit tests and header compatibility smoke tests" ON)

# Configure all targets (in subdirectories)

add_subdirectory(src)
add_subdirectory(deps)
if(BUILD_TESTING)
  enable_testing()
  add_subdirectory(tests)
endif()

# Installation instructions

include(GNUInstallDirs)

set(lleng_install_targets lleng)
if(LLENG_ENABLE_AUTHORING)
  list(APPEND lleng_install_targets lleng-author)
endif()

install(
  TARGETS  ${lleng_install_targets}
  EXPORT   llengTargets
  FILE_SET interfaceHeaders DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
  FILE_SET publicHeaders    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(
  EXPORT      llengTargets
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/lleng
  NAMESPACE   lleng::
)

include(CMakePackageConfigHelpers)

write_basic_package_version_file(
  ${CMAKE_CURRENT_BINARY_DIR}/llengConfigVersion.cmake
  COMPATIBILITY ExactVersion
)

install(
  FILES
    cmake/llengConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/llengConfigVersion.cmake
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/lleng
)