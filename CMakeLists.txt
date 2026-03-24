# This basic file is used to compile the runtime for the Editor preview.
# It is also intended for you to customize it for your own target/project.

# Friendly name for this wrapper project (not the generated UI project name).
set(WRAPPER_PROJECT_NAME "navigation_ui_editor" CACHE STRING "CMake project name for this wrapper")

# Only set project if this is the top-level CMakeLists.txt (and not ESP-IDF)
if(NOT DEFINED IDF_PATH)
  if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    cmake_minimum_required(VERSION 3.10)
    project(${WRAPPER_PROJECT_NAME} C)
    set(IS_TOP_LEVEL TRUE)
  else()
    set(IS_TOP_LEVEL FALSE)
  endif()
endif()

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

# Required custom sources (not part of the generated list).
set(UI_REQUIRED_SOURCES
  # "${UI_DIR}/custom/ui_api.c"
)

# Optional extra sources you can extend without touching generated files.
set(UI_EXTRA_SOURCES
  "${UI_DIR}/custom/ui_simulator.c"
)

if(DEFINED IDF_PATH)
  # === ESP-IDF Support ===
  include(${UI_DIR}/file_list_gen.cmake)
  include(${UI_DIR}/component_lib_list_gen.cmake)

  set(UI_SOURCES ${LV_EDITOR_PROJECT_SOURCES} ${UI_REQUIRED_SOURCES} ${UI_EXTRA_SOURCES})

  idf_component_register(
      SRCS ${UI_SOURCES}
      INCLUDE_DIRS "${UI_DIR}"
      REQUIRES lvgl__lvgl
  )

  if(DEFINED LV_EDITOR_COMPONENT_LIB_LIST)
    target_link_libraries(${COMPONENT_LIB} PUBLIC ${LV_EDITOR_COMPONENT_LIB_LIST})
  endif()

  target_compile_options(${COMPONENT_LIB} PRIVATE -include ${UI_DIR}/custom/navigation_ui_lvgl_compat.h)

  if(UI_USE_LVGL_SIMPLE_INCLUDE)
    target_compile_definitions(${COMPONENT_LIB} PUBLIC LV_LVGL_H_INCLUDE_SIMPLE)
  endif()
  target_compile_definitions(${COMPONENT_LIB} PUBLIC LV_CONF_INCLUDE_SIMPLE)
else()
  # Bring in the generated UI project.
  add_subdirectory("${UI_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/${UI_PROJECT_NAME}")

  if(NOT TARGET ${UI_TARGET})
    message(FATAL_ERROR "UI target not found: ${UI_TARGET}")
  endif()

  target_sources(${UI_TARGET} PRIVATE ${UI_REQUIRED_SOURCES} ${UI_EXTRA_SOURCES})
  target_compile_options(${UI_TARGET} PRIVATE -include ${UI_DIR}/custom/navigation_ui_lvgl_compat.h)

  if(UI_USE_LVGL_SIMPLE_INCLUDE)
    target_compile_definitions(${UI_TARGET} PUBLIC LV_LVGL_H_INCLUDE_SIMPLE)
  endif()
endif()

# You may use this check to add configuration when compiling for the Editor preview,
# or for your target.
if (NOT (IDF_BUILD OR DEFINED ENV{IDF_PATH} OR DEFINED IDF_PATH))
  if (LV_EDITOR_PREVIEW)
      # things for the Preview
  else ()
      # things for your target

      # set your include directories here, don't forget LVGL!
  endif ()
endif ()

if (IS_TOP_LEVEL)
  # Do something when this is your top level cmakelists.txt
else()
  # Do something else if it's not your top level cmakelists.txt
endif()
