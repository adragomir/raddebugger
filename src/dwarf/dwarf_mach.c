internal B32
dw_is_dwarf_present_from_macho_bin(String8 raw_image, MACHO_Bin *bin) {
    B32 is_dwarf_present = 0;
    for EachIndex(idx, bin->segments.count) {
        MACHO_Segment *segment = &bin->segments.v[idx];
        String8 name = segment->name;;
        DW_SectionKind s = dw_section_kind_from_string(segment->name);
        is_dwarf_present = (s != DW_Section_Null);
        if(is_dwarf_present) {
            break;
        }
    }
    return is_dwarf_present;
}

internal DW_Input
dw_input_from_macho_bin(Arena *arena, String8 raw_image, MACHO_Bin *bin) {
    DW_Input result = {0};
    B32 is_section_present[ArrayCount(result.sec)] = {0};

    for(U64 seg_idx = 0; seg_idx < bin->segments.count; seg_idx++) {
        if (strcmp(bin->segments.v[seg_idx].name.str, "__DWARF") == 0) {
            MACHO_Segment *segment = &bin->segments.v[seg_idx];
            for(U64 sec_idx = 0; sec_idx < segment->sections.count; sec_idx++) {
                String8 section_name = segment->sections.v[sec_idx].name;
                DW_SectionKind section_kind = dw_section_kind_from_string(section_name);
                if(section_kind != DW_Section_Null) {
                    is_section_present[section_kind] = 1;
                    DW_Section *d = &result.sec[section_kind];
                    d->name   = push_str8_copy(arena, section_name);
                    d->data   = push_str8_copy(arena, segment->sections.v[sec_idx].data);
                    d->is_dwo = false;
                }
            }
        }
    }
    return result;
}

