#pragma once
#include "Gff4/BlockRef.h"
#include <xutility>
namespace ECBase
{
template <class T> class ECDynArray;
} // namespace ECBase
namespace Gff4
{
class RootedFile;
class Template; // Gff4/Template.h (DefineSaveStruct takes a pointer)
} // namespace Gff4
class HostilityRow
{
  public:
    HostilityRow();
    int FindGroupIndex(unsigned int group);
    int IsHostileTo(unsigned int group);
    void Save(Gff4::BlockRef *saveStruct);
    int RemoveHostileGroup(unsigned int group);
    void Clear();
    int AddHostileGroup(unsigned long group);
    void Load(Gff4::BlockRef *saveStruct);
    static void DefineSaveStruct(Gff4::Template *schema, Gff4::RootedFile *file);
    int groupId;                               // +0x00
    ECBase::ECDynArray<unsigned long> *groups; // +0x04
};
