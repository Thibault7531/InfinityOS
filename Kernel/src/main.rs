#![no_std]
#![no_main]

use core::panic::PanicInfo;
use Assembly::CPU::CPUAssemblyTrait;

mod Assembly;
mod Graphics;
mod Terminal;

#[used]
#[unsafe(link_section = ".limine_requests_start")]
pub static _START_MARKER: limine::RequestsStartMarker = limine::RequestsStartMarker::new();

#[used]
#[unsafe(link_section = ".limine_requests")]
pub static BASE_REVISION: limine::BaseRevision = limine::BaseRevision::with_revision(6);

#[used]
#[unsafe(link_section = ".limine_requests_end")]
pub static _END_MARKER: limine::RequestsEndMarker = limine::RequestsEndMarker::new();

#[panic_handler]
fn panic(_info: &PanicInfo) -> ! {
    loop {}
}

#[unsafe(no_mangle)]
pub extern "C" fn _start() -> ! {
    assert!(BASE_REVISION.is_supported());

    let framebufferOptn = Graphics::Framebuffer::Framebuffer::initialize();
    if let None = framebufferOptn {
        panic!("Failed to initialize framebuffer");
    }

    let framebuffer = framebufferOptn.unwrap();
    /*
    framebuffer.Clear();
    for y in 0..framebuffer.GetHeight() {
        for x in 0..framebuffer.GetWidth() {
            let nx = (x * 255 / framebuffer.GetWidth()) as u32;
            let ny = (y * 255 / framebuffer.GetHeight()) as u32;
            let color = (ny << 8) | nx;
            framebuffer.SetPixel(x, y, color);
        }
    }
    */
    let mut terminal = Terminal::Terminal::Create(framebuffer);
    terminal.SetMode(Terminal::Mode::Newline);
    terminal.SetColor(80, 80, 80, 255, 255, 255);
    terminal.PrintLn("InfinityOS Rusty Edition - Experimental cross-platform rust kernel");
    terminal.SetColor(0, 0, 0, 255, 255, 255);
    terminal.PrintLn("Kernel initialized");

    loop {}
}
