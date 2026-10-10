fn main() {
    let arch = std::env::var("CARGO_CFG_TARGET_ARCH").unwrap();

    if arch == "x86_64" {
        println!("cargo:rustc-link-arg=-TPlatform/x86_64/linker.ld")
    }
    if arch == "aarch64" {
        println!("cargo:rustc-link-arg=-TPlatform/AArch64/linker.ld")
    }
}