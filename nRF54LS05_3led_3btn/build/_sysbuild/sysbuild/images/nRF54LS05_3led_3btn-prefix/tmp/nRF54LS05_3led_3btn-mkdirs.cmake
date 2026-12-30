# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file LICENSE.rst or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION ${CMAKE_VERSION}) # this file comes with cmake

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "/Users/alf-pc/STM32Cube/Projects/nRF54/nRF54LS05_3led_3btn")
  file(MAKE_DIRECTORY "/Users/alf-pc/STM32Cube/Projects/nRF54/nRF54LS05_3led_3btn")
endif()
file(MAKE_DIRECTORY
  "/Users/alf-pc/STM32Cube/Projects/nRF54/nRF54LS05_3led_3btn/build/nRF54LS05_3led_3btn"
  "/Users/alf-pc/STM32Cube/Projects/nRF54/nRF54LS05_3led_3btn/build/_sysbuild/sysbuild/images/nRF54LS05_3led_3btn-prefix"
  "/Users/alf-pc/STM32Cube/Projects/nRF54/nRF54LS05_3led_3btn/build/_sysbuild/sysbuild/images/nRF54LS05_3led_3btn-prefix/tmp"
  "/Users/alf-pc/STM32Cube/Projects/nRF54/nRF54LS05_3led_3btn/build/_sysbuild/sysbuild/images/nRF54LS05_3led_3btn-prefix/src/nRF54LS05_3led_3btn-stamp"
  "/Users/alf-pc/STM32Cube/Projects/nRF54/nRF54LS05_3led_3btn/build/_sysbuild/sysbuild/images/nRF54LS05_3led_3btn-prefix/src"
  "/Users/alf-pc/STM32Cube/Projects/nRF54/nRF54LS05_3led_3btn/build/_sysbuild/sysbuild/images/nRF54LS05_3led_3btn-prefix/src/nRF54LS05_3led_3btn-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/Users/alf-pc/STM32Cube/Projects/nRF54/nRF54LS05_3led_3btn/build/_sysbuild/sysbuild/images/nRF54LS05_3led_3btn-prefix/src/nRF54LS05_3led_3btn-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/Users/alf-pc/STM32Cube/Projects/nRF54/nRF54LS05_3led_3btn/build/_sysbuild/sysbuild/images/nRF54LS05_3led_3btn-prefix/src/nRF54LS05_3led_3btn-stamp${cfgdir}") # cfgdir has leading slash
endif()
