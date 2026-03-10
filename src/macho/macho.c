// Mach-O headers
#include <mach-o/loader.h>
#include <mach-o/nlist.h> // For LC_SYMTAB if you ever want to parse symbols

internal String8
macho_dwarf_dsym_path_from_exe_path(Arena *arena, String8 path) {
    String8 dir = str8_chop_last_slash(path);
    String8 file_name = str8_skip_last_slash(path);
    String8 path_to_dwarf = push_str8f(arena, "%S/%S.dSYM/Contents/Resources/DWARF/%S", dir, file_name, file_name);
    return path_to_dwarf;
}

internal MACHO_Bin macho_bin_from_data(Arena *arena, String8 data) {
    MACHO_Bin bin = {0};
    struct mach_header_64 *header = (struct mach_header_64 *)data.str;
    size_t offset = sizeof(struct mach_header_64);

    // Check Mach-O magic number (only supporting 64-bit for simplicity)
    if (header->magic != MH_MAGIC_64) {
        fprintf(stderr, "Error: not a 64-bit Mach-O file (magic: 0x%x)\n", header->magic);
    }

    bin.magic = header->magic;
    bin.cputype = header->cputype;
    bin.cpusubtype = header->cpusubtype;
    bin.filetype = header->filetype;
    bin.ncmds = header->ncmds;
    bin.sizeofcmds = header->sizeofcmds;

    size_t num_segments = 0;
    size_t saved_offset = offset;
    for (U32 i = 0; i < header->ncmds; ++i) {
        struct load_command *lc = (struct load_command *)((char *)data.str + offset);
        if (lc->cmd == LC_SEGMENT_64) {
            num_segments += 1;
        }
        offset += lc->cmdsize;
    }
    offset = saved_offset;
    bin.segments.v = push_array(arena, MACHO_Segment, num_segments + 1);
    bin.segments.count = num_segments + 1;

    size_t seg_idx = 0;
    for (U32 i = 0; i < header->ncmds; ++i) {
        struct load_command *lc = (struct load_command *)((char *)data.str + offset);
        if (lc->cmd == LC_SEGMENT_64) {
            struct segment_command_64 *seg_cmd = (struct segment_command_64 *)lc;
            offset += sizeof(struct segment_command_64);

            bin.segments.v[seg_idx].name = str8_copy(arena, str8_cstring(seg_cmd->segname));
            bin.segments.v[seg_idx].vmaddr = seg_cmd->vmaddr;
            bin.segments.v[seg_idx].vmsize = seg_cmd->vmsize;
            bin.segments.v[seg_idx].fileoff = seg_cmd->fileoff;
            bin.segments.v[seg_idx].filesize = seg_cmd->filesize;
            bin.segments.v[seg_idx].maxprot = seg_cmd->maxprot;
            bin.segments.v[seg_idx].initprot = seg_cmd->initprot;

            if (seg_cmd->nsects > 0) {
                MACHO_Section *sections = push_array(arena, MACHO_Section, seg_cmd->nsects);
                for (uint32_t j = 0; j < seg_cmd->nsects; ++j) {
                    struct section_64 *section = (struct section_64 *)((char *)data.str + offset);
                    offset += sizeof(struct section_64);
                    sections[j].name = str8_copy(arena, str8_cstring(section->sectname));
                    sections[j].addr = section->addr;
                    sections[j].size = section->size;
                    sections[j].offset = section->offset;
                    sections[j].flags = section->flags;
                    sections[j].data = str8_copy(arena, str8((char *)data.str + section->offset, section->size));
                }
                bin.segments.v[seg_idx].sections.v = sections;
                bin.segments.v[seg_idx].sections.count = seg_cmd->nsects;
            }

            seg_idx += 1;
        } else {
            offset += lc->cmdsize;
        }
    }
    return bin;
}

internal void dump_mach(MACHO_Bin *bin) {
    printf("---------------------------------------\n");
    for (U64 i = 0; i < bin->segments.count; i++) {
        MACHO_Segment *segment = &bin->segments.v[i];
        printf("Segment: %s\n", segment->name.str);
        for (U64 j = 0; j < segment->sections.count; j++) {
            printf("  Section: %s (size: %d)\n", segment->sections.v[j].name.str, segment->sections.v[j].data.size);

        }
    }
    printf("---------------------------------------\n");
}

internal MACHO_Bin macho_bin_from_path(Arena *arena, String8 path) {
    String8 path_to_dwarf = macho_dwarf_dsym_path_from_exe_path(arena, path);
    String8 data = os_data_from_file_path(arena, path);
    String8 dwarf_data = os_data_from_file_path(arena, path_to_dwarf);
    return macho_bin_from_exe_and_dwarf_data(arena, data, dwarf_data);
}

internal MACHO_Bin macho_bin_from_exe_and_dwarf_data(Arena *arena, String8 data, String8 dwarf_data) {
    MACHO_Bin bin = macho_bin_from_data(arena, data);
    MACHO_Bin dwarf_bin = macho_bin_from_data(arena, dwarf_data);
    for (U64 i = 0; i < dwarf_bin.segments.count; i++) {
        if (strcmp(dwarf_bin.segments.v[i].name.str, "__DWARF") == 0) {
            MemoryCopyStruct(&bin.segments.v[bin.segments.count - 1], &dwarf_bin.segments.v[i]);
            break;
        }
    }
    return bin;
}

internal B32 macho_is_dwarf_present_from_bin(String8 data, MACHO_Bin *bin) {
    for (U64 i = 0; i < bin->segments.count; i++) {
        if (strcmp(bin->segments.v[i].name.str, "__DWARF") == 0) {
            return true;
        }
    }
    return false;
}

internal U64
macho_base_addr_from_bin(MACHO_Bin *bin)
{
  U64 base_vmaddr = 0;
  for (U64 i = 0; i < bin->segments.count; i++) {
      if (strcmp(bin->segments.v[i].name.str, "__TEXT") == 0) {
          base_vmaddr = bin->segments.v[i].vmaddr;
      }
  }
  return base_vmaddr;
}

