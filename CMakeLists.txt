
cmake_minimum_required(VERSION 3.20)

project(VulkanProject LANGUAGES CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Vulkan REQUIRED)
find_package(glfw3 REQUIRED)

add_executable(app
    src/main.cpp
)

target_link_libraries(app PRIVATE
    Vulkan::Vulkan
    glfw
)
get_target_property(APP_INCLUDES app INCLUDE_DIRECTORIES)
get_target_property(APP_LINK_LIBRARIES app LINK_LIBRARIES)

message(STATUS "App includes: ${APP_INCLUDES}")
message(STATUS "App link libraries: ${APP_LINK_LIBRARIES}")
