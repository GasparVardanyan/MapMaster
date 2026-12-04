cmake_minimum_required (VERSION 4.4.2)

set (VERSION "0.0.1")
set (PROJECT_NAME "MapMasterGUI")

set (CMAKE_EXPORT_COMPILE_COMMANDS ON)

project (${PROJECT_NAME} VERSION ${VERSION} LANGUAGES C CXX)

# TODO: define macros for C++ and use them to conditionally include the backend headers in Utils module
set (MAPMASTER_3D_BACKEND_RAYLIB ON)
set (MAPMASTER_3D_BACKEND_R3D ON)

add_subdirectory (${CMAKE_SOURCE_DIR}/modules/MapMaster)

add_executable (${PROJECT_NAME} src/main.cpp)
MapMaster_Build_ModuleConfig (${PROJECT_NAME})
target_link_libraries (${PROJECT_NAME} PRIVATE MapMaster)
