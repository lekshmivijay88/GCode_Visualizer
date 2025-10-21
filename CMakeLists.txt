cmake_minimum_required(VERSION 3.15)

# set( CMAKE_CXX_COMPILER "C:/msys64/ucrt64/bin/gcc.exe" )
# set( CMAKE_C_COMPILER "C:/msys64/ucrt64/bin/gcc.exe" )

project(GCodeVisualizer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
set(glfw3_DIR "C:/GLFW/lib/cmake/glfw3")
set(glm_DIR "C:/glm/share/glm")
# set(imgui_DIR "C:/imgui")
find_package(glfw3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
# find_package(imgui CONFIG REQUIRED)

include_directories(include)

add_executable(GCodeVisualizer
    src/main.cpp
    src/GCodeParser.cpp
    src/ToolpathVisualizer.cpp
)

target_link_libraries(GCodeVisualizer
    OpenGL::GL
    glfw
    glm::glm
    #imgui::imgui
)
