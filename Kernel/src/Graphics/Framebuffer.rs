use crate::panic;

#[used]
#[unsafe(link_section = ".limine_requests")]
pub static FRAMBUFFER_REQUEST: limine::request::FramebufferRequest = limine::request::FramebufferRequest::new();

pub struct Framebuffer {
    m_Framebuffer: limine::framebuffer::Framebuffer
}

impl Framebuffer {
    pub fn Initialize() {
        if let Some(framebuffer_response) = FRAMBUFFER_REQUEST.response() {
            if let None = framebuffer_response.framebuffers().first() {
                panic!("No framebuffer found!");
            }
        } else {
            panic!("No framebuffer found!");
        }
    }

    pub fn GetWidth() -> u64 {
        FRAMBUFFER_REQUEST.response().unwrap().framebuffers().first().unwrap().width
    }
    pub fn GetHeight() -> u64 {
        FRAMBUFFER_REQUEST.response().unwrap().framebuffers().first().unwrap().width
    }

    pub fn GetPitch() -> u64 {
        FRAMBUFFER_REQUEST.response().unwrap().framebuffers().first().unwrap().width
    }

    pub fn Clear() {
        for y in 0..Framebuffer::GetHeight() {
            for x in 0..Framebuffer::GetWidth() {
                Self::SetPixel(x, y, 0);
            }
        }
    }
    pub fn Fill(color: u32) {
        for y in 0..Framebuffer::GetHeight() {
            for x in 0..Framebuffer::GetWidth() {
                Self::SetPixel(x, y, color);
            }
        }
    }
    pub fn ShiftUp(pixels: u64) {
        for y in pixels..Framebuffer::GetHeight() {
            for x in 0..Framebuffer::GetWidth() {
                Self::SetPixel(x, y - pixels, Self::GetPixel(x, y));
            }
        }
    }

    pub fn GetPixel(x: u64, y: u64) -> u32 {
        unsafe {
            FRAMBUFFER_REQUEST.response().unwrap().framebuffers().first().unwrap().address().cast::<u32>().add((y * Self::GetWidth() + x) as usize).read()
        }
    }
    pub fn SetPixel(x: u64, y: u64, color: u32) {
        unsafe {
            FRAMBUFFER_REQUEST.response().unwrap().framebuffers().first().unwrap().address().cast::<u32>().add((y * Self::GetPitch() + x) as usize).write(color);
        }
    }
    pub fn SetPixelRGB(x: u64, y: u64, red: u8, green: u8, blue: u8) {
        Self::SetPixel(x, y, ((red as u32) << 16) | ((green as u32) << 8) | (blue as u32));
    }
}
