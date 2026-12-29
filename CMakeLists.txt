cmake_minimum_required(VERSION 3.30)
project(ngpy_core C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

# ---- ngspice via pkg-config ------------------------------------------------
find_package(PkgConfig REQUIRED)
pkg_check_modules(NGSPICE REQUIRED ngspice)

message(STATUS "ngspice via pkg-config: version ${NGSPICE_VERSION}")
message(STATUS "NGSPICE include dirs: ${NGSPICE_INCLUDE_DIRS}")
message(STATUS "NGSPICE library dirs: ${NGSPICE_LIBRARY_DIRS}")
message(STATUS "NGSPICE libs: ${NGSPICE_LIBRARIES}")

# Resolve the actual library file (preferred) so we don't rely on link search paths.
find_library(NGSPICE_LIBRARY_FILE
        NAMES ngspice libngspice
        HINTS ${NGSPICE_LIBRARY_DIRS}
        PATHS /usr/lib64 /usr/lib /lib64 /lib /usr/local/lib
)
if(NOT NGSPICE_LIBRARY_FILE)
    message(FATAL_ERROR "Could not resolve libngspice via find_library(). "
            "pkg-config said libs='${NGSPICE_LIBRARIES}' dirs='${NGSPICE_LIBRARY_DIRS}'")
endif()
message(STATUS "NGSPICE library file: ${NGSPICE_LIBRARY_FILE}")

find_package(Python3 REQUIRED COMPONENTS Interpreter Development.Module)
#find_package(Python3 REQUIRED COMPONENTS Interpreter Development.Module NumPy)

Python3_add_library(ngpy_core MODULE WITH_SOABI library.c functions.c callbacks.c utils.c)
set_target_properties(ngpy_core PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(ngpy_core PUBLIC ${NGSPICE_LIBRARY_FILE})
#target_link_libraries(ngpy PRIVATE Python3::NumPy)

add_executable(behaviortest main.c
        utils.c)
target_compile_options(behaviortest PRIVATE -Wall -Wextra -O0)