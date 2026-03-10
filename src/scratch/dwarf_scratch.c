// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

////////////////////////////////
//~ rjf: Includes

//- rjf: [h]
#include "base/base_inc.h"
#include "os/os_inc.h"
#include "async/async.h"
#include "rdi/rdi_local.h"
#include "macho/macho.h"
#include "dbgi/dbgi.h"
#include "regs/regs.h"
#include "regs/rdi/regs_rdi.h"
#include "eval/eval_inc.h"
#include "linker/hash_table.h"
#include "elf/elf.h"
#include "elf/elf_parse.h"
#include "coff/coff_inc.h"
#include "dwarf/dwarf_inc.h"

//- rjf: [c]
#include "base/base_inc.c"
#include "os/os_inc.c"
#include "async/async.c"
#include "rdi/rdi_local.c"
#include "macho/macho.c"
#include "dbgi/dbgi.c"
#include "regs/regs.c"
#include "regs/rdi/regs_rdi.c"
#include "eval/eval_inc.c"
#include "linker/hash_table.c"
#include "elf/elf.c"
#include "elf/elf_parse.c"
#include "coff/coff_inc.c"
#include "dwarf/dwarf_inc.c"

////////////////////////////////
//~ rjf: Entry Point

internal void
entry_point(CmdLine *cmdline) {
  Arena *arena = arena_alloc();
  String8 path = str8_cstring("/Users/adragomi/work/personal/debug/raddebugger/build/textperf");
  MACHO_Bin bin = macho_bin_from_path(arena, path);
  for (U32 i = 0; i < bin.segments.count; ++i) {
    printf("  Segment %s\n", bin.segments.v[i].name.str);
    for (U32 j = 0; j < bin.segments.v[i].sections.count; j++) {
      printf("    Section %s\n", bin.segments.v[i].sections.v[j].name);
    }
  }
  String8 tmp = str8_cstring("aaa");
  DW_Input dw_input = dw_input_from_macho_bin(arena, tmp, &bin);
  Arch arch = Arch_arm64;
  String8 aranges_data = dw_input.sec[DW_Section_ARanges].data;
  printf("before dw_unit_ranges_from_data\n");
  Rng1U64List unit_range_list = dw_unit_ranges_from_data(arena, aranges_data);
  printf("range list count: %lld\n", unit_range_list.count);
  Rng1U64Node *node = unit_range_list.first;
  printf("range list min max: 0x%16x 0x%16x\n", node->v.min, node->v.max);


}

