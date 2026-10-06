pub fn halt() -> ! {
    #[cfg(target_arch = "x86_64")]
    unsafe { core::arch::asm!("hlt") }

    #[cfg(target_arch = "aarch64")]
    unsafe { core::arch::asm!("wfi") }

    loop {}
}