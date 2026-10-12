#![no_std]
#![no_main]
#![allow(non_snake_case)]
#![allow(dead_code)]
#![allow(unreachable_code)]
#![allow(unsafe_op_in_unsafe_fn)]
#![cfg_attr(target_arch = "aarch64", feature(stdarch_aarch64_rand))]

use core::panic::PanicInfo;

mod Assembly;
mod Graphics;
mod Terminal;
mod x86_64;

#[used]
#[unsafe(link_section = ".limine_requests_start")]
pub static _START_MARKER: limine::RequestsStartMarker = limine::RequestsStartMarker::new();

#[used]
#[unsafe(link_section = ".limine_requests")]
pub static BASE_REVISION: limine::BaseRevision = limine::BaseRevision::with_revision(6);

#[used]
#[unsafe(link_section = ".limine_requests")]
pub static MEMORY_MAP_RESPONSE: limine::request::MemmapRequest = limine::request::MemmapRequest::new();

#[used]
#[unsafe(link_section = ".limine_requests_end")]
pub static _END_MARKER: limine::RequestsEndMarker = limine::RequestsEndMarker::new();

#[unsafe(no_mangle)]
pub static mut __stack_chk_guard: usize = 0x595a_5a59_5a5a_595a;

#[unsafe(no_mangle)]
pub extern "C" fn __stack_chk_fail() -> ! {
    panic!("Stack smashing detected!");
}

pub unsafe fn getRandomU64() -> Option<u64> {
    #[cfg(target_arch = "x86_64")]
    {
        let mut val = 0u64;
        if core::arch::x86_64::_rdrand64_step(&mut val) == 1 {
            return Some(val);
        }
    }

    #[cfg(target_arch = "aarch64")]
    {
        let isar0: u64;

        core::arch::asm!(
            "mrs {}, id_aa64isar0_el1",
            out(reg) isar0,
            options(nomem, nostack)
        );
        if ((isar0 >> 60) & 0xF) >= 1 {
            let mut val = 0u64;
            if core::arch::aarch64::__rndr(&mut val) == 0 {
                return Some(val);
            }
        }

        let timer_val: u64;
        core::arch::asm!(
            "mrs {}, cntvct_el0",
            out(reg) timer_val,
            options(nomem, nostack)
        );
        return Some(timer_val ^ 0x595a_5a59_5a5a_595a);
    }

    None
}

#[inline(always)]
pub unsafe fn initStackCanary() {
    if let Some(rand_val) = getRandomU64() {
        __stack_chk_guard = (rand_val as usize) & !0xFF;
    }
}

#[panic_handler]
fn panic(_info: &PanicInfo) -> ! {
    loop {}
}

#[unsafe(no_mangle)]
pub extern "C" fn _start() -> ! {
    assert!(BASE_REVISION.is_supported());
    unsafe {
        initStackCanary();
        x86_64::init_gdt();
    }

    let framebufferOptn = Graphics::Framebuffer::Framebuffer::initialize();
    if let None = framebufferOptn {
        panic!("Failed to initialize framebuffer");
    }

    let framebuffer = framebufferOptn.unwrap();
    let mut terminal = Terminal::Terminal::Create(framebuffer);
    terminal.SetMode(Terminal::Mode::Newline);
    terminal.SetColor(80, 80, 80, 255, 255, 255);
    terminal.PrintLn("InfinityOS Rusty Edition - Experimental cross-platform rust kernel");
    terminal.SetColor(0, 0, 0, 255, 255, 255);
    unsafe {
        if __stack_chk_guard != 0x595a_5a59_5a5a_595a {
            terminal.PrintLn("Stack canary randomized successfully")
        }
    }
    terminal.PrintLn("Kernel initialized");

    terminal.PrintLn("Detecting memory map");
    if let None = MEMORY_MAP_RESPONSE.response()
    {
        panic!("Failed to detect memory map");
    }
    let memoryMap = MEMORY_MAP_RESPONSE.response().unwrap();
    let mut freeMemory = 0u64;
    let mut allMemory = 0u64;
    for entry in memoryMap.entries().iter() {
        if entry.type_ == limine::memmap::MEMMAP_USABLE
        {
            freeMemory += entry.length;
            allMemory += entry.length;
        }
        if entry.type_ == limine::memmap::MEMMAP_BOOTLOADER_RECLAIMABLE
        {
            allMemory += entry.length;
        }
        if entry.type_ == limine::memmap::MEMMAP_ACPI_RECLAIMABLE
        {
            allMemory += entry.length;
        }
    }
    terminal.Print("Memory installed: ");
    terminal.PrintInt((allMemory/1024/1024) as i64, 10);
    terminal.PrintLn(" Mio");
    terminal.Print("Usable memory: ");
    terminal.PrintInt((freeMemory/1024/1024) as i64, 10);
    terminal.PrintLn(" Mio");

    Assembly::CPU::halt();

    terminal.PrintLn("Kernel resumed");

    loop {}
}
