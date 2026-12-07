#pragma once
// Backpack: promoted from the generated draft; offsets and size asserted below.
// sizeof 0x50 (structs.csv / matched files), 3 virtual slots own, 3 overrides.
#include "DirtyFlaggable.h"
#include "ListItemLocation.h"
#include <stddef.h>

class Backpack : public ListItemLocation, public DirtyFlaggable
{
  public:
    virtual void Save(Gff4::BlockRef *saveStruct);      // new slot 26, 0x0080D140
    virtual void SaveEmpty(Gff4::BlockRef *saveStruct); // new slot 27, 0x0080D180
    virtual void Load(Gff4::BlockRef *saveStruct);      // new slot 28, 0x0080D160
    virtual ~Backpack();                      // override slot 0, 0x0080D200
    virtual void OnItemAdded(ItemMove *event);     // override slot 21, 0x0080D1A0
    virtual void OnItemRemoved(ItemMove *event);   // override slot 22, 0x0080D1A0
    // virtual ~Backpack();  // override slot 0 of the table at +72, 0x0080D1F0
    // (not declared: secondary table)
    Backpack(unsigned int owner, unsigned int arg2,
             unsigned int arg3);                              // 0x0080D220
    static void __cdecl SaveSchema(Gff4::Template *schema, Gff4::RootedFile *file); // 0x0080D120
};
typedef char Backpack_size[sizeof(Backpack) == 0x50 ? 1 : -1];
