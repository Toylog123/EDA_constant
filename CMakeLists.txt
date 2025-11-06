cmake_minimum_required(VERSION 3.18)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(PRJ_NAME optimizations)
project(${PRJ_NAME})

# Set cpp standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Setup frontend package
cmake_policy(SET CMP0082 NEW)

SET(GALAXSIM_HOME ${CMAKE_CURRENT_SOURCE_DIR}/../Galaxsim/)
include_directories(${GALAXSIM_HOME}/include/frontend)

file(GLOB opt_src "${CMAKE_CURRENT_SOURCE_DIR}/*.cc")

set(FRONTEND_LIB_PATH ${GALAXSIM_HOME}/lib)
link_directories(${FRONTEND_LIB_PATH})

# generate dynamic library
if (NOT CMAKE_SKIP_RPATH)
    set(CMAKE_INSTALL_RPATH $ORIGIN:${FRONTEND_LIB_PATH})
endif()

add_library(${PRJ_NAME} SHARED ${opt_src})
target_link_libraries(${PRJ_NAME} PRIVATE frontend)

set(CMAKE_INSTALL_PREFIX ${CMAKE_CURRENT_SOURCE_DIR}/install)
install(TARGETS ${PRJ_NAME}
        DESTINATION lib)
