cmake_minimum_required(VERSION 3.10)

project(
    PhyDB
    LANGUAGES CXX
)

include(CTest)

if(POLICY CMP0167)
    cmake_policy(SET CMP0167 NEW)
endif()

set(CMAKE_CXX_STANDARD 17)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add sub-cmake files to the search path
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

############################################################################
# Detect if the environment variable ACT_HOME can be found
############################################################################
message(STATUS "Detecting environment variable ACT_HOME...")
if(DEFINED ENV{ACT_HOME})
    message(STATUS "Environment variable ACT_HOME detected: " $ENV{ACT_HOME})
else()
    message(FATAL_ERROR "Environment variable ACT_HOME is not found")
endif()
find_library(LEF_LIBRARY NAMES lef HINTS "$ENV{ACT_HOME}/lib")
find_library(DEF_LIBRARY NAMES def HINTS "$ENV{ACT_HOME}/lib")
if(NOT LEF_LIBRARY OR NOT DEF_LIBRARY)
  message(FATAL_ERROR "Install the Si2 LEF and DEF libraries under ACT_HOME")
endif()

option(PHYDB_ENABLE_GALOIS "Detect optional timing support" ON)
set(PHYDB_USE_GALOIS 0)
if(PHYDB_ENABLE_GALOIS)
  include(cmake/FindGaloisEDA.cmake)
endif()
configure_file(phydb/timing/config.h.in
               "${CMAKE_CURRENT_BINARY_DIR}/phydb/timing/config.h")

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build configuration" FORCE)
endif()
if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
  set(CMAKE_INSTALL_PREFIX "$ENV{ACT_HOME}" CACHE PATH "Installation prefix" FORCE)
endif()

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/lib")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
add_library(phydb STATIC
    phydb/adjacentcutspacing.cpp
    phydb/blockage.cpp
    phydb/clustercol.cpp
    phydb/common/helper.cpp
    phydb/common/logging.cpp
    phydb/component.cpp
    phydb/datatype.cpp
    phydb/defwriter.cpp
    phydb/design.cpp
    phydb/enumtypes.cpp
    phydb/gcellgrid.cpp
    phydb/iopin.cpp
    phydb/layer.cpp
    phydb/lefdefparser.cpp
    phydb/lefvia.cpp
    phydb/macro.cpp
    phydb/net.cpp
    phydb/obs.cpp
    phydb/phydb.cpp
    phydb/pin.cpp
    phydb/row.cpp
    phydb/site.cpp
    phydb/snet.cpp
    phydb/spacingtable.cpp
    phydb/spacingtableinfluence.cpp
    phydb/specialmacrorectlayout.cpp
    phydb/stats.cpp
    phydb/tech.cpp
    phydb/timing/actphydbtimingapi.cpp
    phydb/timing/techconfig.cpp
    phydb/timing/techconfigparser.cpp
    phydb/track.cpp
    phydb/viarulegenerate.cpp
)
set_target_properties(phydb PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_compile_options(phydb PRIVATE
    -Wall -Wextra -Wshadow -Wnon-virtual-dtor -Werror=return-type -pedantic)
target_include_directories(phydb PUBLIC
    "${CMAKE_CURRENT_BINARY_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "$ENV{ACT_HOME}/include")
target_link_libraries(phydb PUBLIC ${LEF_LIBRARY} ${DEF_LIBRARY})
if(PHYDB_USE_GALOIS)
  target_link_libraries(phydb PUBLIC ${Galois_LIBRARIES}
                        Boost::serialization Boost::iostreams Threads::Threads)
endif()

if(BUILD_TESTING)
  add_subdirectory(test)
endif()

install(DIRECTORY phydb/ DESTINATION include/phydb
        FILES_MATCHING PATTERN "*.h" PATTERN "timing/config.h" EXCLUDE)
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/phydb/timing/config.h"
        DESTINATION include/phydb/timing)
install(TARGETS phydb DESTINATION lib)
