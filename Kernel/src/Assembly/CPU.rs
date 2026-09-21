pub trait CPUAssemblyTrait {
    fn halt() -> !;
}

/*
pub fn halt() -> ! {
    #[cfg(target_arch = "x86_64")]
    unsafe { asm!("hlt") }

    #[cfg(target_arch = "aarch64")]
    unsafe { asm!("wfi") }

    loop {}
}
 */