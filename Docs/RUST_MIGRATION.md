# Migrating InfinityOS kernel from C++ to Rust (detailed checklist + examples)

This document is an actionable checklist and contains concrete example files to migrate the repository's kernel incrementally from C++ to Rust. It includes full example content for Cargo.toml, .cargo/config.toml, target JSONs, build.rs, a C shim (fallback), a Rust-based limine option (using a crate-like approach), Makefile, and CI snippets.

Goal: cross-platform (x86_64 + AArch64), minimal friction for development, maintain Limine boot support, and an easy "one-command" QEMU test.

---

SUMMARY OF TASKS (high level)

1. Add a Cargo workspace and a Kernel Rust crate.
2. Configure cross-targets (.json) and .cargo/config.toml.
3. Add a build.rs to compile a C shim and link custom linker script(s).
4. Provide two options for Limine header: (A) keep C shim (fast, robust), (B) generate header in Rust using the `limine` crate or manual static (no C).
5. Add a Makefile target to build + make ISO + run QEMU in one command.
6. Add CI example to build and optionally smoke-test in QEMU.

Each task below includes exact example files to paste into the repo.

---

1) Create workspace: root Cargo.toml

File: Cargo.toml (repo root)

[workspace]
members = [
  "Kernel"
]

Notes: This makes Kernel a workspace member and allows running cargo commands at repo root.

---

2) Kernel crate: Kernel/Cargo.toml

File: Kernel/Cargo.toml

[package]
name = "infinityos-kernel"
version = "0.1.0"
edition = "2021"
build = "build.rs"

[dependencies]
# these are suggestions; add only what you need as you port
x86_64 = { version = "0.15", optional = true }
volatile = "0.4"
spin = "0.9"
uart_16550 = "0.3"

[features]
default = ["x86_64"]

[profile.dev]
opt-level = 2

[profile.release]
opt-level = "z"

Notes:
- `build = "build.rs"` allows compiling C shim and emitting link args.
- Keep dependencies minimal; add `alloc` usage later.

---

3) .cargo/config.toml (control target and linker)

File: .cargo/config.toml (repo root)

[build]
target = "x86_64.json"

[target.x86_64.json]
runner = ""
linker = "ld.lld"

[target.aarch64.json]
linker = "ld.lld"

Notes:
- Place x86_64.json and aarch64.json under the repo root (see next section).
- Use `ld.lld` if available; otherwise change to system `ld`.

---

4) Target JSONs (exact examples)

File: target/x86_64.json

{
  "llvm-target": "x86_64-unknown-none-gnu",
  "arch": "x86_64",
  "os": "none",
  "vendor": "unknown",
  "endian": "little",
  "linker-flavor": "ld",
  "linker": "ld.lld",
  "executables": true,
  "disable-redzone": true,
  "panic-strategy": "abort",
  "features": "",
  "pre-link-args": {"ld": ["-melf_x86_64"]}
}

File: target/aarch64.json

{
  "llvm-target": "aarch64-unknown-none",
  "arch": "aarch64",
  "os": "none",
  "vendor": "unknown",
  "endian": "little",
  "linker-flavor": "ld",
  "linker": "ld.lld",
  "executables": true,
  "disable-redzone": true,
  "panic-strategy": "abort",
  "features": "",
  "pre-link-args": {"ld": ["-melf64lriscv"]}
}

Notes: Adjust pre-link args for your toolchain; the x86_64 example sets `-melf_x86_64` to ensure correct ELF class.

---

5) Kernel Rust entry (minimal working example)

File: Kernel/src/main.rs

#![no_std]
#![no_main]

use core::panic::PanicInfo;

// Exported entry called from shim (C) or from assembly start symbol
#[no_mangle]
pub extern "C" fn kernel_main() -> ! {
    // Minimal test: loop forever. Later: initialize VGA/terminal/serial.
    loop {}
}

#[panic_handler]
fn panic(_info: &PanicInfo) -> ! {
    loop {}
}

Notes:
- `kernel_main` is extern "C" so it can be called from a shim or an assembly entrypoint.

---

6) Option A (recommended initially): C shim that provides Limine header

File: Kernel/limine_shim/shim.c

#include "../Limine/limine.h"

extern void kernel_main(void);

// Provide Limine header in its own section
__attribute__((section(".limine")))
volatile struct limine_header limine_header = {
    .revision = 0
};

// Entry symbol expected by LIMINE/boot flow. Keep minimal.
void _start(void) {
    // If platform needs stack setup, add here. Otherwise assume linker script handles it.
    kernel_main();
    for(;;) __asm__("hlt");
}

Integration notes:
- build.rs compiles this C file and links the object into the Rust binary.
- This approach avoids needing to reproduce Limine header layout in Rust.

---

7) Option B: Generate Limine header from Rust using the `limine` crate or manual static

A) Using a crate (preferred when available):
- Add to Kernel/Cargo.toml:

[dependencies]
limine = "0.1" # verify the latest on crates.io before use

- Example usage (Kernel/src/limine_header.rs):

#![no_std]

use limine::LimineHeader;

#[no_mangle]
#[link_section = ".limine"]
static LIMINE_HEADER: LimineHeader = LimineHeader::new();

Notes:
- The actual API depends on the crate. Check the crate's README for exact names and usage.
- This removes the need for a C shim for the header, but you may still need an assembly _start to set up stack and call kernel_main.

B) Manual static (no external crate):

If you don't want to depend on a crate, you can recreate the header struct in Rust. Example:

#[repr(C)]
struct LimineHeader {
    revision: u64,
    // add fields exactly matching limine.h as `u64` or pointer types, matching target pointer width
}

#[no_mangle]
#[link_section = ".limine"]
static LIMINE_HEADER: LimineHeader = LimineHeader { revision: 0 };

Be extremely careful: struct layout must match the C header exactly.

---

8) build.rs (compile shim and emit linker args)

File: Kernel/build.rs

fn main() {
    // Compile C shim
    cc::Build::new()
        .file("limine_shim/shim.c")
        .include("../Limine")
        .compile("limine_shim");

    // Link the platform linker script. Use CARGO_MANIFEST_DIR to compute path.
    let manifest_dir = std::env::var("CARGO_MANIFEST_DIR").unwrap();
    println!("cargo:rustc-link-arg=-T{}/Platform/x86_64/linker.ld", manifest_dir);

    // Pass linker sections/args if needed for AArch64 when cross-building.
}

Notes:
- Add `cc = "*"` to Kernel/Cargo.toml `[build-dependencies]`.
- For AArch64 build, adapt the linker script path in build.rs based on target env var: `env::var("TARGET")`.

---

9) Linker script adjustments

- Reuse Platform/x86_64/linker.ld from the repo. Ensure it defines _start or uses entry symbol from shim.
- If linker script references symbols from C++ code, update names or add stubs until ported.

---

10) Makefile for one-command QEMU test

File: Makefile (repo root)

TARGET = x86_64.json
RUST_TARGET_DIR = target
KERNEL = $(RUST_TARGET_DIR)/x86_64-unknown-none-gnu/release/infinityos-kernel
ISO_DIR = iso
ISO = build/infinityos.iso

.PHONY: run build iso clean

build:
	rustup toolchain install nightly --profile minimal || true
	rustup component add rust-src --toolchain nightly || true
	cargo +nightly build -Z build-std=core,alloc --release --target=target/$(TARGET)

iso: build
	mkdir -p $(ISO_DIR)/boot
	cp $(KERNEL) $(ISO_DIR)/boot/kernel.elf
	cp limine.conf $(ISO_DIR)/
	# Install limine into ISO (requires limine-install and limine binaries available or Vendor/limine present)
	# Example using limine-install (ensure correct path):
	# limine/limine-install $(ISO_DIR) $(ISO)

run: iso
	qemu-system-x86_64 -m 512M -drive format=raw,file=$(ISO) -serial stdio -no-reboot -display none

clean:
	rm -rf $(ISO_DIR) build
	cargo clean

Notes:
- The build target path in KERNEL may differ; inspect `target/*` to confirm final path.
- As a quick shortcut during dev, you can skip iso creation and run qemu with `-kernel $(KERNEL)`.

---

11) Quick CI (GitHub Actions) snippet

File: .github/workflows/ci.yml (minimal)

name: CI
on: [push, pull_request]

jobs:
  build:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v4
      - name: Install dependencies
        run: |
          sudo apt-get update
          sudo apt-get install -y qemu-system-x86 liblz4-tool xorriso
      - name: Install Rust nightly + components
        run: |
          rustup toolchain install nightly
          rustup component add rust-src --toolchain nightly
      - name: Build kernel
        run: cargo +nightly build -Z build-std=core,alloc --release --target=target/x86_64.json
      - name: Smoke test (optional)
        run: |
          # Use qemu -kernel for fast smoke test if you don't want to create ISO
          KERNEL=$(pwd)/target/x86_64-unknown-none-gnu/release/infinityos-kernel
          qemu-system-x86_64 -nographic -m 256M -kernel "$${KERNEL}" -serial stdio -no-reboot & sleep 2; kill $${!} || true

Notes:
- The smoke test is optional (and fragile). Keep CI focused on build success.

---

12) Incremental port strategy (detailed tasks)

A. Scaffolding (1-2 hours)
- Add root Cargo.toml workspace and Kernel crate files above.
- Add build.rs and shim.c.
- Add target JSONs and .cargo/config.toml.
- Run `cargo +nightly build -Z build-std=core,alloc --target=target/x86_64.json` and fix any linker script paths.

B. Boot verification (30–60 minutes)
- Use `qemu -kernel` or full ISO to verify Limine loads the ELF and calls kernel_main.
- If nothing appears, check ELF sections: `readelf -S target/.../infinityos-kernel` and ensure `.limine` section exists.

C. Port subsystems one-by-one (per subsystem: 1–4 hours)
- Terminal/console: port Terminal/Terminal.cpp to a Rust module that writes to VGA buffer or serial.
- CPU/init: port Assembly/CPU.cpp/CPU.h handling to Rust (often platform-specific). Keep assembly files and call via extern.
- IO/drivers: port IO.cpp and low-level device code; keep assembly glue as extern or use `global_asm!`.

D. Replace C++ entrypoints and remove C++ kernel when core is ported.

---

13) Notes about using limine crate vs C shim

- C shim is simplest and most compatible: minimal changes, reuses existing limine.h, and less chance of header mismatch.
- Using a Rust crate to generate Limine header removes C dependency and is cleaner long-term. However:
  - Confirm the crate is maintained and matches Limine header specification.
  - Verify the crate's struct layout on both x86 and AArch64.
- If the crate is unavailable or incomplete, the manual static approach in Rust is possible but error-prone.

---

14) Checklist for each commit when porting

- [ ] Update Cargo.toml with only required deps.
- [ ] Keep build.rs small and deterministic.
- [ ] Add unit tests for pure-Rust modules where possible.
- [ ] When adding a device driver, expose a C-compatible shim for early testing.
- [ ] Keep ISO/Makefile working so `make run` returns a usable QEMU session.

---

15) Next actionable step (I can perform this for you)

Option A (scaffold): create files below in the repo:
- Cargo.toml (root)
- Kernel/Cargo.toml
- .cargo/config.toml
- target/x86_64.json and target/aarch64.json
- Kernel/src/main.rs
- Kernel/build.rs
- Kernel/limine_shim/shim.c
- Makefile (repo root)

If you want a scaffold commit, confirm and I will create these files now and run a quick local build to ensure paths are correct.

---

If anything should be adjusted (e.g., prefer `ld` over `ld.lld`, or want the limine crate option prioritized), reply with the preference and the next scaffold will follow that choice.
