pub struct CPUAssemblyx86_64;

impl crate::Assembly::CPU::CPUAssemblyTrait for CPUAssemblyx86_64 {
    fn halt() -> ! {
        unsafe { core::arch::asm!("hlt") }
        panic!("CPU halted!");
    }
}