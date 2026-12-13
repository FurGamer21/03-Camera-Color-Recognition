cmake_minimum_required(VERSION 3.22)
# Eigene Komponenten und ihre Unity-Tests fuer die separate Test-App entdecken.
set(EXTRA_COMPONENT_DIRS "../components")
set(TEST_COMPONENTS "all" CACHE STRING "Components under test")
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(camera_color_recognition_tests)