cmake_minimum_required(VERSION 3.10)

# Friendly name for this wrapper project (not the generated UI project name).
set(WRAPPER_PROJECT_NAME "navigation_ui_editor" CACHE STRING "CMake project name for this wrapper")
project(${WRAPPER_PROJECT_NAME} C)

# Generated UI project folder name (inside this repo).
set(UI_PROJECT_NAME "navigation_ui" CACHE STRING "Generated UI project folder name")

# Path to the generated LVGL UI project (exported by the Editor).
set(UI_DIR "${CMAKE_CURRENT_LIST_DIR}/${UI_PROJECT_NAME}" CACHE PATH "Path to generated LVGL UI project")
if(NOT EXISTS "${UI_DIR}/CMakeLists.txt")
  message(FATAL_ERROR "UI_DIR does not contain a CMakeLists.txt: ${UI_DIR}")
endif()

# Allow parent projects to override the UI library name.
set(UI_TARGET "lib-ui" CACHE STRING "UI library target name")
if(DEFINED LVGL_COMPONENT_LIB_NAME)
  set(UI_TARGET "${LVGL_COMPONENT_LIB_NAME}")
else()
  set(LVGL_COMPONENT_LIB_NAME "${UI_TARGET}")
endif()

# Prefer "lvgl.h" includes for generated UI headers.
option(UI_USE_LVGL_SIMPLE_INCLUDE "Use lvgl.h include style in UI sources" ON)

# Allow passing LVGL include dirs from the parent project (semicolon-separated).
set(UI_LVGL_INCLUDE_DIRS "" CACHE STRING "LVGL include dirs for UI (semicolon-separated)")
if(TARGET lvgl)
  get_target_property(_lvgl_includes lvgl INTERFACE_INCLUDE_DIRECTORIES)
  if(_lvgl_includes)
    list(APPEND UI_LVGL_INCLUDE_DIRS ${_lvgl_includes})
  endif()
endif()
if(NOT DEFINED COMMON_INCLUDE_DIRS AND UI_LVGL_INCLUDE_DIRS)
  set(COMMON_INCLUDE_DIRS ${UI_LVGL_INCLUDE_DIRS})
endif()

# Bring in the generated UI project.
add_subdirectory("${UI_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/${UI_PROJECT_NAME}")

if(NOT TARGET ${UI_TARGET})
  message(FATAL_ERROR "UI target not found: ${UI_TARGET}")
endif()

# Required custom sources (not part of the generated list).
set(UI_REQUIRED_SOURCES
  # "${UI_DIR}/custom/ui_api.c"
)

# Optional extra sources you can extend without touching generated files.
set(UI_EXTRA_SOURCES
  "${UI_DIR}/custom/ui_simulator.c"
)

target_sources(${UI_TARGET} PRIVATE ${UI_REQUIRED_SOURCES} ${UI_EXTRA_SOURCES})

if(UI_USE_LVGL_SIMPLE_INCLUDE)
  target_compile_definitions(${UI_TARGET} PUBLIC LV_LVGL_H_INCLUDE_SIMPLE)
endif()
