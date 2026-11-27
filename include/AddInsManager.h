#pragma once
#include "ECBase/ECDynArray.h"
#include "AddInRecord.h"
#include "AddInXmlEntry.h"

class TiXmlElement;
class TiXmlNode;
namespace NXU { class TiXmlAttribute; }

class AddInsManager : public ECBase::ECDynArray<AddInRecord> {
public:
    AddInsManager();                                         // 0x005F8FD0
    ~AddInsManager();                                        // 0x005F8AF0
    bool AddFolderSource(
        const ECBase::ECString& addInName,
        const ECBase::ECString& subfolder,
        int priority, bool flag);                            // 0x005ECB30
    bool ReleaseFolderSource(
        const ECBase::ECString& addInName);                  // 0x005ECF00
    bool MarkAddInsXmlDirty();                               // 0x005EDB10
    bool TryLock();                                          // 0x005EDB20
    void Unlock();                                           // 0x005EDB40
    void SetTextureQualitySources(int quality);              // 0x005EE270
    bool IsEnabled(ECBase::ECString* uid);                   // 0x005EF260
    bool HasPrerequisites(const ECBase::ECString& uid);      // 0x005F0950
    void MarkAddInSeen(ECBase::ECString* uid, bool quiet);   // 0x005F10B0
    void ClearAddInSeenFlags();                              // 0x005F1280
    void ResolveAddInImageName(int index);                   // 0x005F1350
    static ECBase::ECString __stdcall ReadLocalizedText(
        TiXmlElement* node);                                 // 0x005F1530
    int ClassifyAddInFiles(
        ECBase::ECDynArray<ECBase::ECString>* out1,
        ECBase::ECDynArray<ECBase::ECString>* out2,
        ECBase::ECDynArray<ECBase::ECString>* out3,
        ECBase::ECDynArray<ECBase::ECString>* out4);         // 0x005F5B10
    bool ApplyChanges();                                     // 0x005F4610
    void ReleaseAllResources();                              // 0x005F9070
    void EnableAddIn(const ECBase::ECString& name,
        unsigned char recurse, unsigned char noApply);       // 0x005F5F40
    void Disable(const ECBase::ECString& name,
        unsigned char recurse, unsigned char noApply);       // 0x005F6190
    bool ContainsAddInRecord(const AddInRecord& record);     // 0x005F18A0
    int IndexOfAddInRecord(const AddInRecord& record);       // 0x005F1910
    AddInRecord* Find(const ECBase::ECString& key);          // 0x005EF3A0
    void FindAddInFolder(void* name, bool* a, bool* b, bool* c);  // 0x005F0A90
    void FindAddInFolder(const ECBase::ECString& name, bool* a, bool* b, bool* c);  // 0x005F0A90
    void LoadAddInsXml(bool flag);                           // 0x00402CE0
    static bool __stdcall SetModuleTalkTable(const ECBase::ECString* name, int a, bool b);  // 0x005ED030
    bool IsModuleAddInEnabled(const ECBase::ECString& name); // 0x005EF0B0
    void MountResources(const ECBase::ECString& moduleName, bool mount); // 0x005EF460
    void ResetWorkingEntry();                                // 0x005F1BC0
    void WriteAddInsXmlIfDirty();                            // 0x005FA730
    bool AddParsedEntry();                                   // 0x005FA590
    static bool CreateDefaultAddInsXml();                    // 0x005F16C0

    ECBase::ECDynArray<AddInRecord> records10;               // +0x10
    ECBase::ECDynArray<AddInXmlEntry> entries20;             // +0x20
    AddInXmlEntry entry30;                                   // +0x30 (size 0x2C4)
    char unk2F4;                                             // +0x2F4
    bool unk2F5;                                             // +0x2F5
    char pad2F6[2];
    void* unk2F8;                                            // +0x2F8
};
