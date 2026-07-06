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

file(GLOB_RECURSE SourceFiles
     "Kernel/*.h"
     "Kernel/*.cpp"
)

add_executable(InfinityOS.bin
               Platform/x86_64/boot.S
               ${SourceFiles}
)

target_include_directories(InfinityOS.bin PUBLIC Kernel)

target_link_options(InfinityOS.bin PRIVATE
                    -T ${CMAKE_SOURCE_DIR}/Platform/x86_64/linker.ld
                    -fuse-ld=lld
                    -nostdlib
                    -static
                    -m32
                    -Wl,-m,elf_i386
                    -Wl,--build-id=none
)

add_custom_target(InfinityOS-Boot
        COMMAND qemu-system-i386 -kernel ${CMAKE_SOURCE_DIR}/cmake-build-debug-x86_64/InfinityOS.bin
        COMMENT Booting InfinityOS
)
add_dependencies(InfinityOS-Boot InfinityOS.bin)