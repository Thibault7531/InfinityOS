<div align="center">

# InfinityOS

**A cross-platform operating system written in Rust.**

Infinity OS is a personal project made as a learning experience to understand how operating systems work.

<p>
  <a href="#showcase">Showcase</a> ·
  <a href="#building">Building</a>
</p>

</div>

## Showcase

<p align="center">
  <img src="Docs/Images/Screenshot_20261213_180623.png" alt="InfinityOS showing a normal boot on x86_64" width="100%">
</p>

<p align="center"><em>InfinityOS - Boot on x86_64</em></p>

## Building

### Requirements

- Rust nightly toolchain (`rustup toolchain install nightly`)
- rust-src (`rustup component add rust-src`)
- xorriso
- Using RustRover is recommended
- QEMU

### Configure and build

- x86_64: `cargo run --target x86_64.json`
- ARM64: `cargo run --target aarch64.json`