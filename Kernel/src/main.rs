#![no_std]
#![no_main]

use core::panic::PanicInfo;
use Assembly::CPU::CPUAssemblyTrait;

mod Assembly;
mod Graphics;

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

    /**
    if let Some(framebuffer_response) = FRAMBUFFER_REQUEST.response() {
        if let Some(framebuffer) = framebuffer_response.framebuffers().first() {
            let stride = (framebuffer.pitch / 4) as usize;

            for y in 0..framebuffer.height as usize {
                for x in 0..framebuffer.width as usize {
                    let nx = (x * 255 / framebuffer.width as usize) as u32;
                    let ny = (y * 255 / framebuffer.height as usize) as u32;
                    let color = (ny << 8) | nx;
                    unsafe  {
                        framebuffer.address().cast::<u32>().add(y * stride + x).write(color);
                    }
                }
            }
        }
    }
    */
    Graphics::Framebuffer::Framebuffer::Initialize();
    Graphics::Framebuffer::Framebuffer::Fill(0b00000000111111111111111111111111);

    loop {}
}
