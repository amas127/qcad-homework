# Automatically collect all .qrc resource files from icons directory
file(GLOB QRC_FILES
    ${CMAKE_SOURCE_DIR}/resources/icons/*.qrc
)

# Add all resource files to the project
qt_add_resources(QT_RESOURCES ${QRC_FILES})

# Collect only mainWindow source files
file(GLOB CPP_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/qcad/mainWindow.cpp
)

# Collect mainWindow subdirectory files
file(GLOB MAINWINDOW_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/qcad/mainWindow/*.cpp
)

# Combine all sources
list(APPEND CPP_SOURCES ${MAINWINDOW_SOURCES})

# Only include mainWindow.h (exclude deprecated diagram and command headers)
set(HEADERS
    ${CMAKE_SOURCE_DIR}/include/mainWindow.h
)

set(EXECUTABLE_NAME qcad)

# Create executable with collected sources
add_executable(${EXECUTABLE_NAME}
    ${CPP_SOURCES}
    ${HEADERS}
    ${QT_RESOURCES}
)

# Optional: USE_QPAINTER definition
if (USE_QPAINTER)
    target_compile_definitions(${EXECUTABLE_NAME} PRIVATE
        USE_QPAINTER
    )
endif()

# Include directories
target_include_directories(${EXECUTABLE_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

# Link Qt libraries
target_link_libraries(${EXECUTABLE_NAME} PRIVATE
    Qt::Core
    Qt::Widgets
)

# Enable Qt MOC (Meta-Object Compiler)
set_target_properties(${EXECUTABLE_NAME}
    PROPERTIES AUTOMOC ON
)

# Add translations
qt_add_translations(${EXECUTABLE_NAME}
    TS_FILES
        ${CMAKE_SOURCE_DIR}/translations/qcad_zh_CN.ts
        ${CMAKE_SOURCE_DIR}/translations/qcad_zh_TW.ts
    RESOURCE_PREFIX "/translations"
)

# Note: GLOB patterns are used for convenience. If you add or remove files
# in qcad/mainWindow/, you may need to re-run CMake manually.
# The deprecated diagram/ and command/ directories are intentionally excluded.
