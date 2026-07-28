# InfinityOS Project Report

## 1. Implemented Features

This project is a 32-bit x86 operating system kernel with the following features:

*   **Multiboot Compliant Bootloader**: The kernel is loaded by a multiboot compliant bootloader (like GRUB). The assembly code in `Platform/x86/boot.S` sets up a multiboot header, a stack, and transitions to the C++ kernel entry point.
*   **VGA Text Mode Terminal**: A C++ class `Terminal` is implemented to control the VGA text mode display.
    *   **Text and Color**: It supports printing characters with both foreground and background colors.
    *   **Cursor Control**: The cursor can be positioned, shown, or hidden. The shape of the cursor can also be modified (although not used in `main.cpp`).
    *   **Scrolling**: When the text reaches the end of the screen, the terminal can either scroll the content up (`NewLine` mode) or wrap around to the beginning (`Rollover` mode).
*   **I/O Port Communication**: The kernel can communicate with hardware through I/O ports using `inb` and `outb` instructions, which are wrapped in C++ functions in `Kernel/Assembly/IO.h`.

## 2. How Features Work

*   **Boot Process**:
    1.  A multiboot loader (like QEMU's built-in one) loads the kernel binary `InfinityOS.bin`.
    2.  The entry point is `_start` in `Platform/x86/boot.S`.
    3.  A 16KB stack is set up.
    4.  Interrupts are disabled (`cli`).
    5.  The C++ function `kernel_main` in `Kernel/Entrypoint/main.cpp` is called.
    6.  If `kernel_main` returns, the kernel enters an infinite loop.
*   **Linker Script**: The `Platform/x86/linker.ld` script places the kernel at the physical address `1M` and organizes the different sections (`.text`, `.rodata`, `.data`, `.bss`).
*   **Terminal**: The `Terminal` class in `Kernel/Terminal/` works by directly manipulating the VGA text mode buffer at memory address `0xb8000`.
    *   Each character on the screen is represented by two bytes: the character's ASCII value and its attribute byte (foreground and background color).
    *   The cursor is controlled by writing to the CRT Controller registers through I/O ports `0x3D4` and `0x3D5`.
*   **Build System**: `CMake` is used to build the project. `CMakeLists.txt` defines the build process:
    *   It compiles C, CXX, and ASM files.
    *   It links the object files into the final kernel binary `InfinityOS.bin` using the linker script.
    *   It provides a custom target `InfinityOS-Boot` to run the kernel in QEMU.

## 3. Bugs and Issues

Several bugs and areas for improvement have been identified:

*   **Hardcoded Colors in Terminal**: Several methods in `Terminal.cpp` use a hardcoded color attribute `0x07` (light gray on black) instead of the currently configured foreground and background colors.
    *   `Terminal::Clear()`
    *   `Terminal::Fill(Color color)`: The background is filled with the given color, but the foreground color is not preserved and is instead replaced by `m_ForegroundColor`
    *   `Terminal::AddLine()`
    *   `Terminal::ClearLine()`
    *   **Mitigation**: These functions should be modified to use the `m_ForegroundColor` and `m_BackgroundColor` members of the `Terminal` class to construct the attribute byte.
*   **Incorrect Launch Script Path**: The `Scripts/Launch-x86_64.sh` script has an incorrect path to the kernel binary (`cmake-build-debug/InfinityOS.bin`). The correct path, as configured in `CMakeLists.txt`, should be `cmake-build-debug-x86/InfinityOS.bin`.
    *   **Mitigation**: Correct the path in the launch script.
*   **No Interrupt Handling**: Interrupts are disabled at the beginning of the boot process and never re-enabled. This means the kernel cannot handle any hardware interrupts (e.g., from the keyboard or a timer).
    *   **Mitigation**: An Interrupt Descriptor Table (IDT) needs to be set up, and interrupt handlers need to be written.

## 4. Going Forward

This project has a good foundation, but there are several critical steps to take to make it a more functional operating system.

*   **Bug Fixes**: The first step should be to fix the bugs identified above.
*   **Hardware Abstraction**: The `Terminal` class is a good start, but it would be beneficial to create a more abstract interface for hardware devices. This will make it easier to add support for other devices in the future.
*   - **Memory Management**: Currently, there's no memory management. Implementing a memory manager (e.g., a page frame allocator and a heap) is crucial for a modern operating system.
*   **Interrupt Handling**: As mentioned, setting up an IDT and handling interrupts is essential for interacting with hardware and for multitasking.

## 5. Feature Roadmap

Here is a possible roadmap for future development:

*   **Short-Term (1-2 weeks)**:
    *   Fix the identified bugs.
    *   Implement basic keyboard input by handling keyboard interrupts.
    *   Create a simple shell to execute commands.
*   **Mid-Term (1-3 months)**:
    *   Implement a physical memory manager (page frame allocator).
    *   Implement a virtual memory manager (paging).
    *   Implement a heap for dynamic memory allocation (`kmalloc`).
    *   Implement pre-emptive multitasking and a scheduler.
*   **Long-Term (3+ months)**:
    *   Implement a simple filesystem (e.g., a ramdisk or an initrd).
    *   Implement a user/kernel space separation.
    *   Implement system calls.
    *   Add support for more hardware devices.
    *   Explore networking capabilities.

## 6. How I Can Help

As an AI assistant, I can be integrated into your workflow in several ways:

*   **Code Generation and Refactoring**: I can help you write new code, refactor existing code to improve its structure, and implement new features. For example, you can ask me to "implement a page frame allocator".
*   **Bug Detection and Fixing**: I can analyze your code to find potential bugs and suggest fixes, as I have done in this report.
*   **Documentation**: I can help you write and maintain documentation for your project.
*   **Research and Suggestions**: I can provide information on operating system development concepts, suggest libraries or algorithms, and help you make design decisions.

To include me in your workflow, you can simply ask me to perform these tasks in plain English. The more specific you are, the better I can assist you.
