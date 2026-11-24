#include "Gff4/BlockRef.h"
#pragma once
#include <xutility>
extern unsigned int DAT_00c348b4;
namespace ECBase { template<class T> class ECDynArray; }  // ECBase/ECDynArray.h (HostilityRow holds only a pointer)
namespace Gff4 {
class Template;  // Gff4/Template.h (DefineSaveStruct takes a pointer)
}
class HostilityRow {
public:
    HostilityRow();
    int FindGroupIndex(unsigned int group);
    int IsHostileTo(unsigned int group);
    void Save(void* saveStruct);
    int RemoveHostileGroup(unsigned int group);
    void Clear();
    int AddHostileGroup(unsigned int group);
    void Load(void* saveStruct);
    static void DefineSaveStruct(void* schema);
    int unk0;
    ECBase::ECDynArray<unsigned int>* groups;
};
