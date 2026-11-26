#pragma once
#include "ECBase/ECDynArray.h"
#include "AddInRecord.h"
#include "AddInXmlEntry.h"

class AddInsManager : public ECBase::ECDynArray<AddInRecord> {
public:
    void ClearAddInSeenFlags();                              // 0x005F1280
    bool ContainsAddInRecord(const AddInRecord& record);     // 0x005F18A0
    int IndexOfAddInRecord(const AddInRecord& record);       // 0x005F1910
    AddInRecord* Find(const ECBase::ECString& key);          // 0x005EF3A0
    void FindAddInFolder(void* name, bool* a, bool* b, bool* c);  // 0x005F0A90
    void ResetWorkingEntry();                                // 0x005F1BC0
    bool AddParsedEntry();                                   // 0x005FA590

    ECBase::ECDynArray<AddInRecord> records10;               // +0x10
    ECBase::ECDynArray<AddInXmlEntry> entries20;             // +0x20
    AddInXmlEntry entry30;                                   // +0x30
};
