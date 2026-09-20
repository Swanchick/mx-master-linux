cmake_minimum_required(VERSION 3.10)

project(logi_mouse_support LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(X11 REQUIRED)

add_executable(${PROJECT_NAME}
  src/main.c
  src/mouse.c
  src/controller.c
  src/virtual_device.c
  src/button_pad.c
  src/button_front.c
)

target_include_directories(logi_mouse_support PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)
