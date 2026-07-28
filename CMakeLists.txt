cmake_minimum_required(VERSION 3.10)

set(CMAKE_TOOLCHAIN_FILE ${CMAKE_SOURCE_DIR}/cmake/cross_compile.cmake)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(SCRIPT_DIR ${CMAKE_SOURCE_DIR}/scripts)

project(HobbyOS LANGUAGES CXX ASM)

set(CMAKE_CXX_STANDARD 20)

add_link_options(-nostdlib -ffreestanding -pie)

add_executable(kernel.elf init/main.cpp init/start.S runtime/sbi_binding.cpp init/fdt/iterator.cpp init/fdt/parser.cpp)
target_include_directories(kernel.elf PRIVATE ${CMAKE_SOURCE_DIR})

target_compile_options(kernel.elf PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:-ffreestanding;-fno-exceptions;-fno-rtti;-fno-stack-protector;-pie;-O3>
    $<$<COMPILE_LANGUAGE:ASM>:>
)

target_link_options(kernel.elf PRIVATE -T ${CMAKE_SOURCE_DIR}/meta/linkage.ld)

add_custom_command(TARGET kernel.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary kernel.elf kernel.bin
)

add_custom_command(TARGET kernel.elf POST_BUILD
    COMMAND mkimage -A riscv -O linux -T kernel -C none -a 0x81000000 -e 0x81000000 -n "HobbyOS" -d kernel.bin uImage)

add_custom_command(TARGET kernel.elf POST_BUILD
    COMMAND ${SCRIPT_DIR}/mkrootfs.sh)