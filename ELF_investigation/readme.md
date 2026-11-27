# Notes on dissecting an ELF file
# ELF file Layout - Refer to readelf_all.txt for a full view of the the elf file
- The content discussed below will be from different sections of the readelf_all file, sample files can be found in the P1 and P2 directories


# ELF Header
- Identifies the file, architecture, entry point and locations of important tables
- This is sort of a summary of the information different tables you would find down the file like the program headers and the section headers which are presented in tables)


# Section Header
- Sections
    .text -> executable machine instructions
    .rodata -> read-only data and constants
    .data -> initialised global and static variables
    .bss -> uninitialized or zero-initialized global and static variables
    .symtab, .strtab -> symbol and string tables
    .dynamic, .dynsym, .dynstr, .got, .plt -> dynamic linking information and mechanisms
    .debug_* -> optional debugging information (some extra sections will be added to the table if the program is compiled using debug flags)
- Section Header Table -> Describes the sections, including their names, sizes and locations
**Conceptual layout only, the actual ordr and presence of the sections vary. Some information can be omiitted or stripped**
- Might also contain section groups

# Program Header
- Program Header Table -> Describes the segements that the operating systems's loader needs to map into memory

# Notes
- Linux doesn't load ELF sections directly into memory. It loads ELF segments.
- Sections such as .text, .rodata, .data etc are primarily a way of organizing the contents of the ELF file
- Segments, on the other hand, describe how portions of that file should be mapped into a process's virtual address space.
- Example of an ELF segment
   +----------------------------+      +--------------------------------------------+              
   | PT_LOAD (read + execute)   |  or  | PT_LOAD (read + write)                     |   or other segments: PT_INTERP, PT_DYNAMIC, PT_GNU_STACK, etc.
   | .text, potentially .rodata |      | .data, .bss, potentially .dynamic and .got |
   +----------------------------+      +--------------------------------------------+
- Segment can contain multiple sections.
- Illustrative grouping. The actual grouping depends on the linker and ELF configuration.
- The kernel primarily cares about the program header table when loading an executable. The section header table is not required for normal execution and can even be stripped entirely.

# Important commands to know - The executable filename is: test
file test           //Check the file time of the file
readelf -all test   //Inspect the ELF file as a whole
readelf -h test     //Inspect the ELF header
readelf -S test     //Inspect the sections
readelf -l test     //Inspect the program header
objdump -d -Mintel test     //Disassemble the machine instructions
objdump -d -S -M intel test  //Include debugging information and try to associate with source lines
nm -C test          //Inspect the symbols
strings -n 4 test   //Inspect readable strings
strace cat test     //Inspect and prints out a trace of all the system calls made by another process/program
