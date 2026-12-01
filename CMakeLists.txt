cmake_minimum_required(VERSION 3.24)
project(ECLiveStudio VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# La versión mínima se fija explícitamente para no generar binarios que
# requieran un macOS más nuevo que Monterey.
if(APPLE)
  set(CMAKE_OSX_DEPLOYMENT_TARGET "12.0" CACHE STRING "Minimum macOS version" FORCE)
endif()

# Pin framework discovery to the standalone Qt SDK, never OBS's bundled frameworks.
set(EC_QT_FRAMEWORK_DIR "" CACHE PATH "Directory containing the selected Qt frameworks")
if(APPLE AND EC_QT_FRAMEWORK_DIR)
  set(CMAKE_FRAMEWORK_PATH "${EC_QT_FRAMEWORK_DIR}")
endif()
find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(LIBOBS_ROOT "" CACHE PATH "Ruta a libobs.framework o al prefijo de libOBS")
set(SIMDE_INCLUDE_DIR "" CACHE PATH "Directorio include de SIMDe (contiene simde/x86/sse2.h)")
if(NOT SIMDE_INCLUDE_DIR OR NOT EXISTS "${SIMDE_INCLUDE_DIR}/simde/x86/sse2.h")
  message(FATAL_ERROR
    "No se encontró SIMDe. Instala SIMDe y define SIMDE_INCLUDE_DIR al directorio include que contiene simde/x86/sse2.h.")
endif()
find_path(LIBOBS_INCLUDE_DIR obs.h
  HINTS
    "${LIBOBS_ROOT}/include"
    "${LIBOBS_ROOT}/libobs.framework/Headers"
    "${LIBOBS_ROOT}/libobs.framework/Versions/Current/Headers"
    "${LIBOBS_ROOT}/libobs.framework/Versions/A/Headers"
    "${LIBOBS_ROOT}/Headers"
    "${LIBOBS_ROOT}/libobs"
    "${LIBOBS_ROOT}/Versions/Current/Headers"
    "${LIBOBS_ROOT}/Versions/A/Headers"
  NO_DEFAULT_PATH
)
find_library(LIBOBS_LIBRARY
  NAMES obs libobs
  HINTS
    "${LIBOBS_ROOT}"
    "${LIBOBS_ROOT}/libobs.framework"
    "${LIBOBS_ROOT}/libobs.framework/Versions/Current"
    "${LIBOBS_ROOT}/libobs.framework/Versions/A"
    "${LIBOBS_ROOT}/lib"
  NO_DEFAULT_PATH
)

if(NOT LIBOBS_INCLUDE_DIR OR NOT LIBOBS_LIBRARY)
  message(FATAL_ERROR
    "No se encontró libOBS. En LIBOBS_ROOT indica la ruta a libobs.framework "
    "o al prefijo de desarrollo que contenga obs.h y la biblioteca."
  )
endif()

# OBS 32.1.2 ships obs-config.h but not the generated obsconfig.h.
# Generate that companion header from the exact template in the matching source tag.
if(NOT EXISTS "${LIBOBS_INCLUDE_DIR}/obsconfig.h.in")
  message(FATAL_ERROR
    "Falta obsconfig.h.in en ${LIBOBS_INCLUDE_DIR}. Se necesitan los headers fuente de OBS 32.1.2.")
endif()
set(OBS_RELEASE_CANDIDATE 0)
set(OBS_BETA 0)
set(OBS_DATA_PATH "data")
set(OBS_PLUGIN_PATH "PlugIns")
set(OBS_PLUGIN_DESTINATION "PlugIns")
set(OBS_GENERATED_CONFIG_DIR "${CMAKE_CURRENT_BINARY_DIR}/obs-generated/config")
file(MAKE_DIRECTORY "${OBS_GENERATED_CONFIG_DIR}")
configure_file(
  "${LIBOBS_INCLUDE_DIR}/obsconfig.h.in"
  "${OBS_GENERATED_CONFIG_DIR}/obsconfig.h"
  @ONLY
)


qt_add_executable(ECLiveStudio MACOSX_BUNDLE
  src/main.cpp
  src/MainWindow.cpp src/MainWindow.h
  src/ObsEngine.cpp src/ObsEngine.h
)
target_include_directories(ECLiveStudio BEFORE PRIVATE
  "${SIMDE_INCLUDE_DIR}"
  "${OBS_GENERATED_CONFIG_DIR}"
  "${LIBOBS_INCLUDE_DIR}"
)
if(APPLE AND EC_QT_FRAMEWORK_DIR)
  # -F order matters: QtWidgets must resolve from the selected Qt SDK first.
  target_compile_options(ECLiveStudio PRIVATE "-F${EC_QT_FRAMEWORK_DIR}")
  target_link_options(ECLiveStudio PRIVATE "-F${EC_QT_FRAMEWORK_DIR}")
endif()
target_link_libraries(ECLiveStudio PRIVATE Qt6::Widgets "${LIBOBS_LIBRARY}")

set_target_properties(ECLiveStudio PROPERTIES
  MACOSX_BUNDLE_BUNDLE_NAME "EC Live Studio"
  MACOSX_BUNDLE_GUI_IDENTIFIER "com.locutorcm.eclivestudio"
  MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
  MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
  MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/macos/Info.plist.in"
  BUILD_RPATH "@executable_path/../Frameworks"
  INSTALL_RPATH "@executable_path/../Frameworks"
)
