#[used]
#[unsafe(link_section = ".limine_requests")]
pub static FRAMBUFFER_REQUEST: limine::request::FramebufferRequest = limine::request::FramebufferRequest::new();

pub struct Framebuffer {
    m_Framebuffer: &'static limine::framebuffer::Framebuffer
}

impl Framebuffer {
    pub fn initialize() -> Option<Self> {
        if let Some(framebuffer_response) = FRAMBUFFER_REQUEST.response() {
            if let None = framebuffer_response.framebuffers().first() {
                panic!("No framebuffer found!");
                return None
            } else {
                Some(Self {
                    m_Framebuffer: FRAMBUFFER_REQUEST.response().unwrap().framebuffers().first().unwrap()
                })
            }
        } else {
            panic!("No framebuffer found!");
            return None
        }
    }

    pub fn GetWidth(&self) -> u64 {
        self.m_Framebuffer.width
    }
    pub fn GetHeight(&self) -> u64 {
        self.m_Framebuffer.height
    }

    pub fn GetPitch(&self) -> u64 {
        self.m_Framebuffer.pitch
    }

    pub fn Clear(&self) {
        self.Fill(0);
    }
    pub fn Fill(&self, color: u32) {
        for y in 0..self.GetHeight() {
            for x in 0..self.GetWidth() {
                self.SetPixel(x, y, color);
            }
        }
    }
    pub fn ShiftUp(&self, pixels: u64) {
        for y in pixels..self.GetHeight() {
            for x in 0..self.GetWidth() {
                self.SetPixel(x, y - pixels, self.GetPixel(x, y));
            }
        }
    }

    pub fn GetPixel(&self, x: u64, y: u64) -> u32 {
        if x >= self.GetWidth() || y >= self.GetHeight() {
            return 0;
        }
        let stride = (self.GetPitch() / 4) as u64;
        unsafe {
            self.m_Framebuffer.address().cast::<u32>().add((y * stride + x) as usize).read()
        }
    }
    pub fn SetPixel(&self, x: u64, y: u64, color: u32) {
        if x >= self.GetWidth() || y >= self.GetHeight() {
            return;
        }
        let stride = (self.GetPitch() / 4) as u64;
        unsafe {
            self.m_Framebuffer.address().cast::<u32>().add((y * stride + x) as usize).write(color);
        }
    }
    pub fn SetPixelRGB(&self, x: u64, y: u64, red: u8, green: u8, blue: u8) {
        self.SetPixel(x, y, ((red as u32) << 16) | ((green as u32) << 8) | (blue as u32));
    }
}
