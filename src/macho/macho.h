#ifndef MACHO_H
#define MACHO_H

typedef struct MACHO_Section MACHO_Section;
struct MACHO_Section {
    String8 name;      // Section name (e.g., "__text", "__debug_info")
    String8 segname;   // Segment name this section belongs to (e.g., "__TEXT", "__DWARF")
    U64 addr;      // Virtual memory address of the section
    U64 size;      // Size of the section in memory
    U32 offset;    // File offset to the section's data
    U32 flags;     // Section flags

    String8 data;
};

typedef struct MACHO_SectionArray MACHO_SectionArray;
struct MACHO_SectionArray {
    MACHO_Section *v;
    U64 count;
};

// Represents a single segment
typedef struct {
    String8 name;      // Segment name (e.g., "__TEXT", "__DATA", "__DWARF")
    U64 vmaddr;    // Virtual memory address of the segment
    U64 vmsize;    // Size of the segment in memory
    U64 fileoff;   // File offset to the segment's data
    U64 filesize;  // Size of the segment's data in the file
    U32 maxprot;   // Maximum virtual memory protection
    U32 initprot;  // Initial virtual memory protection

    // Sections within this segment
    MACHO_SectionArray sections;
} MACHO_Segment;

typedef struct MACHO_SegmentArray MACHO_SegmentArray;
struct MACHO_SegmentArray {
    MACHO_Segment *v;
    U64 count;
};

// Represents a parsed Mach-O file
typedef struct {
    U8 *filename;
    void *file_data;      // mmap'd pointer to file content
    U64 file_size;

    U32 magic;       // Mach-O magic number (e.g., MH_MAGIC_64)
    U32 cputype;
    U32 cpusubtype;
    U32 filetype;    // e.g., MH_EXECUTE, MH_DSYM
    U32 ncmds;       // Number of load commands
    U32 sizeofcmds;  // Total size of load commands

    MACHO_SegmentArray segments;  // Array of parsed segments
} MACHO_Bin;

internal String8 macho_dwarf_dsym_path_from_exe_path(Arena *arena, String8 path);
internal MACHO_Bin macho_bin_from_path(Arena *arena, String8 path);
internal MACHO_Bin macho_bin_from_exe_and_dwarf_data(Arena *arena, String8 data, String8 dwarf_data);
internal B32 macho_is_dwarf_present_from_bin(String8 data, MACHO_Bin *bin);
internal U64 macho_base_addr_from_bin(MACHO_Bin *bin);

#endif

