#pragma once
// Drafted by tools/gen_headers.py for Clip: verify and fix; every line is from
// what matched files prove.
#include "Gff4/StructReader.h"
#include <stddef.h>

class Clip
{
  public:
    // A key of the clip's event track, read straight out of the GFF4 image:
    // Gff4::StructReader (+0, 0x10 bytes) with no members of its own that the
    // three accessors touch (each asks the reader for its template view and reads
    // field N of it: 0x0080E360 field 1, 0x00815950 field 2, 0x007CFE70 field 3).
    // Size beyond the base is unknown.
    class EventKey : public Gff4::StructReader
    {
      public:
        unsigned int GetId();       // 0x0080E360, plain ret: field 1 as a dword
        unsigned int GetTarget();   // 0x00815950, plain ret: field 2 as a dword (the
                                    // library row says void; eax is the read value)
        const wchar_t *GetString(); // 0x007CFE70, plain ret: field 3 as a string pointer
    };

    char pad_0000[0x6C]; // +0x0 nothing proves a field here
    int node;            // +0x6C
};
typedef char Clip_off_node[offsetof(Clip, node) == 0x6C ? 1 : -1];
