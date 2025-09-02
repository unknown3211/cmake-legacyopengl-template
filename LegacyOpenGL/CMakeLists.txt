cmake_minimum_required(VERSION 3.30)

if(MSVC)
  set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>$<$<CONFIG:Release>:Release>")
endif()

project(LegacyOpenGL)

file(GLOB_RECURSE MY_HEADERS "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h")
file(GLOB_RECURSE MY_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_executable(${CMAKE_PROJECT_NAME} ${MY_SOURCES} ${MY_HEADERS})

target_include_directories(${CMAKE_PROJECT_NAME} PUBLIC
  "${CMAKE_CURRENT_SOURCE_DIR}/include/"
  "${CMAKE_CURRENT_SOURCE_DIR}/libs/freeglut/include/"
)

target_compile_definitions(${CMAKE_PROJECT_NAME} PUBLIC RESOURCES_PATH="${CMAKE_CURRENT_SOURCE_DIR}/resources/")

if(UNIX AND NOT APPLE)
  target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE m pthread dl rt X11)
endif()

set(FREEGLUT_BUILD_SHARED_LIBS OFF CACHE BOOL "Build shared libs")
set(CMAKE_DEBUG_POSTFIX d CACHE STRING "Use 'd' postfix for debug builds")

add_subdirectory(libs/freeglut)
add_subdirectory(libs/glm)
add_subdirectory(libs/stb_image)
add_subdirectory(libs/stb_truetype)

if(FREEGLUT_BUILD_SHARED_LIBS)
  target_link_libraries(${PROJECT_NAME} PRIVATE freeglut opengl32 glm stb_image stb_truetype)
else()
  target_link_libraries(${PROJECT_NAME} PRIVATE freeglut_static opengl32 glm stb_image stb_truetype)
endif()