cmake_minimum_required(VERSION 3.24)
project(ECLiveStudio VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(LIBOBS_ROOT "" CACHE PATH "Prefix containing libobs headers and library")
find_path(LIBOBS_INCLUDE_DIR obs.h HINTS "${LIBOBS_ROOT}/include" "${LIBOBS_ROOT}/libobs" PATH_SUFFIXES libobs)
find_library(LIBOBS_LIBRARY NAMES obs libobs HINTS "${LIBOBS_ROOT}/lib" "${LIBOBS_ROOT}/bin")

if(NOT LIBOBS_INCLUDE_DIR OR NOT LIBOBS_LIBRARY)
  message(FATAL_ERROR "libOBS no encontrado. Configura -DLIBOBS_ROOT=/ruta/a/libobs compatible con macOS 12.")
endif()

qt_add_executable(ECLiveStudio MACOSX_BUNDLE
  src/main.cpp src/MainWindow.cpp src/MainWindow.h src/ObsEngine.cpp src/ObsEngine.h
)
target_include_directories(ECLiveStudio PRIVATE "${LIBOBS_INCLUDE_DIR}")
target_link_libraries(ECLiveStudio PRIVATE Qt6::Widgets "${LIBOBS_LIBRARY}")

set_target_properties(ECLiveStudio PROPERTIES
  MACOSX_BUNDLE_BUNDLE_NAME "EC Live Studio"
  MACOSX_BUNDLE_GUI_IDENTIFIER "com.locutorcm.eclivestudio"
  MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
  MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
)
