#pragma once
// Drafted by tools/gen_headers.py for PlotItems: verify and fix; every line is
// from what matched files prove. sizeof 0x50 (structs.csv / matched files), 3
// virtual slots own, 3 overrides.
#include "DirtyFlaggable.h"
#include "ListItemLocation.h"
#include <stddef.h>

class PlotItems : public ListItemLocation, public DirtyFlaggable
{
  public:
    static void __cdecl SaveSchema(Gff4::Template *schema, Gff4::RootedFile *file); // 0x0080CFB0
    virtual void Save(Gff4::BlockRef *saveStruct);      // new slot 26, 0x0080CFD0
    virtual void SaveEmpty(Gff4::BlockRef *saveStruct); // new slot 27, 0x0080D010
    virtual void Load(Gff4::BlockRef *saveStruct);      // new slot 28, 0x0080CFF0
    virtual ~PlotItems();                     // override slot 0, 0x0080D080
    virtual void OnItemAdded(ItemMove *event);     // override slot 21, 0x0080D1A0
    virtual void OnItemRemoved(ItemMove *event);   // override slot 22, 0x0080D1A0
    // virtual ~PlotItems();  // override slot 0 of the table at +72, 0x0080D070
    // (not declared: secondary table)
    PlotItems(unsigned int owner); // 0x0080D0A0
};
