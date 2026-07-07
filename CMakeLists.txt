cmake_minimum_required(VERSION 3.20)
project(SMS)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(RAYLIB_ROOT "C:/raylib")
set(IMGUI_DIR   "${RAYLIB_ROOT}/imgui-1.92.8")
set(RLIMGUI_DIR "${RAYLIB_ROOT}/rlImGui-Raylib_6_0")

add_library(raylib STATIC IMPORTED)
set_target_properties(raylib PROPERTIES
        IMPORTED_LOCATION "${RAYLIB_ROOT}/lib/libraylib.a"
        INTERFACE_INCLUDE_DIRECTORIES "${RAYLIB_ROOT}/include"
)
target_link_libraries(raylib INTERFACE winmm gdi32 opengl32)

set(IMGUI_SOURCES
        ${IMGUI_DIR}/imgui.cpp
        ${IMGUI_DIR}/imgui_draw.cpp
        ${IMGUI_DIR}/imgui_tables.cpp
        ${IMGUI_DIR}/imgui_widgets.cpp
        ${RLIMGUI_DIR}/rlImGui.cpp
)

set(SMS_SOURCES
        src/main.cpp
        src/app/Application.cpp
        src/camera/CameraController.cpp
        src/display/SmsDisplayModel.cpp
        src/predict/WordPredictor.cpp
        src/predict/PredictionService.cpp
        src/render/DisplayRenderer.cpp
        src/text/DroneFont.cpp
        src/ui/DebugUI.cpp
)

add_executable(SMS ${SMS_SOURCES} ${IMGUI_SOURCES})

target_include_directories(SMS PRIVATE
        ${CMAKE_SOURCE_DIR}/include
        ${IMGUI_DIR}
        ${RLIMGUI_DIR}
)

target_link_libraries(SMS PRIVATE raylib)

add_custom_command(TARGET SMS POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:SMS>/assets
)