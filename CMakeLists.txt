cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()

set(PICO_BOARD pico_w CACHE STRING "Board type")
set(PICO_SDK_PATH "C:/0_pico/pico-sdk")

include(pico_sdk_import.cmake)

project(project0 C CXX ASM)

pico_sdk_init()

file(GLOB SRC_FILES
    "src/*.c"
    "drivers/*.c"
)

add_executable(project0 ${SRC_FILES})

pico_set_program_name(project0 "project0")
pico_set_program_version(project0 "0.1")

pico_enable_stdio_uart(project0 0)
pico_enable_stdio_usb(project0 0)

target_include_directories(project0 PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/include
    ${CMAKE_CURRENT_LIST_DIR}/drivers
)

target_link_libraries(project0
    pico_stdlib
    hardware_spi
    hardware_gpio
)

pico_add_extra_outputs(project0)
