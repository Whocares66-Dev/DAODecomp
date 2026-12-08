#pragma once
// sizeof 0xC8 (structs.csv / matched files), 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECDynArray.h"
#include "TlkString.h"
#include <stddef.h>
#include "CodexEntry.h"
namespace ECBase { class ECString; }
class CodexEntry;

class CodexGroup : public SmartData::SmartObject
{
  public:
    virtual ~CodexGroup(); // 0x006F2FB0 (body), slot 4 deleting destructor at
                           // 0x006F4B20
    // virtual ~CodexGroup();  // override slot 2 of the table at +8, 0x006F2FA0
    // (not declared: secondary table) virtual ~CodexGroup();  // override slot 1
    // of the table at +28, 0x006F2F80 (not declared: secondary table) virtual
    // ~CodexGroup();  // override slot 0 of the table at +32, 0x006F2F90 (not
    // declared: secondary table)
    void ClearUpdated();                    // 0x006EC900
    CodexGroup(const LocString &n, int id); // 0x006F2D20
    CodexEntry *FindEntry(const ECBase::ECString *resRef);          // 0x006EC7D0
    void RefreshUpdated();                  // 0x006EC880

    SmartData::Attribute<TlkString> name; // +0x58 structs.csv
    SmartData::Attribute<bool> updated;   // +0x8C structs.csv (0x10: the attribute constructor at
                                          // 0x006F2D8A; the next member is +0x9C)
    SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>,
                         SmartData::IndexedPointerMemberLookup>
        codexList;                        // +0x9C structs.csv
    SmartData::Attribute<int> codexGroup; // +0xB8 structs.csv
};
typedef char CodexGroup_off_name[offsetof(CodexGroup, name) == 0x58 ? 1 : -1];
typedef char CodexGroup_off_updated[offsetof(CodexGroup, updated) == 0x8C ? 1 : -1];
typedef char CodexGroup_off_codexList[offsetof(CodexGroup, codexList) == 0x9C ? 1 : -1];
typedef char CodexGroup_off_codexGroup[offsetof(CodexGroup, codexGroup) == 0xB8 ? 1 : -1];
typedef char CodexGroup_size[sizeof(CodexGroup) == 0xC8 ? 1 : -1];

// This instantiation calls the shared out-of-line accessor at 0x00403C70.
template <>
inline __declspec(noinline) ECBase::ECDynArray<CodexEntry *> *SmartData::Attribute<
    ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup>::GetValueAddress()
{
    return &this->value;
}
