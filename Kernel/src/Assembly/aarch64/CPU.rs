pub struct CPUAssemblyaarch64;

impl crate::Assembly::CPU::CPUAssemblyTrait for CPUAssemblyaarch64 {
    fn halt() -> ! {
        unsafe { core::arch::asm!("hlt 0"); }
        panic!("CPU halted!");
    }
}