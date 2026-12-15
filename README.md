# MHOS

**MHOS** (Mini Home OS) is an experimental 64-bit operating system for x86_64,
written in C and NASM. It currently uses a custom UEFI bootloader to load an
ELF kernel, configure basic CPU structures and draw text through a framebuffer.

> This project is an educational work in progress. It is not intended for
> production use and may not start reliably on real hardware.

## Features

- UEFI x86_64 bootloader
- ELF kernel loading and validation
- Transfer of the UEFI memory map and GPU configuration to the kernel
- GDT and IDT initialization
- PS/2 keyboard handling
- Basic framebuffer text rendering
- Kernel memory allocation and deallocation
- RTC time display
- Interrupt handlers
- Experimental Pong and shell modules

The shell, Pong and shutdown modules are still under development.

## Requirements

Linux is currently the recommended development environment.

To compile MHOS, you need:

- GCC
- NASM
- GNU Make
- GNU `ld`
- GNU-EFI development files
- `parted`
- `dosfstools`
- `util-linux` (`losetup`)

QEMU and OVMF are required to run MHOS in a virtual machine.

### Debian / Ubuntu

```sh
sudo apt update
sudo apt install build-essential nasm make gnu-efi parted dosfstools \
  util-linux ovmf qemu-system-x86
```

### Arch Linux

```sh
sudo pacman -S gcc nasm make gnu-efi parted dosfstools util-linux ovmf qemu
```

Windows users can use WSL, but building and testing require a compatible Linux
environment with access to the required tools and virtual machine software.

## Build

Clone the repository and enter the project directory:

```sh
git clone https://github.com/Rutvam/mini_home_os.git
cd mini_home_os
```

Build the bootloader, kernel and FAT32 disk image:

```sh
make clean && make compile-all
```

The build creates:

- `compile/boot/boot.efi` - the UEFI bootloader
- `compile/kernel/kernel.elf` - the ELF kernel
- `esp.img` - the 64 MiB FAT32 ESP disk image

`make compile-all` and `make ranger` can require `sudo` because they create
loop devices and mount the ESP image.

## Run

### QEMU

```sh
make QEMU
```

This target rebuilds the disk image and starts QEMU with UEFI firmware.

For GDB debugging:

```sh
make QEMU-debug
```

QEMU will pause and listen on `localhost:1234` by default. Connect with GDB
and set a breakpoint before continuing the guest.

### VirtualBox

```sh
make VBox
```

This target rebuilds the disk image, converts it to VDI format and launches a
registered VM named `MyOS`.

VirtualBox must already be installed and `VBoxManage` must be available in
`$PATH`.

## Make targets

| Target | Description |
| --- | --- |
| `make compile-all` | Clean and compile the bootloader and kernel, then build `esp.img` |
| `make BOOT` | Compile `boot.efi` |
| `make KERNEL` | Compile `kernel.elf` |
| `make ranger` | Build and mount the FAT32 ESP image |
| `make QEMU` | Build and run the OS in QEMU |
| `make QEMU-debug` | Build and start QEMU with GDB debugging enabled |
| `make VBox` | Build and run the OS in VirtualBox |
| `make clean` | Remove generated bootloader and kernel output directories |

## Project layout

```text
boot/                    UEFI bootloader
kernel/
  core/
    function/            Kernel utilities
    gdt/                 Global descriptor table
    idt/                 Interrupt descriptor table and handlers
  data/                  Shared kernel values and graphics data
  pong/                  Experimental Pong module
  shell/                 Experimental shell module
  shutdown/              Shutdown module
  kernel_entry.asm       64-bit assembly entry point
  linker.ld              Kernel linker script
compile/                 Generated bootloader and kernel objects
doc/                     Technical notes
esp.img                  Generated EFI system partition image
```

Additional technical notes are available in [`doc/`](doc/).

## Development status

- [x] UEFI bootloader
- [x] ELF kernel loading
- [x] Loader parameter transfer
- [x] GDT, IDT and exception handlers
- [x] PS/2 keyboard input
- [x] Framebuffer text output
- [ ] Complete shell commands
- [ ] Functional Pong implementation
- [ ] System shutdown
- [ ] Real-hardware stability

## Contributing

Contributions are welcome. Before submitting a change:

1. Keep the change focused and document new behavior.
2. Test the boot process with QEMU whenever possible.
3. Note real-hardware, QEMU or VirtualBox behavior in the pull request.
4. Do not commit generated images or build objects unless they are
   intentionally part of the change.

## License

The original MHOS code is licensed under the MIT License. See
[LICENSE](LICENSE).

Third-party components keep their own licenses and attribution requirements.

## Third-party acknowledgements

The UEFI bootloader reuses or derives loader structures and definitions from
[KNNSpeed/Simple-UEFI-Bootloader](https://github.com/KNNSpeed/Simple-UEFI-Bootloader)
(version V2.3). Reused code includes `GPU_CONFIG`, `LOADER_PARAMS` and related
loader parameter definitions.

The original project is distributed under its Custom Attribution License
(“PD with Credit”). Its source and licensing terms are acknowledged and
respected.

## Author

- [Rutvam](https://github.com/Rutvam)
