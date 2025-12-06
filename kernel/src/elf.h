#pragma once
#include "prelude.h"

typedef struct {
    u8* data;
    u64 length;
} ElfLoader;

#define EI_NIDENT 16

typedef struct
{
    u8 e_ident[EI_NIDENT]; // Magic number and other info
    u16 e_type;            // Object file type
    u16 e_machine;         // Architecture
    u32 e_version;         // Object file version
    u64 e_entry;           // Entry point virtual address
    u64 e_phoff;           // Program header table file offset
    u64 e_shoff;           // Section header table file offset
    u32 e_flags;           // Processor-specific flags
    u16 e_ehsize;          // ELF header size in bytes
    u16 e_phentsize;       // Program header table entry size
    u16 e_phnum;           // Program header table entry count
    u16 e_shentsize;       // Section header table entry size
    u16 e_shnum;           // Section header table entry count
    u16 e_shstrndx;        // Section header string table index
} Elf64_Ehdr;

typedef struct
{
    u32 p_type;   // Segment type
    u32 p_flags;  // Segment flags
    u64 p_offset; // Segment file offset
    u64 p_vaddr;  // Segment virtual address
    u64 p_paddr;  // Segment physical address
    u64 p_filesz; // Segment size in file
    u64 p_memsz;  // Segment size in memory
    u64 p_align;  // Segment alignment
} Elf64_Phdr;

typedef struct
{
    u32 sh_name;
    u32 sh_type;
    u64 sh_flags;
    u64 sh_addr;
    u64 sh_offset;
    u64 sh_size;
    u32 sh_link;
    u32 sh_info;
    u64 sh_addralign;
    u64 sh_entsize;
} Elf64_Shdr;

enum Elf_EIs {
    EI_MAG0 = 0,
    EI_MAG1 = 1,
    EI_MAG2 = 2,
    EI_MAG3 = 3,
    EI_CLASS = 4,
    EI_DATA = 5,
    EI_VERSION = 6,
    EI_OSABI = 7,
    EI_ABIVERSION = 8,
    EI_PAD = 9,
};

enum Elf_ETs {
    ET_NONE = 0,
    ET_REL = 1,
    ET_EXEC = 2,
    ET_DYN = 3,
    ET_CORE = 4,
    ET_LOPROC = 0xff00,
    ET_HIPROC = 0xffff,
};

enum Elf_EMs {
    EM_NONE = 0,
    EM_M32 = 1,
    EM_SPARC = 2,
    EM_386 = 3,
    EM_68K = 4,
    EM_88K = 5,
    EM_860 = 7,
    EM_MIPS = 8,
    EM_MIPS_RS4_BE = 10,
    EM_SPARC64 = 11,
    EM_PARISC = 15,
    EM_VPP500 = 17,
    EM_SPARC32PLUS = 18,
    EM_960 = 19,
    EM_PPC = 20,
    EM_V800 = 36,
    EM_FR20 = 37,
    EM_RH32 = 38,
    EM_RCE = 39,
    EM_ARM = 40,
    EM_ALPHA = 41,
    EM_SH = 42,
    EM_SPARCV9 = 43,
    EM_TRICORE = 44,
    EM_ARC = 45,
    EM_H8_300 = 46,
    EM_H8_300H = 47,
    EM_H8S = 48,
    EM_H8_500 = 49,
    EM_IA_64 = 50,
    EM_MIPS_X = 51,
    EM_COLDFIRE = 52,
    EM_68HC12 = 53,
    EM_X86_64 = 62,
    EM_PDSP = 63,
    EM_FX66 = 66,
    EM_ST9PLUS = 67,
    EM_ST7 = 68,
    EM_68HC16 = 69,
    EM_68HC11 = 70,
    EM_68HC08 = 71,
    EM_68HC05 = 72,
    EM_SVX = 73,
    EM_ST19 = 74,
    EM_VAX = 75,
    EM_CRIS = 76,
    EM_JAVELIN = 77,
    EM_FIREPATH = 78,
    EM_ZSP = 79,
    EM_MMIX = 80,
    EM_HUANY = 81,
    EM_PRISM = 82,
    EM_AVR = 83,
    EM_FR30 = 84,
    EM_D10V = 85,
    EM_D30V = 86,
    EM_V850 = 87,
    EM_M32R = 88,
    EM_MN10300 = 89,
    EM_MN10200 = 90,
    EM_PJ = 91,
    EM_OPENRISC = 92,
    EM_ARC_A5 = 93,
    EM_XTENSA = 94,
    EM_ALTERA_NIOS2 = 113,
    EM_AARCH64 = 183,
    EM_TILEPRO = 188,
    EM_MICROBLAZE = 189,
    EM_TILEGX = 191,
    EM_RISCV = 243,
    EM_NUM = 244,
};

enum Elf_PTs {
    PT_NULL = 0,
    PT_LOAD = 1,
    PT_DYNAMIC = 2,
    PT_INTERP = 3,
    PT_NOTE = 4,
    PT_SHLIB = 5,
    PT_PHDR = 6,
    PT_TLS = 7,
};

enum Elf_PFs {
    PF_X = 1 << 0,
    PF_W = 1 << 1,
    PF_R = 1 << 2,
};

bool elf_loader_check_len(u64 image_len, u64 offset, u64 size);
bool elf_loader_new(ElfLoader* loader, u8* image, u64 image_len);
Elf64_Ehdr* elf_loader_get_header(ElfLoader* loader);
u16 elf_loader_get_program_header_count(ElfLoader* loader);
Elf64_Phdr* elf_loader_get_program_header(ElfLoader* loader, u16 index);
u16 elf_loader_get_section_header_count(ElfLoader* loader);
Elf64_Shdr* elf_loader_get_section_header(ElfLoader* loader, u16 index);