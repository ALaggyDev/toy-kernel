#include "elf.h"

bool elf_loader_check_len(u64 image_len, u64 offset, u64 size)
{
    // Overflow-safe length check

    if (offset > image_len)
        return false;
    return size <= image_len - offset;
}

bool elf_loader_new(ElfLoader* loader, u8* image, u64 image_len)
{
    Elf64_Ehdr* ehdr = (Elf64_Ehdr*)image;

    if (ehdr->e_ident[EI_MAG0] != '\x7f' || ehdr->e_ident[EI_MAG1] != 'E' || ehdr->e_ident[EI_MAG2] != 'L' || ehdr->e_ident[EI_MAG3] != 'F') {
        // Not a valid ELF file
        return false;
    }

    if (ehdr->e_ident[EI_CLASS] != 2) {
        // Not a 64-bit ELF file
        return false;
    }

    if (ehdr->e_ident[EI_DATA] != 1) {
        // Not little-endian
        return false;
    }

    if (ehdr->e_ident[EI_VERSION] != 1) {
        // Invalid ELF version
        return false;
    }

    if (ehdr->e_type != ET_EXEC) {
        // Not an executable file
        // TODO: Only EXEC elf type is supported at this moment
        return false;
    }

    if (ehdr->e_machine != EM_X86_64) {
        // Not an x86-64 ELF file
        return false;
    }

    if (ehdr->e_version != 1) {
        // Invalid ELF version
        return false;
    }

    loader->data = image;
    loader->length = image_len;
    return true;
}

Elf64_Ehdr* elf_loader_get_header(ElfLoader* loader)
{
    return (Elf64_Ehdr*)loader->data;
}

u16 elf_loader_get_program_header_count(ElfLoader* loader)
{
    Elf64_Ehdr* ehdr = elf_loader_get_header(loader);
    return ehdr->e_phnum;
}

Elf64_Phdr* elf_loader_get_program_header(ElfLoader* loader, u16 index)
{
    Elf64_Ehdr* ehdr = elf_loader_get_header(loader);

    u64 phdr_offset = ehdr->e_phoff + ehdr->e_phentsize * index;
    if (!elf_loader_check_len(loader->length, phdr_offset, sizeof(Elf64_Phdr))) {
        // Program header out of bounds
        return NULL;
    }

    return (Elf64_Phdr*)(loader->data + phdr_offset);
}

u16 elf_loader_get_section_header_count(ElfLoader* loader)
{
    Elf64_Ehdr* ehdr = elf_loader_get_header(loader);
    return ehdr->e_shnum;
}

Elf64_Shdr* elf_loader_get_section_header(ElfLoader* loader, u16 index)
{
    Elf64_Ehdr* ehdr = elf_loader_get_header(loader);

    u64 shdr_offset = ehdr->e_shoff + ehdr->e_shentsize * index;
    if (!elf_loader_check_len(loader->length, shdr_offset, sizeof(Elf64_Shdr))) {
        // Section header out of bounds
        return NULL;
    }

    return (Elf64_Shdr*)(loader->data + shdr_offset);
}