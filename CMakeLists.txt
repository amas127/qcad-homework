cmake_minimum_required(VERSION 3.19)
project(qcad VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.7
    REQUIRED
    COMPONENTS Core Widgets LinguistTools
)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_SOURCE_DIR}/bin/debug)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_SOURCE_DIR}/bin/release)

qt_standard_project_setup(
    I18N_SOURCE_LANGUAGE "en"
    I18N_TRANSLATED_LANGUAGES "zh-CN" "zh-TW"
)

add_subdirectory(include)
add_subdirectory(src)
