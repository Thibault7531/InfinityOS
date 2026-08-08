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

if (${CMAKE_SYSTEM_PROCESSOR} STREQUAL "i386")
    file(GLOB_RECURSE x86AssemblyImplementations
         "Platform/x86/Assembly/*.cpp"
    )
    add_executable(InfinityOS.bin
                   Platform/x86/boot.S
                   ${SourceFiles}
                   ${x86AssemblyImplementations}
    )
    target_link_options(InfinityOS.bin PRIVATE
                        -T ${CMAKE_SOURCE_DIR}/Platform/x86/linker.ld
                        -fuse-ld=lld
                        -nostdlib
                        -static
                        -m32
                        -Wl,-m,elf_i386
                        -Wl,--build-id=none
    )
elseif (${CMAKE_SYSTEM_PROCESSOR} STREQUAL arm)
    file(GLOB_RECURSE Arm32AssemblyImplementations
         "Platform/Arm32/Assembly/*.cpp"
    )
    add_executable(InfinityOS.bin
                   Platform/Arm32/boot.S
                   ${SourceFiles}
                   ${Arm32AssemblyImplementations}
    )
    target_link_options(InfinityOS.bin PRIVATE
                        -T ${CMAKE_SOURCE_DIR}/Platform/Arm32/linker.ld
                        -fuse-ld=lld
                        -nostdlib
                        -static
                        -m32
                        -Wl,-m,armelf
                        -Wl,--build-id=none
    )
endif ()

target_include_directories(InfinityOS.bin PUBLIC Kernel)

if (${CMAKE_SYSTEM_PROCESSOR} STREQUAL i386)
    add_custom_target(InfinityOS-Boot
            COMMAND qemu-system-i386 -kernel ${CMAKE_SOURCE_DIR}/cmake-build-debug-x86/InfinityOS.bin
            COMMENT Booting InfinityOS
    )
elseif (${CMAKE_SYSTEM_PROCESSOR} STREQUAL arm)
    add_custom_target(InfinityOS-Boot
                      COMMAND qemu-system-arm -kernel ${CMAKE_SOURCE_DIR}/cmake-build-debug-arm32/InfinityOS.bin -machine virt-9.2
                      COMMENT Booting InfinityOS
    )
endif ()

add_dependencies(InfinityOS-Boot InfinityOS.bin)