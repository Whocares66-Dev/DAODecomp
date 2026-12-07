#pragma once
// Money: promoted from the generated draft; offsets and size asserted below.
// sizeof 0xA4 (structs.csv / matched files), 3 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "DirtyFlaggable.h"
#include <stddef.h>

namespace Gff4
{
class BlockRef;
class Template;
class RootedFile;
} // namespace Gff4

class Money : public SmartData::SmartObject, public DirtyFlaggable
{
  public:
    virtual void Save(Gff4::BlockRef *blockRef);      // new slot 5, 0x007CA060
    virtual void SaveEmpty(Gff4::BlockRef *blockRef); // new slot 6, 0x007CA090
    virtual void Load(Gff4::BlockRef *blockRef);      // new slot 7, 0x007CA0C0
    virtual ~Money();                       // override slot 4, 0x007CA220
    // virtual ~Money();  // override slot 2 of the table at +8, 0x007CA1E0 (not
    // declared: secondary table) virtual ~Money();  // override slot 1 of the
    // table at +28, 0x007CA200 (not declared: secondary table) virtual ~Money();
    // // override slot 0 of the table at +32, 0x007CA210 (not declared: secondary
    // table) virtual ~Money();  // override slot 0 of the table at +88,
    // 0x007CA1F0 (not declared: secondary table)
    void Add(int amount);                                       // 0x007C9FE0
    Money(int arg1);                                            // 0x007CA240
    static void SaveSchema(Gff4::Template *saveTemplate, Gff4::RootedFile *registry); // 0x007CA4B0
    void Subtract(int amount);                                  // 0x007CA020
    void UpdateDenominations();                                 // 0x007C9F50

    SmartData::Attribute<int> gold;   // +0x60 structs.csv
    SmartData::Attribute<int> silver; // +0x70 structs.csv
    SmartData::Attribute<int> copper; // +0x80 structs.csv
    SmartData::Attribute<int> total;  // +0x90
    unsigned int ownerId;             // +0xA0 structs.csv
};
typedef char Money_off_gold[offsetof(Money, gold) == 0x60 ? 1 : -1];
typedef char Money_off_silver[offsetof(Money, silver) == 0x70 ? 1 : -1];
typedef char Money_off_copper[offsetof(Money, copper) == 0x80 ? 1 : -1];
typedef char Money_off_total[offsetof(Money, total) == 0x90 ? 1 : -1];
typedef char Money_off_ownerId[offsetof(Money, ownerId) == 0xA0 ? 1 : -1];
typedef char Money_size[sizeof(Money) == 0xA4 ? 1 : -1];
