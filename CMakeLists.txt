cmake_minimum_required(VERSION 4.0)
project(InfinityOS LANGUAGES C CXX ASM)

add_subdirectory(Vendor)

if (${CMAKE_SYSTEM_PROCESSOR} STREQUAL x86_64)
    add_compile_options(
            -ffreestanding
            -fno-builtin
            -nostdlib
            -Wall
            -Wextra
            -g
            -mcmodel=kernel
    )
elseif (${CMAKE_SYSTEM_PROCESSOR} STREQUAL aarch64)
    add_compile_options(
            -ffreestanding
            -fno-builtin
            -nostdlib
            -Wall
            -Wextra
            -g
            -mcmodel=large
    )
endif ()

file(GLOB_RECURSE SourceFiles
     "Kernel/*.h"
     "Kernel/*.cpp"
)

if (${CMAKE_SYSTEM_PROCESSOR} STREQUAL x86_64)
    file(GLOB_RECURSE x86_64AssemblyImplementations
         "Platform/x86_64/Assembly/*.cpp"
    )
    add_executable(InfinityOS.elf
                   Platform/x86_64/boot.S
                   ${SourceFiles}
                   ${x86_64AssemblyImplementations}
    )
    target_link_options(InfinityOS.elf PRIVATE
                        -T ${CMAKE_SOURCE_DIR}/Platform/x86_64/linker.ld
                        -fuse-ld=lld
                        -nostdlib
                        -static
                        -Wl,-m,elf_x86_64
                        -Wl,--build-id=none
    )
elseif (${CMAKE_SYSTEM_PROCESSOR} STREQUAL aarch64)
    file(GLOB_RECURSE AArch64AssemblyImplementations
         "Platform/AArch64/Assembly/*.cpp"
    )
    add_executable(InfinityOS.elf
                   Platform/AArch64/boot.S
                   ${SourceFiles}
                   ${AArch64AssemblyImplementations}
    )
    target_link_options(InfinityOS.elf PRIVATE
                        -T ${CMAKE_SOURCE_DIR}/Platform/AArch64/linker.ld
                        -fuse-ld=lld
                        -nostdlib
                        -static
                        -Wl,-m,aarch64elf
                        -Wl,--build-id=none
    )
endif ()

target_include_directories(InfinityOS.elf PUBLIC
                           Kernel
                           Vendor/font8x16
)

set(ISO_DIR "${CMAKE_BINARY_DIR}/iso_root")
set(ISO_IMAGE "${CMAKE_BINARY_DIR}/InfinityOS.iso")

add_custom_target(InfinityOS-ISO ALL
        DEPENDS InfinityOS.elf

        COMMAND ${CMAKE_COMMAND} -E make_directory ${ISO_DIR}

        COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:InfinityOS.elf> ${ISO_DIR}/InfinityOS.elf
        COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_SOURCE_DIR}/limine.conf ${ISO_DIR}/limine.conf
        COMMAND ${CMAKE_COMMAND} -E copy $ENV{LIMINE_DIR}/limine-uefi-cd.bin ${ISO_DIR}/limine-uefi-cd.bin

        COMMAND xorriso -as mkisofs
            -e limine-uefi-cd.bin
            -no-emul-boot
            -efi-boot-part
            --efi-boot-image
            --protective-msdos-label
            ${ISO_DIR} -o ${ISO_IMAGE}

        COMMENT "Building bootable ISO"
        VERBATIM
)

if (${CMAKE_SYSTEM_PROCESSOR} STREQUAL x86_64)
    add_custom_target(InfinityOS-Boot
                      DEPENDS InfinityOS-ISO
                      COMMAND qemu-system-x86_64 -bios /usr/share/ovmf/x64/OVMF.4m.fd -cdrom ${ISO_IMAGE} -serial stdio
                      USES_TERMINAL
    )
elseif (${CMAKE_SYSTEM_PROCESSOR} STREQUAL aarch64)
    add_custom_target(InfinityOS-Boot
                      DEPENDS InfinityOS-ISO
                      COMMAND qemu-system-aarch64 -bios /usr/share/ovmf/aarch64/QEMU_EFI.fd -cdrom ${ISO_IMAGE} -serial stdio -M virt -cpu cortex-a72 -m 1G -device ramfb -device qemu-xhci -device usb-kbd
                      COMMENT Booting InfinityOS
    )
endif ()