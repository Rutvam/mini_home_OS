# Project structure

```ZSH
❯ tree
.
├── boot
│   ├── function.c
│   ├── function.h
│   └── main.c
├── compile
│   ├── boot
│   │   ├── boot.efi
│   │   ├── boot.so
│   │   ├── function.o
│   │   └── main.o
│   ├── kernel
│   │   ├── gdt
│   │   ├── idt
│   │   └── kernel.elf
│   └── keyboard_driver
│       ├── keyboard.o
│       └── main.o
├── doc
│   ├── ACPI.md
│   ├── base_rust.md
│   └── structur.md
├── esp.img
├── esp.vdi
├── kernel
│   ├── core
│   ├── data
│   │   ├── global_value.c
│   │   ├── global_value.h
│   │   ├── graphics_value
│   │   │   ├── police.c
│   │   │   └── police.h
│   │   └── key_position
│   │       └── key_possition.h
│   ├── function
│   │   ├── function.c
│   │   ├── function.h
│   │   ├── graphics
│   │   │   ├── graphics.c
│   │   │   └── graphics.h
│   │   ├── math
│   │   │   ├── math.c
│   │   │   └── math.h
│   │   ├── memory
│   │   │   ├── alloc
│   │   │   │   └── alloc.c
│   │   │   ├── memory.c
│   │   │   └── memory.h
│   │   ├── print_function
│   │   │   ├── print_function.c
│   │   │   └── print_function.h
│   │   └── random
│   │       ├── random.c
│   │       └── random.h
│   ├── gdt
│   │   ├── GDT.c
│   │   └── GDT.h
│   ├── idt
│   │   ├── handler
│   │   │   ├── GP_handler.c
│   │   │   ├── handler.h
│   │   │   ├── keyboard_handler.c
│   │   │   └── PS2.c
│   │   ├── IDT.c
│   │   └── IDT.h
│   ├── kernel_entry.asm
│   ├── linker.ld
│   ├── main.c
│   ├── pong
│   │   ├── main_pong.c
│   │   └── main_pong.h
│   ├── serial
│   │   ├── serial.c
│   │   └── serial.h
│   ├── shell
│   │   ├── main_shell.c
│   │   └── main_shell.h
│   └── shutdown
│       ├── main_shutdown.c
│       └── main_shutdown.h
├── LICENSE
├── Makefile
├── ovmf_vars.fd
└── README.md

28 directories, 56 files
```

# Variable struct

```Schema
var
├── scancode:      volatile unsigned int 8bit
├── last_scancode: volatile unsigned int 8bit
├── isQEMU:        unsigned int 8bit
├── *params:       struct LOADER_PARAMS
│	├── UEFI_Version:                  UINT32
│	├── Bootloader_MajorVersion:       UINT32
│	├── Bootloader_MinorVersion:       UINT32
│	├── Memory_Map_Descriptor_Version: UINT32
│	├── Memory_Map_Descriptor_Size:    UINTN
│	├── Memory_Map:                    EFI_MEMORY_DESCRIPTOR
│	├── Memory_Map_Size:               UINTN
```
