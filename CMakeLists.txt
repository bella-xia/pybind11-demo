cmake_minimum_required(VERSION 3.12)
project(pybind11_doc LANGUAGES CXX)

set(PYBIND11_FINDPYTHON ON)
set(CMAKE_PREFIX_PATH "${CMAKE_SOURCE_DIR}/extern/pybind11/install/share/cmake/pybind11/")
find_package(pybind11 CONFIG REQUIRED)

set(CSRC_DIR "${CMAKE_SOURCE_DIR}/c_src")
pybind11_add_module(example "${CSRC_DIR}/example.cpp")
pybind11_add_module(oo_example "${CSRC_DIR}/oo_example.cpp")
pybind11_add_module(adv_fns "${CSRC_DIR}/advanced_functions.cpp")
pybind11_add_module(adv_cls "${CSRC_DIR}/advanced_classes.cpp")
add_executable(adv_embed "${CSRC_DIR}/advanced_embed.cpp")
target_link_libraries(adv_embed PRIVATE pybind11::embed)

set(CLIB_DIR "${CMAKE_SOURCE_DIR}/c_lib")
set(CBIN_DIR "${CMAKE_SOURCE_DIR}/c_bin")
set_target_properties(example PROPERTIES
	LIBRARY_OUTPUT_DIRECTORY ${CLIB_DIR})
set_target_properties(oo_example PROPERTIES
	LIBRARY_OUTPUT_DIRECTORY ${CLIB_DIR})
set_target_properties(adv_fns PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY ${CLIB_DIR})
set_target_properties(adv_cls PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY ${CLIB_DIR})
set_target_properties(adv_embed PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CBIN_DIR})
