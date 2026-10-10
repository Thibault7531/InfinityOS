use core::arch::asm;

#[repr(C, packed)]
pub struct Gdtr {
    pub limit: u16,
    pub base: u64,
}

#[repr(C, packed)]
#[derive(Copy, Clone)]
pub struct GdtEntry {
    pub limit_low: u16,
    pub base_low: u16,
    pub base_middle: u8,
    pub access: u8,
    pub flags_limit_high: u8,
    pub base_high: u8
}

const PRESENT: u8 = 1 << 7;
const RING0: u8 = 0 << 5;
const SYSTEM_DESCRIPTOR: u8 = 1 << 4;
const EXECUTABLE: u8 = 1 << 3;
const READ_WRITE: u8 = 1 << 1;

const LONG_MODE: u8 = 1 << 5;
const PAGE_GRANULARITY: u8 = 1 << 7;

const KERNEL_CODE_ACCESS: u8 = PRESENT | RING0 | SYSTEM_DESCRIPTOR | EXECUTABLE | READ_WRITE;
const KERNEL_DATA_ACCESS: u8 = PRESENT | RING0 | SYSTEM_DESCRIPTOR | READ_WRITE;
const KERNEL_CODE_FLAGS: u8 = LONG_MODE | PAGE_GRANULARITY;
const KERNEL_DATA_FLAGS: u8 = PAGE_GRANULARITY;

pub const KERNEL_CODE_SEL: u16 = 0x08;
pub const KERNEL_DATA_SEL: u16 = 0x10;

#[unsafe(link_section = ".data")]
static GDT: [GdtEntry; 3] = [
    GdtEntry::null(),
    GdtEntry::new(KERNEL_CODE_ACCESS, KERNEL_CODE_FLAGS),
    GdtEntry::new(KERNEL_DATA_ACCESS, KERNEL_DATA_FLAGS),
];

impl GdtEntry {
    pub const fn new(access: u8, flags: u8) -> Self {
        GdtEntry {
            limit_low: 0xFFFF,
            base_low: 0,
            base_middle: 0,
            access,
            flags_limit_high: (flags & 0xF0) | 0x0F,
            base_high: 0
        }
    }

    pub const fn null() -> Self {
        GdtEntry {
            limit_low: 0,
            base_low: 0,
            base_middle: 0,
            access: 0,
            flags_limit_high: 0,
            base_high: 0
        }
    }
}

pub unsafe fn init_gdt() {
    #[cfg(target_arch = "x86_64")]
    {
        let gdtr = Gdtr {
            limit: (core::mem::size_of_val(&GDT) - 1) as u16,
            base: GDT.as_ptr() as u64
        };

        asm!("lgdt [{}]", in(reg) &gdtr, options(readonly, nostack, preserves_flags));

        asm!(
            "push {code_sel}",
            "lea {tmp}, [2f + rip]",
            "push {tmp}",
            "retfq",
            "2:",
            "mov ds, {data_sel:x}",
            "mov es, {data_sel:x}",
            "mov ss, {data_sel:x}",
            code_sel = in(reg) u64::from(KERNEL_CODE_SEL),
            data_sel = in(reg) u64::from(KERNEL_DATA_SEL),
            tmp = out(reg) _,
            options(nostack)
        );
    }
}