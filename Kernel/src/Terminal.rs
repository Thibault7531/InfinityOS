use crate::Graphics::Framebuffer::Framebuffer;

#[derive(PartialEq)]
pub enum Mode {
    Rollover,
    Newline
}

pub struct Terminal {
    m_SizeX: u32,
    m_SizeY: u32,

    m_CursorX: u32,
    m_CursorY: u32,

    m_BackgroundColor: u32,
    m_ForegroundColor: u32,

    m_Mode: Mode,
    m_Framebuffer: Framebuffer
}

impl Terminal {
    pub fn Create(framebuffer: Framebuffer) -> Self {
        let terminal = Terminal {
            m_SizeX: (framebuffer.GetWidth()/8) as u32,
            m_SizeY: (framebuffer.GetHeight()/16) as u32,
            m_CursorX: 0,
            m_CursorY: 0,
            m_BackgroundColor: 0,
            m_ForegroundColor: 0xFFFFFFFF,
            m_Mode: Mode::Rollover,
            m_Framebuffer: framebuffer
        };
        terminal.Clear();
        terminal
    }

    pub fn Clear(&self) {
        self.m_Framebuffer.Clear();
    }

    pub fn Fill(&self, red: u8, green: u8, blue: u8) {
        self.m_Framebuffer.Fill(((red as u32) << 16) | ((green as u32) << 8) | (blue as u32));
    }

    pub fn FillU32(&self, color: u32) {
        self.m_Framebuffer.Fill(color);
    }

    pub fn Print(&mut self, text: &str) {
        for c in text.chars() {
            if c == '\n' {
                if !self.SetCursor(0, self.m_CursorY + 1) {
                    if self.m_Mode == Mode::Rollover {
                        self.SetCursor(0, 0);
                    } else {
                        self.AddLine();
                        self.SetCursor(0, self.m_SizeY - 1);
                    }
                }
                self.ClearLine();
            } else {
                self.PrintCharAt(c, self.m_CursorX, self.m_CursorY);

                if !self.SetCursor(self.m_CursorX + 1, self.m_CursorY) {
                    if !self.SetCursor(0, self.m_CursorY + 1) {
                        if self.m_Mode == Mode::Rollover {
                            self.SetCursor(0, 0);
                        } else {
                            self.AddLine();
                            self.SetCursor(0, self.m_SizeY - 1);
                        }
                    }
                    self.ClearLine();
                }
            }
        }
    }

    pub fn PrintLn(&mut self, text: &str) {
        self.Print(text);
        self.Print("\n")
    }

    pub fn PrintInt(&mut self, value: i64, base: u32) {
        let mut buffer: [u8; 20] = [0; 20];
        let mut index = 0;

        let isNeg = value < 0;
        let mut absValue = if isNeg { -value } else { value };

        while absValue != 0 {
            buffer[index] = (absValue%(base as i64)) as u8 + '0' as u8;
            absValue /= base as i64;
            index += 1;
        }

        if isNeg {
            buffer[index] = '-' as u8;
            index += 1;
        }

        if value == 0 {
            buffer[0] = '0' as u8;
            index += 1;
        }

        for i in (0..index).rev() {
            self.PrintChar(buffer[i] as char)
        }
    }

    pub fn PrintChar(&mut self, character: char) {
        if character == '\n' {
            if !self.SetCursor(self.m_CursorX, self.m_CursorY + 1) {
                if self.m_Mode == Mode::Rollover {
                    self.SetCursor(0, 0);
                } else {
                    self.AddLine();
                    self.SetCursor(0, self.m_SizeY - 1);
                }
            }
            self.ClearLine();
        } else {
            self.PrintCharAt(character, self.m_CursorX, self.m_CursorY);

            if !self.SetCursor(self.m_CursorX + 1, self.m_CursorY) {
                if !self.SetCursor(0, self.m_CursorY + 1) {
                    if self.m_Mode == Mode::Rollover {
                        self.SetCursor(0, 0);
                    } else {
                        self.AddLine();
                        self.SetCursor(0, self.m_SizeY - 1);
                    }
                }
                self.ClearLine();
            }
        }
    }

    pub fn SetCursor(&mut self, x: u32, y: u32) -> bool {
        if x >= self.m_SizeX || y >= self.m_SizeY {
            return false;
        }

        self.m_CursorX = x;
        self.m_CursorY = y;

        true
    }

    pub fn SetBackgroundColor(&mut self, red: u8, green: u8, blue: u8) {
        self.m_BackgroundColor = ((red as u32) << 16) | ((green as u32) << 8) | (blue as u32);
    }

    pub fn SetForegroundColor(&mut self, red: u8, green: u8, blue: u8) {
        self.m_ForegroundColor = ((red as u32) << 16) | ((green as u32) << 8) | (blue as u32);
    }

    pub fn SetColor(&mut self, bgred: u8, bggreen: u8, bgblue: u8, fgred: u8, fggreen: u8, fgblue: u8) {
        self.m_BackgroundColor = ((bgred as u32) << 16) | ((bggreen as u32) << 8) | (bgblue as u32);
        self.m_ForegroundColor = ((fgred as u32) << 16) | ((fggreen as u32) << 8) | (fgblue as u32);
    }

    pub fn SetMode(&mut self, mode: Mode) {
        self.m_Mode = mode;
    }

    fn AddLine(&self) {
        self.m_Framebuffer.ShiftUp(16);
    }

    fn ClearLine(&self) {
        for i in 0..self.m_SizeX {
            self.PrintCharColor(' ', i, self.m_CursorY, self.m_ForegroundColor, 0);
        }
    }

    fn PrintCharAt(&self, character: char, x: u32, y: u32) {
        self.PrintCharColor(character, x, y, self.m_ForegroundColor, self.m_BackgroundColor);
    }

    fn PrintCharColor(&self, character: char, x: u32, y: u32, fg: u32, bg: u32) {
        let font = baremetal_unifont::get_glyph(character);
        if let Some(mask) = font {
            for ychar in 0..16 as u32 {
                for xchar in 0..8 as u32 {
                    if mask.get(xchar as usize, ychar as usize) {
                        self.m_Framebuffer.SetPixel((x * 8 + xchar) as u64, (y * 16 + ychar) as u64, fg);
                    } else {
                        self.m_Framebuffer.SetPixel((x * 8 + xchar) as u64, (y * 16 + ychar) as u64, bg);
                    }
                }
            }
        }
    }
}