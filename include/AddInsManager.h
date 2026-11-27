#pragma once
#include "ECBase/ECDynArray.h"
#include "AddInRecord.h"
#include "AddInXmlEntry.h"

class AddInsManager : public ECBase::ECDynArray<AddInRecord> {
public:
    void ClearAddInSeenFlags();                              // 0x005F1280
    int ClassifyAddInFiles(
        ECBase::ECDynArray<ECBase::ECString>* out1,
        ECBase::ECDynArray<ECBase::ECString>* out2,
        ECBase::ECDynArray<ECBase::ECString>* out3,
        ECBase::ECDynArray<ECBase::ECString>* out4);         // 0x005F5B10
    void ApplyChanges();                                     // 0x005F4610
    bool ContainsAddInRecord(const AddInRecord& record);     // 0x005F18A0
    int IndexOfAddInRecord(const AddInRecord& record);       // 0x005F1910
    AddInRecord* Find(const ECBase::ECString& key);          // 0x005EF3A0
    void FindAddInFolder(void* name, bool* a, bool* b, bool* c);  // 0x005F0A90
    void FindAddInFolder(const ECBase::ECString& name, bool* a, bool* b, bool* c);  // 0x005F0A90
    void LoadAddInsXml(bool flag);
    static bool __stdcall SetModuleTalkTable(const ECBase::ECString* name, int a, bool b);
    bool IsModuleAddInEnabled(const ECBase::ECString& name);
    void ResetWorkingEntry();                                // 0x005F1BC0
    bool AddParsedEntry();                                   // 0x005FA590
    static bool CreateDefaultAddInsXml();                    // 0x005F16C0

    ECBase::ECDynArray<AddInRecord> records10;               // +0x10
    ECBase::ECDynArray<AddInXmlEntry> entries20;             // +0x20
    AddInXmlEntry entry30;                                   // +0x30
};
