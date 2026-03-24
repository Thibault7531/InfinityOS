cmake_minimum_required(VERSION 4.0)
project(InfinityOS LANGUAGES C CXX ASM)

set(CMAKE_ASM_FLAGS "-m32")

add_compile_options(
        -ffreestanding
        -fno-builtin
        -nostdlib
        -Wall
        -Wextra
        -g
        -m32
)

add_executable(InfinityOS.bin
               Platform/x86_64/boot.S
               Kernel/main.cpp
)

target_link_options(InfinityOS.bin PRIVATE
                    -T ${CMAKE_SOURCE_DIR}/Platform/x86_64/linker.ld
                    -fuse-ld=lld
                    -nostdlib
                    -static
                    -m32
                    -Wl,-m,elf_i386
                    -Wl,--build-id=none
)